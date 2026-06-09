<h1 align="center">🎥 Real-Time Video Chat Application using UDP Sockets</h1>

<p align="center">
A real-time multimedia communication system supporting video, audio, and text chat using UDP/TCP sockets with AES-256 encryption.
</p>

---

## 📌 Overview

This project implements a real-time communication platform capable of:

- Video Streaming using OpenCV
- Audio Communication using PortAudio
- Text Messaging using TCP Sockets
- AES-256 Encryption using OpenSSL
- Packet Synchronization and Reordering
- Multi-threaded Architecture

The project was developed as part of a Computer Networks course to explore real-time multimedia transmission and secure communication.

---

## 🚀 Features

<ul>
<li>Real-time video streaming</li>
<li>Real-time audio communication</li>
<li>Bidirectional text chat</li>
<li>AES-256 encrypted media packets</li>
<li>Custom packet design with timestamps and sequence numbers</li>
<li>UDP-based low latency communication</li>
<li>Multi-threaded architecture</li>
<li>Packet synchronization and buffering</li>
</ul>

---

## 🏗️ Architecture

### Sender Pipeline

```text
Camera Capture
      ↓
Video Encoding
      ↓
Packet Header
      ↓
AES-256 Encryption
      ↓
UDP Transmission
```

### Audio Pipeline

```text
Microphone Input
      ↓
PortAudio Capture
      ↓
Packet Header
      ↓
AES-256 Encryption
      ↓
UDP Transmission
```

### Receiver Pipeline

```text
Receive Packet
      ↓
AES-256 Decryption
      ↓
Extract Header
      ↓
Identify Payload
   ↙          ↘
Audio        Video
   ↓            ↓
Playback     Display
```

---

## 🛠️ Technologies Used

<table>
<tr>
<th>Technology</th>
<th>Purpose</th>
</tr>

<tr>
<td>C++</td>
<td>Core Development</td>
</tr>

<tr>
<td>UDP Sockets</td>
<td>Video and Audio Streaming</td>
</tr>

<tr>
<td>TCP Sockets</td>
<td>Reliable Text Messaging</td>
</tr>

<tr>
<td>OpenCV</td>
<td>Video Capture and Encoding</td>
</tr>

<tr>
<td>PortAudio</td>
<td>Audio Capture and Playback</td>
</tr>

<tr>
<td>OpenSSL</td>
<td>AES-256 Encryption</td>
</tr>

<tr>
<td>Wireshark</td>
<td>Packet Analysis</td>
</tr>
</table>

---

## 📦 Packet Structure

```text
+------------------+
| Sequence Number  |
+------------------+
| Timestamp        |
+------------------+
| Payload Type     |
+------------------+
| Encrypted Data   |
+------------------+
```

### Components

- Sequence Number → Packet ordering
- Timestamp → Synchronization
- Payload Type → Audio / Video identification
- Data → Actual media payload

---

## 🔒 Security

### AES-256-CBC Encryption

All audio and video packets are encrypted before transmission.

Encryption Process:

```text
Raw Data
   ↓
Add Header
   ↓
AES-256-CBC Encryption
   ↓
Send Packet
```

Decryption Process:

```text
Receive Packet
     ↓
AES-256-CBC Decryption
     ↓
Remove Header
     ↓
Process Data
```

---

## 🔄 Synchronization Strategy

To reduce packet loss effects:

- Independent audio and video queues
- Timestamp-based synchronization
- Sequence number reordering
- Packet buffering before playback
- Continuous stream maintenance

---


## 🔮 Future Enhancements

- GUI-based interface
- Group video conferencing
- Screen sharing
- Dynamic key exchange
- Adaptive bitrate streaming
- Mobile application support

---

## 📜 License

This project is developed for educational and academic purposes.
