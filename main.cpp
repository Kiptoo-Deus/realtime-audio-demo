#include <portaudio.h>
#include <iostream>

constexpr int SAMPLE_RATE = 48000;
constexpr int FRAMES_PER_BUFFER = 256;

static int audioCallback(const void* inputBuffer, void* outputBuffer,
                        unsigned long framesPerBuffer,
                        const PaStreamCallbackTimeInfo*, PaStreamCallbackFlags, void*)
{
    const float* in  = static_cast<const float*>(inputBuffer);
    float* out = static_cast<float*>(outputBuffer);
    
    if (!in) {
        std::fill(out, out + framesPerBuffer, 0.0f);
        return paContinue;
    }
    
    for (unsigned long i = 0; i < framesPerBuffer; ++i) {
        out[i] = in[i];
    }
    
    return paContinue;
}

int main() {
    PaError err = Pa_Initialize();
    if (err != paNoError) {
        std::cerr << "PortAudio initialization error: " << Pa_GetErrorText(err) << std::endl;
        return 1;
    }
    
    PaStream* stream = nullptr;
    err = Pa_OpenDefaultStream(&stream, 1, 1, paFloat32, SAMPLE_RATE, 
                         FRAMES_PER_BUFFER, audioCallback, nullptr);
    if (err != paNoError) {
        std::cerr << "Stream open error: " << Pa_GetErrorText(err) << std::endl;
        Pa_Terminate();
        return 1;
    }
    
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        std::cerr << "Stream start error: " << Pa_GetErrorText(err) << std::endl;
        Pa_CloseStream(stream);
        Pa_Terminate();
        return 1;
    }
    
    std::cout << "Running clean audio... Press Enter to stop." << std::endl;
    std::cin.get();
    
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        std::cerr << "Stream stop error: " << Pa_GetErrorText(err) << std::endl;
    }
    
    Pa_CloseStream(stream);
    Pa_Terminate();
    
    std::cout << "Audio stream closed." << std::endl;
    return 0;
}