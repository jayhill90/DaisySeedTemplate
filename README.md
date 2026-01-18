# Daisy Seed Project Template

A project scaffold for Daisy Seed microcontroller development. Use this template for:

- **MIDI Sequencers** - Gate/CV generators, step sequencers
- **Oscillator Voices** - Synth engines, wavetable oscillators
- **Audio Effects** - Delays, reverbs, filters, distortion

## Prerequisites

- [libDaisy](https://github.com/electro-smith/libDaisy) installed at `~/Dev/libDaisy`
- [DaisySP](https://github.com/electro-smith/DaisySP) installed at `~/Dev/DaisySP`
- ARM GCC toolchain
- dfu-util (for programming via USB)

## Quick Start

1. **Copy this template**
   ```bash
   cp -r DaisySeedTemplate MyNewProject
   cd MyNewProject
   ```

2. **Rename the project**
   Edit `Makefile` and change:
   ```makefile
   TARGET = MyNewProject
   ```

3. **Update the namespace**
   In all source files, replace:
   ```cpp
   namespace daisytemplate {
   ```
   with your project name.

4. **Build**
   ```bash
   make
   ```

5. **Flash to Daisy Seed**
   ```bash
   # Enter bootloader mode (hold BOOT, press RESET)
   make program-dfu
   ```

## Project Structure

```
MyNewProject/
├── Makefile                 # Build configuration
├── src/
│   ├── main.cpp            # Entry point, audio callback
│   ├── hardware.h/cpp      # Pin definitions, ADC, encoder
│   └── ui.h/cpp            # OLED display, menu system
├── docs/
│   ├── HARDWARE.md         # Pin assignments, BOM
│   ├── SIGNAL_FLOW.md      # Audio/CV routing
│   └── CALIBRATION.md      # Tuning procedures
└── .vscode/
    └── c_cpp_properties.json  # IntelliSense config
```

## Customization Guide

### For an Oscillator/Synth Voice

1. Create your synth engine class (e.g., `src/synth.h`, `src/synth.cpp`)
2. Add to Makefile sources
3. In `main.cpp`:
   - Initialize your synth in `main()`
   - Generate samples in `AudioCallback()`
4. Configure V/Oct input in `hardware.h`

### For an Audio Effect

1. Create your effect class (e.g., `src/effect.h`, `src/effect.cpp`)
2. Add to Makefile sources
3. In `main.cpp`:
   - Initialize effect in `main()`
   - Process `in[]` to `out[]` in `AudioCallback()`
4. Add mix/parameters to hardware config

### For a MIDI Sequencer

1. Create sequencer class (e.g., `src/sequencer.h`, `src/sequencer.cpp`)
2. Add MIDI handling in main loop
3. Configure gate output pins in `hardware.h`
4. Update UI for step editing

## Hardware Configuration

Edit `src/hardware.h` to match your circuit:

- **AdcChannel enum** - Define your pots and CV inputs
- **Pins struct** - Set GPIO assignments
- **Scaling struct** - Configure voltage ranges

## Build Commands

| Command | Description |
|---------|-------------|
| `make` | Build project |
| `make clean` | Remove build artifacts |
| `make program-dfu` | Flash via DFU bootloader |
| `make program` | Flash via ST-Link |

## Adding Source Files

1. Create new `.cpp` file in `src/`
2. Add to `Makefile`:
   ```makefile
   CPP_SOURCES = \
       src/main.cpp \
       src/hardware.cpp \
       src/ui.cpp \
       src/your_new_file.cpp
   ```

## DaisySP DSP Components

Commonly used classes from DaisySP:

| Class | Use Case |
|-------|----------|
| `Oscillator` | Basic waveforms (saw, square, sine, tri) |
| `PolyBlepOscillator` | Anti-aliased oscillators |
| `Svf` | State variable filter (LP, HP, BP, Notch) |
| `MoogLadder` | 24dB/oct lowpass filter |
| `ReverbSc` | Stereo reverb |
| `DelayLine` | Delay effects |
| `Overdrive` | Soft saturation |
| `Adsr` | Envelope generator |

## Resources

- [Daisy Seed Pinout](https://daisy.audio/hardware/seed/)
- [libDaisy Documentation](https://daisy.audio/libDaisy/)
- [DaisySP Documentation](https://daisy.audio/DaisySP/)
- [Daisy Forum](https://forum.electro-smith.com/)
