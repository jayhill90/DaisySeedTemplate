# Calibration Guide

## V/Oct Calibration

For accurate pitch tracking across the keyboard range.

### Equipment Needed

- Precision voltage source or calibrated MIDI-CV converter
- Tuner (hardware or software)
- Multimeter (optional)

### Procedure

1. **Set base frequency reference**
   - Input 0V to V/Oct input
   - Adjust `base_freq` in code to match desired A1 (55Hz default)

2. **Check 1V/Oct tracking**
   - Input exactly 1V
   - Frequency should double (one octave up)
   - If flat: increase `kVoctOctaves` scaling
   - If sharp: decrease `kVoctOctaves` scaling

3. **Verify across range**
   - Test at 0V, 2V, 5V, 8V
   - Frequencies should track exponentially

### Code Adjustment

In `hardware.h`, modify scaling constants:

```cpp
// Adjust if tracking is consistently flat/sharp
static constexpr float kVoctOctaves = 10.0f;  // Try 9.9 or 10.1
```

---

## ADC Calibration

### Potentiometer Range

1. **Test minimum position**
   - Turn pot fully CCW
   - ADC should read near 0 (allow 0-50 for noise)

2. **Test maximum position**
   - Turn pot fully CW
   - ADC should read near 4095

3. **Adjust in code if needed**
   ```cpp
   float normalized = (raw - kAdcMin) / (kAdcMax - kAdcMin);
   ```

### CV Input Calibration

1. **Verify voltage divider**
   - Input 10V, measure ADC input pin
   - Should read ~3.3V

2. **Adjust attenuation constant**
   ```cpp
   static constexpr float kCvAttenuation = 3.03f;  // Measure actual ratio
   ```

---

## Filter Tuning (if applicable)

### Cutoff Frequency Range

1. Test with known audio frequencies
2. Adjust min/max constants:
   ```cpp
   static constexpr float kMinFilterFreq = 20.0f;
   static constexpr float kMaxFilterFreq = 18000.0f;
   ```

### Resonance Self-Oscillation

- Test maximum resonance setting
- Adjust clamp if filter becomes unstable

---

## Saving Calibration

Consider implementing EEPROM storage for calibration values:

```cpp
// Example structure
struct CalibrationData {
    float voct_scale;
    float adc_offset[NUM_CHANNELS];
    uint32_t checksum;
};
```

Use `DaisySeed::qspi` for persistent storage.
