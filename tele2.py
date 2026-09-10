import socket
import pyaudio
import threading

# CONFIG
ESP32_A_PORT = 5000
ESP32_B_IP = "192.168.1.103"
ESP32_B_PORT = 6000

CHUNK = 512
FORMAT = pyaudio.paInt16
CHANNELS = 1
RATE = 16000

p = pyaudio.PyAudio()

# UDP sockets
sock_recv = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
sock_recv.bind(("", ESP32_A_PORT))

sock_send = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

# Speaker output
stream_out = p.open(format=FORMAT,
                    channels=CHANNELS,
                    rate=RATE,
                    output=True)

# Mic input
stream_in = p.open(format=FORMAT,
                   channels=CHANNELS,
                   rate=RATE,
                   input=True,
                   frames_per_buffer=CHUNK)

def receive_audio():
    while True:
        data, _ = sock_recv.recvfrom(1024)
        stream_out.write(data)

def send_audio():
    while True:
        data = stream_in.read(CHUNK)
        sock_send.sendto(data, (ESP32_B_IP, ESP32_B_PORT))

threading.Thread(target=receive_audio).start()
threading.Thread(target=send_audio).start()