import socket
import pyaudio
import threading

# --- Settings ---
RECV_PORT = 4444   # Port to receive from ESP32
SEND_PORT = 4445   # Port to send to ESP32
CHUNK = 512
RATE = 16000
FORMAT = pyaudio.paInt16
CHANNELS = 1

ESP32_IP = "192.168.1.102"

p = pyaudio.PyAudio()

# Speaker (Playback)
out_stream = p.open(format=FORMAT, channels=CHANNELS, rate=RATE,
                    output=True, frames_per_buffer=CHUNK)
# Microphone (Capture)
in_stream = p.open(format=FORMAT, channels=CHANNELS, rate=RATE,
                   input=True, frames_per_buffer=CHUNK)

# Separate sockets for send and receive
recv_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
recv_sock.bind(("0.0.0.0", RECV_PORT))

send_sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)

def receive_audio():
    print(f"[PC] Listening for ESP32 audio on port {RECV_PORT}...")
    packet_count = 0
    while True:
        data, addr = recv_sock.recvfrom(2048)
        out_stream.write(data)
        packet_count += 1
        if packet_count % 50 == 0:
            print(f"[PC] Received 50 packets from {addr[0]}")

def send_audio():
    print(f"[PC] Sending mic audio to {ESP32_IP}:{SEND_PORT}")
    packet_count = 0
    while True:
        try:
            data = in_stream.read(CHUNK, exception_on_overflow=False)
            send_sock.sendto(data, (ESP32_IP, SEND_PORT))
            packet_count += 1
            if packet_count % 50 == 0:
                print(f"[PC] Sent 50 packets to {ESP32_IP}")
        except Exception as e:
            print(f"[PC ERROR] Send error: {e}")
            continue

threading.Thread(target=receive_audio, daemon=True).start()
threading.Thread(target=send_audio, daemon=True).start()

print("[PC] Audio bridge running. Press Ctrl+C to stop.")
try:
    threading.Event().wait()  # Efficient idle (no CPU spin)
except KeyboardInterrupt:
    print("\nStopping...")
    recv_sock.close()
    send_sock.close()
    p.terminate()
