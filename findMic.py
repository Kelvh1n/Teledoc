import pyaudio

p = pyaudio.PyAudio()

print("--- Available Microphones ---")
for i in range(p.get_device_count()):
    dev = p.get_device_info_by_index(i)
    # Only print devices that have input channels (microphones)
    if dev.get('maxInputChannels') > 0:
        print(f"Index {i}: {dev.get('name')}")

p.terminate()

## --- Available Microphones ---
Index 0: Microsoft Sound Mapper - Input
Index 1: Microphone (Realtek(R) Audio)
Index 4: Primary Sound Capture Driver
Index 5: Microphone (Realtek(R) Audio)
Index 9: Microphone (Realtek(R) Audio)
Index 12: PC Speaker (Realtek HD Audio output with SST)
Index 13: Stereo Mix (Realtek HD Audio Stereo input)
Index 14: Microphone 1 (Realtek HD Audio Mic input with SST)
Index 15: Microphone 2 (Realtek HD Audio Mic input with SST)
Index 16: Microphone 3 (Realtek HD Audio Mic input with SST)
Index 18: Headset (@System32\drivers\bthhfenum.sys,#2;%1 Hands-Free%0

;(A20 PRO))
Index 21: Headset (@System32\drivers\bthhfenum.sys,#2;%1 Hands-Free%0

;(SY-T12))
[Finished in 676ms] ##