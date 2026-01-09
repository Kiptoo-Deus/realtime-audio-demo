# Realtime Audio Demo

A simple real-time audio pass-through application using PortAudio in C++. This project demonstrates how to capture audio from a microphone and play it back through speakers with minimal latency.

## Tutorial Series

This is the **first project** in our audio development tutorial series on YouTube!

**Watch the full tutorial:** [Audio Dev Lab YouTube Channel](https://www.youtube.com/@audiodevlab)

 **Don't forget to LIKE and SUBSCRIBE** to support the channel and get notified about new audio programming tutorials!

---

## Features

- Real-time audio input/output using PortAudio
- Low-latency audio processing (256 samples buffer)
- Cross-platform compatibility (macOS, Linux, Windows)
- Clean error handling with detailed error messages
- Simple pass-through/monitoring example

---

## Prerequisites

- CMake 3.15 or higher
- C++17 compatible compiler
- PortAudio library

### Installing PortAudio

**macOS (using Homebrew):**
```bash
brew install portaudio
```

**Ubuntu/Debian:**
```bash
sudo apt-get install portaudio19-dev
```

**Windows:**
Download and install PortAudio from [http://www.portaudio.com/](http://www.portaudio.com/)

---

## Building the Project

1. Clone the repository:
```bash
git clone https://github.com/YOUR_USERNAME/realtime-audio-demo.git
cd realtime-audio-demo
```

2. Create a build directory and compile:
```bash
mkdir build
cd build
cmake ..
make
```

3. Run the application:
```bash
./audio_demo
```

Press Enter to stop the audio stream.

---

## Project Structure

```
realtime-audio-demo/
├── main.cpp              # Main application code
├── CMakeLists.txt        # Build configuration
├── notes/                # Detailed code explanations
│   ├── main.cpp-explanation.md
│   └── CMakeLists.txt-explanation.md
└── README.md             # This file
```

---

## How It Works

This application:
1. Initializes the PortAudio library
2. Opens an audio stream with one input and one output channel
3. Registers a callback function that runs in real-time
4. Copies audio samples from input to output (pass-through)
5. Waits for user input to stop
6. Cleanly closes the audio stream

For detailed line-by-line explanations, check the `notes/` folder!

---

## Configuration

You can modify these constants in `main.cpp`:

- `SAMPLE_RATE`: Audio sample rate (default: 48000 Hz)
- `FRAMES_PER_BUFFER`: Buffer size (default: 256 frames)

**Note:** Smaller buffer sizes reduce latency but increase CPU usage. Larger buffers do the opposite.

---

## Learning Resources

 **[Audio Dev Lab YouTube Channel](https://www.youtube.com/@audiodevlab)**
- Subscribe for more audio programming tutorials
- Learn audio DSP, plugin development, and more



**👍 If you found this helpful, please like the video and subscribe to [Audio Dev Lab](https://www.youtube.com/@audiodevlab)!**
