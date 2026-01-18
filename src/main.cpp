/**
 * @file main.cpp
 * @brief Main application entry point for Daisy Seed project
 *
 * Initializes hardware, audio processing, and UI systems.
 * Modify this template for your specific project type:
 * - MIDI Sequencer: Add MIDI handling in main loop
 * - Oscillator/Voice: Add synth engine processing
 * - Audio Effect: Process input->output in audio callback
 */

#include "daisy_seed.h"
#include "daisysp.h"
#include "hardware.h"
#include "ui.h"

// Use your project namespace
using namespace daisy;
using namespace daisytemplate;

// Global objects
static DaisySeed hw_seed;
static Hardware hw;
static UserInterface ui;

// Audio configuration
constexpr float kSampleRate = 48000.0f;
constexpr int kAudioBlockSize = 48;

// Parameter update rate divider (every N samples)
constexpr int kParamUpdateDiv = 32;

/**
 * @brief Audio callback - called for each audio block
 *
 * For AUDIO EFFECTS: Process in[] to out[]
 * For OSCILLATORS: Generate samples to out[]
 * For MIDI SEQUENCER: May not need audio callback
 */
static void AudioCallback(AudioHandle::InputBuffer in,
                          AudioHandle::OutputBuffer out,
                          size_t size) {
    static int param_counter = 0;

    // Process hardware inputs at reduced rate for CPU efficiency
    if (++param_counter >= kParamUpdateDiv) {
        param_counter = 0;
        hw.Process();

        // TODO: Update your DSP parameters from hardware here
        // Example:
        // synth.SetFreq(hw.GetParameter(0));
        // effect.SetMix(hw.GetParameter(1));
    }

    // Process audio samples
    for (size_t i = 0; i < size; i++) {
        // TODO: Replace with your audio processing

        // EXAMPLE - Passthrough (for effects, start here):
        out[0][i] = in[0][i];
        out[1][i] = in[1][i];

        // EXAMPLE - Oscillator output:
        // float sample = oscillator.Process();
        // out[0][i] = sample;
        // out[1][i] = sample;

        // EXAMPLE - Effect processing:
        // float processed = effect.Process(in[0][i]);
        // out[0][i] = processed;
        // out[1][i] = processed;
    }
}

/**
 * @brief Main entry point
 */
int main() {
    // Initialize Daisy Seed hardware
    hw_seed.Init();
    hw_seed.SetAudioBlockSize(kAudioBlockSize);
    hw_seed.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);

    // Initialize subsystems
    hw.Init(hw_seed);
    ui.Init(hw_seed);

    // TODO: Initialize your DSP objects here
    // Example:
    // oscillator.Init(kSampleRate);
    // effect.Init(kSampleRate);

    // Start audio processing
    hw_seed.StartAudio(AudioCallback);

    // Main loop - handle UI and non-realtime tasks
    while (true) {
        // Process encoder input
        int encoder_inc = hw.GetEncoderIncrement();
        bool encoder_pressed = hw.GetEncoderPressed();

        // Update UI
        ui.Process(encoder_inc, encoder_pressed);

        // TODO: Add MIDI processing here if needed
        // Example:
        // midi.Process();
        // if (midi.HasMessage()) { ... }

        // Prevent UI from running too fast
        System::Delay(10);
    }
}
