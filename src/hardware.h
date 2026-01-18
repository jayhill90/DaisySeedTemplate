/**
 * @file hardware.h
 * @brief Hardware abstraction layer for Daisy Seed projects
 *
 * Defines pin mappings and hardware interface including ADC inputs,
 * CV inputs, GPIO, and encoder controls.
 *
 * CUSTOMIZE THIS FILE for your specific hardware configuration:
 * - Adjust AdcChannel enum for your pots/CV inputs
 * - Modify Pins struct for your GPIO assignments
 * - Update Scaling constants for your voltage ranges
 */

#pragma once

#include "daisy_seed.h"
#include <cmath>

namespace daisytemplate {

/**
 * @brief ADC channel assignments
 *
 * The Daisy Seed has 12 ADC inputs (0-11).
 * Customize this enum for your project's potentiometers and CV inputs.
 */
enum class AdcChannel : uint8_t {
    // Potentiometers - customize names for your project
    kPot1 = 0,      // e.g., Frequency, Time, Mix
    kPot2 = 1,      // e.g., Resonance, Feedback, Depth
    kPot3 = 2,      // e.g., Cutoff, Rate, Amount
    kPot4 = 3,      // e.g., Level, Decay, Drive

    // CV Inputs (scaled from Eurorack levels)
    kCv1 = 4,       // e.g., V/Oct, Gate, Trigger
    kCv2 = 5,       // e.g., Modulation CV
    kCv3 = 6,       // e.g., Expression CV

    kNumChannels = 7  // Adjust based on your configuration
};

/**
 * @brief GPIO pin assignments
 *
 * Customize pin numbers based on your hardware layout.
 * Refer to Daisy Seed pinout: https://daisy.audio/hardware/seed/
 */
struct Pins {
    // Encoder for menu navigation
    static constexpr int kEncoderA = 28;      // D28
    static constexpr int kEncoderB = 27;      // D27
    static constexpr int kEncoderSwitch = 26; // D26

    // OLED Display (SPI) - default SPI1 pins
    static constexpr int kOledDc = 9;         // D9
    static constexpr int kOledReset = 30;     // D30

    // Gate/Trigger outputs (for sequencers)
    static constexpr int kGateOut1 = 20;      // D20
    static constexpr int kGateOut2 = 21;      // D21

    // LED indicators
    static constexpr int kLed1 = 22;          // D22
    static constexpr int kLed2 = 23;          // D23

    // Audio I/O uses Seed's built-in codec
};

/**
 * @brief CV/Pot input scaling constants
 *
 * Customize these for your voltage scaling circuits.
 */
struct Scaling {
    static constexpr float kAdcMax = 4095.0f;  // 12-bit ADC

    // CV input attenuation (Eurorack 0-10V -> Daisy 0-3.3V)
    // Typical: 100k input, 33k to ground = 3.03x attenuation
    static constexpr float kCvAttenuation = 3.03f;

    // 1V/Oct: 10V range -> ~10 octaves
    static constexpr float kVoctOctaves = 10.0f;

    // Frequency ranges (customize per project)
    static constexpr float kMinFreq = 20.0f;
    static constexpr float kMaxFreq = 20000.0f;

    // Filter/Effect ranges
    static constexpr float kMinFilterFreq = 20.0f;
    static constexpr float kMaxFilterFreq = 18000.0f;
};

/**
 * @brief Hardware interface class
 *
 * Manages all hardware I/O including ADC reading, CV processing,
 * encoder input, and parameter smoothing.
 */
class Hardware {
public:
    Hardware() = default;
    ~Hardware() = default;

    /**
     * @brief Initialize hardware peripherals
     * @param seed Reference to the Daisy Seed hardware
     */
    void Init(daisy::DaisySeed& seed);

    /**
     * @brief Update all hardware inputs (call in audio callback)
     */
    void Process();

    /**
     * @brief Get normalized parameter value (0.0 - 1.0)
     * @param channel ADC channel to read
     */
    float GetParameter(AdcChannel channel) const;

    /**
     * @brief Get raw ADC value (0 - 4095)
     */
    uint16_t GetRawAdc(AdcChannel channel) const;

    /**
     * @brief Convert V/Oct CV to frequency
     * @param base_freq Base frequency at 0V (default: A1 = 55Hz)
     */
    float GetVoctFrequency(float base_freq = 55.0f) const;

    /**
     * @brief Check if a CV jack is connected (signal present)
     */
    bool IsCvConnected(AdcChannel channel) const;

    // Encoder access
    int GetEncoderIncrement();
    bool GetEncoderPressed();

private:
    daisy::DaisySeed* seed_ = nullptr;

    // Raw ADC values
    uint16_t adc_raw_[static_cast<int>(AdcChannel::kNumChannels)] = {};

    // Smoothed normalized values
    float adc_smooth_[static_cast<int>(AdcChannel::kNumChannels)] = {};

    // Smoothing coefficient (lower = more smoothing, range: 0.01-0.5)
    static constexpr float kSmoothCoeff = 0.1f;

    // Encoder state
    int encoder_value_ = 0;
    int last_encoder_value_ = 0;
    bool encoder_pressed_ = false;
    bool last_encoder_state_ = false;

    // CV detection threshold (noise floor)
    static constexpr float kCvNoiseFloor = 0.02f;
};

// === Utility Functions ===

/**
 * @brief Convert normalized value (0-1) to frequency using exponential scaling
 */
inline float NormToFreqExp(float norm, float min_freq, float max_freq) {
    float octaves = std::log2(max_freq / min_freq);
    return min_freq * std::pow(2.0f, norm * octaves);
}

/**
 * @brief Convert V/Oct voltage to frequency
 */
inline float VoctToFreq(float voltage, float base_freq = 55.0f) {
    return base_freq * std::pow(2.0f, voltage);
}

/**
 * @brief Clamp value to range
 */
inline float Clamp(float value, float min, float max) {
    return value < min ? min : (value > max ? max : value);
}

/**
 * @brief Linear interpolation
 */
inline float Lerp(float a, float b, float t) {
    return a + t * (b - a);
}

} // namespace daisytemplate
