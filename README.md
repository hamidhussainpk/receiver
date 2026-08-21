CAMERA VIDEO TRANSFER OVER RJ45 USING C

Project:
Live USB camera frame transfer between two Linux PCs.

Sender:
Fedora 44

Receiver:
Ubuntu 22.04

Physical connection:
RJ45 Ethernet cable

Network:
Sender IP   : 192.168.1.10
Receiver IP : 192.168.1.20

Protocol:
TCP

Camera interface:
Linux V4L2

Camera:
USB camera

Video format:
YUYV 4:2:2

Resolution:
640 x 480

Frame size:
614400 bytes

Capture:
4 memory-mapped V4L2 buffers

Test:
100 frames captured successfully

Approximate camera frame rate:
30 FPS

Current development stages:

1. USB camera detection
2. V4L2 camera capture
3. YUYV frame capture
4. Ethernet connection
5. TCP receiver
6. TCP sender
7. Live frame transfer
8. Received frame verification
9. Performance measurement
10. Future WebRTC implementation
