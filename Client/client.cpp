#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
#include <atomic>
#include <portaudio.h>
#include <opencv2/opencv.hpp>

#define SERVER_IP    "172.18.7.35"  // your server IP
#define PORT         6000
#define AUDIO_TAG    "AUDIO"
#define VIDEO_TAG    "VIDEO"
#define TAG_LENGTH   5

using namespace std;
using namespace cv;

// shared for audio playback
queue<vector<char>>    audioQueue;
mutex                  audioMutex;
condition_variable     audioCond;
atomic<bool>           running(true);

// server address known from start
sockaddr_in            serverAddr{};

// --- full-duplex audio callback ---
static int audioIOCallback(const void* inputBuffer, void* outputBuffer,
                           unsigned long framesPerBuffer,
                           const PaStreamCallbackTimeInfo*,
                           PaStreamCallbackFlags,
                           void* userData)
{
    int sockfd = *(int*)userData;
    const float* in  = (const float*)inputBuffer;
          float* out = (float*)outputBuffer;
    size_t bytes = framesPerBuffer * 2 * sizeof(float);

    // 1) send captured audio to server
    if (inputBuffer) {
        vector<char> pkt(bytes + TAG_LENGTH);
        memcpy(pkt.data(), in, bytes);
        memcpy(pkt.data() + bytes, AUDIO_TAG, TAG_LENGTH);
        sendto(sockfd, pkt.data(), pkt.size(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));
    }

    // 2) play back received audio
    vector<char> packet;
    if (audioMutex.try_lock()) {
        if (!audioQueue.empty()) {
            packet = move(audioQueue.front());
            audioQueue.pop();
        }
        audioMutex.unlock();
    }
    if (!packet.empty()) {
        size_t copySize = min(packet.size(), bytes);
        memcpy(out, packet.data(), copySize);
        if (copySize < bytes)
            memset((char*)out + copySize, 0, bytes - copySize);
    } else {
        memset(out, 0, bytes);
    }

    return paContinue;
}

// --- UDP Receiver (audio + video) ---
void udpReceiver(int sockfd) {
    char buffer[65536];
    sockaddr_in sender;
    socklen_t len = sizeof(sender);
    while (running.load()) {
        ssize_t r = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                             (sockaddr*)&sender, &len);
        if (r < TAG_LENGTH) continue;

        // AUDIO?
        if (strncmp(buffer + r - TAG_LENGTH, AUDIO_TAG, TAG_LENGTH) == 0) {
            size_t sz = r - TAG_LENGTH;
            vector<char> data(buffer, buffer + sz);
            {
                lock_guard<mutex> lg(audioMutex);
                audioQueue.push(move(data));
            }
            audioCond.notify_one();
        }
        // VIDEO?
        else if (strncmp(buffer + r - TAG_LENGTH, VIDEO_TAG, TAG_LENGTH) == 0) {
            size_t sz     = r - TAG_LENGTH;
            vector<uchar> jpg(buffer, buffer + sz);
            // immediate display
            Mat frame = imdecode(jpg, IMREAD_COLOR);
            if (!frame.empty()) {
                imshow("Server Video", frame);
                waitKey(10);
            }
        }
    }
}

// --- Video capture & send ---
void videoSender(int sockfd) {
    VideoCapture cap(0);
    if (!cap.isOpened()) return;
    Mat frame;
    while (running.load()) {
        cap >> frame;
        if (frame.empty()) continue;
        vector<uchar> buf;
        vector<int>   params{IMWRITE_JPEG_QUALITY, 50};
        imencode(".jpg", frame, buf, params);
        buf.insert(buf.end(), VIDEO_TAG, VIDEO_TAG + TAG_LENGTH);
        sendto(sockfd, (char*)buf.data(), buf.size(), 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));
        if (waitKey(10) == 27) {
            running.store(false);
            break;
        }
    }
}

int main() {
    // 1) socket + serverAddr
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    memset(&serverAddr, 0, sizeof(serverAddr));
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port   = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serverAddr.sin_addr);

    // 2) start UDP receiver & video sender
    thread recvThread(udpReceiver, sockfd);
    thread vidThread(videoSender, sockfd);

    // 3) start full-duplex PortAudio stream
    Pa_Initialize();
    PaStream* stream;
    Pa_OpenDefaultStream(&stream,
                         /*inCh*/  2, /*outCh*/ 2,
                         paFloat32, 44100, 1024,
                         audioIOCallback, &sockfd);
    Pa_StartStream(stream);

    // 4) wait for Enter
    cout << "Press Enter to stop…" << endl;
    cin.get();
    running.store(false);
    audioCond.notify_all();

    // 5) cleanup
    Pa_StopStream(stream);
    Pa_CloseStream(stream);
    Pa_Terminate();

    recvThread.join();
    vidThread.join();
    close(sockfd);
    return 0;
}
