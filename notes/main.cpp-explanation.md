# main.cpp - Line-by-Line Explanation

## Includes and Constants

```cpp
#include <portaudio.h>
```
Includes the PortAudio library header, which provides cross-platform audio I/O functionality.

```cpp
#include <iostream>
```
Includes the standard I/O library for console input/output operations.

```cpp
constexpr int SAMPLE_RATE = 48000;
```
Defines the audio sample rate as 48,000 samples per second (48 kHz), a common professional audio standard.

```cpp
constexpr int FRAMES_PER_BUFFER = 256;
```
Sets the buffer size to 256 frames. Smaller buffers = lower latency but more CPU usage; larger buffers = higher latency but less CPU usage.

---

## Audio Callback Function

```cpp
static int audioCallback(const void* inputBuffer, void* outputBuffer,
                        unsigned long framesPerBuffer,
                        const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags, void*)
```
This callback function is called by PortAudio whenever audio data needs to be processed. It runs on a separate real-time audio thread.
- `inputBuffer`: pointer to incoming audio data from the microphone
- `outputBuffer`: pointer to where we write audio data for the speakers
- `framesPerBuffer`: number of audio frames to process
- Last three parameters are unused in this simple example

```cpp
{
    const float* in  = static_cast<const float*>(inputBuffer);
```
Casts the input buffer to a float pointer so we can read audio samples as floating-point values (-1.0 to 1.0).

```cpp
    float* out = static_cast<float*>(outputBuffer);
```
Casts the output buffer to a float pointer so we can write audio samples.

```cpp
    if (!in) {
```
Checks if the input buffer is null (no input device available).

```cpp
        std::fill(out, out + framesPerBuffer, 0.0f);
```
If no input, fills the output buffer with silence (zeros).

```cpp
        return paContinue;
```
Tells PortAudio to keep the stream running.

```cpp
    }
```
End of null-check block.

```cpp
    for (unsigned long i = 0; i < framesPerBuffer; ++i) {
```
Loops through each audio frame in the buffer.

```cpp
        out[i] = in[i];
```
Copies the input sample directly to the output (pass-through/monitoring).

```cpp
    }
```
End of loop.

```cpp
    return paContinue;
```
Tells PortAudio to continue processing audio.

```cpp
}
```
End of callback function.

---

## Main Function

```cpp
int main() {
```
Program entry point.

```cpp
    PaError err = Pa_Initialize();
```
Initializes the PortAudio library. Returns an error code (paNoError if successful).

```cpp
    if (err != paNoError) {
```
Checks if initialization failed.

```cpp
        std::cerr << "PortAudio initialization error: " << Pa_GetErrorText(err) << std::endl;
```
Prints the error message to standard error output.

```cpp
        return 1;
```
Exits the program with error code 1.

```cpp
    }
```
End of error check.

```cpp
    PaStream* stream = nullptr;
```
Declares a pointer to hold the audio stream, initialized to null for safety.

```cpp
    err = Pa_OpenDefaultStream(&stream, 1, 1, paFloat32, SAMPLE_RATE, 
                         FRAMES_PER_BUFFER, audioCallback, nullptr);
```
Opens an audio stream with:
- `&stream`: pointer to store the stream handle
- `1`: one input channel (mono)
- `1`: one output channel (mono)
- `paFloat32`: use 32-bit floating-point samples
- `SAMPLE_RATE`: 48000 Hz sample rate
- `FRAMES_PER_BUFFER`: 256 frames per buffer
- `audioCallback`: function to call for audio processing
- `nullptr`: no user data to pass to callback

```cpp
    if (err != paNoError) {
```
Checks if opening the stream failed.

```cpp
        std::cerr << "Stream open error: " << Pa_GetErrorText(err) << std::endl;
```
Prints the error message.

```cpp
        Pa_Terminate();
```
Cleans up PortAudio before exiting.

```cpp
        return 1;
```
Exits with error code.

```cpp
    }
```
End of error check.

```cpp
    err = Pa_StartStream(stream);
```
Starts the audio stream, which begins calling the callback function.

```cpp
    if (err != paNoError) {
```
Checks if starting failed.

```cpp
        std::cerr << "Stream start error: " << Pa_GetErrorText(err) << std::endl;
```
Prints error message.

```cpp
        Pa_CloseStream(stream);
```
Closes the stream before exiting.

```cpp
        Pa_Terminate();
```
Cleans up PortAudio.

```cpp
        return 1;
```
Exits with error code.

```cpp
    }
```
End of error check.

```cpp
    std::cout << "Running clean audio... Press Enter to stop." << std::endl;
```
Prints a message to the console and flushes the output buffer.

```cpp
    std::cin.get();
```
Waits for the user to press Enter. Audio processing continues in the background.

```cpp
    err = Pa_StopStream(stream);
```
Stops the audio stream (stops calling the callback).

```cpp
    if (err != paNoError) {
```
Checks if stopping failed.

```cpp
        std::cerr << "Stream stop error: " << Pa_GetErrorText(err) << std::endl;
```
Prints error message if stop failed.

```cpp
    }
```
End of error check.

```cpp
    Pa_CloseStream(stream);
```
Closes the audio stream and frees resources.

```cpp
    Pa_Terminate();
```
Shuts down the PortAudio library.

```cpp
    std::cout << "Audio stream closed." << std::endl;
```
Prints a completion message.

```cpp
    return 0;
```
Exits the program successfully.

```cpp
}
```
End of main function.
