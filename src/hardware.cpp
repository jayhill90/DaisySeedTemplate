/**
 * @file hardware.cpp
 * @brief Hardware abstraction implementation
 */

#include "hardware.h"

using namespace daisy;

namespace daisytemplate {

void Hardware::Init(DaisySeed& seed) {
    seed_ = &seed;

    // Configure ADC channels
    AdcChannelConfig adc_config[static_cast<int>(AdcChannel::kNumChannels)];

    // Initialize ADC pins - customize pin assignments as needed
    // Daisy Seed ADC pins: A0-A11 map to pins 15-26
    adc_config[static_cast<int>(AdcChannel::kPot1)].InitSingle(seed.GetPin(15));
    adc_config[static_cast<int>(AdcChannel::kPot2)].InitSingle(seed.GetPin(16));
    adc_config[static_cast<int>(AdcChannel::kPot3)].InitSingle(seed.GetPin(17));
    adc_config[static_cast<int>(AdcChannel::kPot4)].InitSingle(seed.GetPin(18));
    adc_config[static_cast<int>(AdcChannel::kCv1)].InitSingle(seed.GetPin(19));
    adc_config[static_cast<int>(AdcChannel::kCv2)].InitSingle(seed.GetPin(20));
    adc_config[static_cast<int>(AdcChannel::kCv3)].InitSingle(seed.GetPin(21));

    seed_->adc.Init(adc_config, static_cast<int>(AdcChannel::kNumChannels));
    seed_->adc.Start();

    // Initialize encoder GPIO
    // Note: For a proper encoder, use the Encoder class from libDaisy
    // This is a simplified version - implement full debouncing as needed
}

void Hardware::Process() {
    // Read and smooth all ADC channels
    for (int i = 0; i < static_cast<int>(AdcChannel::kNumChannels); i++) {
        adc_raw_[i] = seed_->adc.Get(i);

        float normalized = static_cast<float>(adc_raw_[i]) / Scaling::kAdcMax;

        // Exponential smoothing
        adc_smooth_[i] += kSmoothCoeff * (normalized - adc_smooth_[i]);
    }

    // TODO: Add encoder reading if using GPIO-based encoder
    // For proper encoder support, use daisy::Encoder class
}

float Hardware::GetParameter(AdcChannel channel) const {
    int idx = static_cast<int>(channel);
    if (idx >= 0 && idx < static_cast<int>(AdcChannel::kNumChannels)) {
        return adc_smooth_[idx];
    }
    return 0.0f;
}

uint16_t Hardware::GetRawAdc(AdcChannel channel) const {
    int idx = static_cast<int>(channel);
    if (idx >= 0 && idx < static_cast<int>(AdcChannel::kNumChannels)) {
        return adc_raw_[idx];
    }
    return 0;
}

float Hardware::GetVoctFrequency(float base_freq) const {
    // Get CV1 as V/Oct input
    float cv_normalized = GetParameter(AdcChannel::kCv1);

    // Scale to voltage range (0-1 -> 0-10V equivalent after attenuation)
    float voltage = cv_normalized * Scaling::kVoctOctaves;

    return VoctToFreq(voltage, base_freq);
}

bool Hardware::IsCvConnected(AdcChannel channel) const {
    // Detect if CV is connected based on signal level above noise floor
    return GetParameter(channel) > kCvNoiseFloor;
}

int Hardware::GetEncoderIncrement() {
    int delta = encoder_value_ - last_encoder_value_;
    last_encoder_value_ = encoder_value_;
    return delta;
}

bool Hardware::GetEncoderPressed() {
    bool pressed = encoder_pressed_ && !last_encoder_state_;
    last_encoder_state_ = encoder_pressed_;
    return pressed;
}

} // namespace daisytemplate
