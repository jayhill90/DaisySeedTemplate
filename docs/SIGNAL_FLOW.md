# Signal Flow Documentation

## Overview

Document your project's signal flow here. Below are examples for different project types.

---

## Example: Oscillator/Synth Voice

```
┌─────────────────────────────────────────────────────────┐
│                    CONTROL INPUTS                        │
├─────────────────────────────────────────────────────────┤
│  V/Oct CV ──────┐                                       │
│                 │                                       │
│  Freq Pot ──────┼──> Pitch Calculation ──> Oscillator   │
│                 │                                       │
│  Detune CV ─────┘                                       │
├─────────────────────────────────────────────────────────┤
│                    AUDIO PATH                           │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  Oscillator ──> Filter ──> VCA ──> Output              │
│       │            │         │                         │
│       │            │         │                         │
│  Waveform      Cutoff CV  Env/Gate                     │
│  Select        Resonance                                │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

---

## Example: Audio Effect

```
┌─────────────────────────────────────────────────────────┐
│                    CONTROL INPUTS                        │
├─────────────────────────────────────────────────────────┤
│  Mix Pot ───────> Dry/Wet Balance                       │
│  Rate Pot ──────> Modulation Rate                       │
│  Depth Pot ─────> Effect Intensity                      │
│  Feedback Pot ──> Feedback Amount                       │
├─────────────────────────────────────────────────────────┤
│                    AUDIO PATH                           │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  Audio In ──┬──> Effect ──┬──> Audio Out               │
│             │      │       │                            │
│             │      v       │                            │
│             └──> Mix <─────┘                            │
│                  (Dry/Wet)                              │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

---

## Example: MIDI Sequencer

```
┌─────────────────────────────────────────────────────────┐
│                    CLOCK/SYNC                           │
├─────────────────────────────────────────────────────────┤
│  Ext Clock ──┬                                          │
│              ├──> Clock Divider ──> Step Advance        │
│  Int Clock ──┘                                          │
│  (Tempo Pot)                                            │
├─────────────────────────────────────────────────────────┤
│                    SEQUENCER                            │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  Step Data ──> Note Select ──┬──> CV Out (V/Oct)       │
│                              │                          │
│                              └──> Gate Out              │
│                                                         │
│  UI/Encoder ──> Step Edit                               │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

---

## Your Project's Signal Flow

Document your specific signal flow here:

```
[ Add your signal flow diagram ]
```

## Parameter Mapping

| Control | Parameter | Range | Notes |
|---------|-----------|-------|-------|
| Pot 1 | | 0-1 | |
| Pot 2 | | 0-1 | |
| CV 1 | | 0-10V | |
| CV 2 | | 0-10V | |
