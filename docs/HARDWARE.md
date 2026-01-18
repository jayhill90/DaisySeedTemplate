# Hardware Documentation

## Bill of Materials

| Component | Value | Quantity | Notes |
|-----------|-------|----------|-------|
| Daisy Seed | - | 1 | Main microcontroller |
| Potentiometer | 10k linear | 4 | Control knobs |
| 3.5mm Jack | Thonkiconn | 4 | CV/Audio I/O |
| OLED Display | SSD1306 128x64 | 1 | SPI interface |
| Rotary Encoder | EC11 | 1 | With push switch |
| Resistor | 100k | - | CV input scaling |
| Resistor | 33k | - | CV voltage divider |

## Pin Assignments

### ADC Channels (Analog Inputs)

| Channel | Pin | Function |
|---------|-----|----------|
| ADC 0 | A0 (Pin 15) | Pot 1 |
| ADC 1 | A1 (Pin 16) | Pot 2 |
| ADC 2 | A2 (Pin 17) | Pot 3 |
| ADC 3 | A3 (Pin 18) | Pot 4 |
| ADC 4 | A4 (Pin 19) | CV 1 |
| ADC 5 | A5 (Pin 20) | CV 2 |
| ADC 6 | A6 (Pin 21) | CV 3 |

### GPIO (Digital I/O)

| Pin | Function |
|-----|----------|
| D26 | Encoder Switch |
| D27 | Encoder B |
| D28 | Encoder A |
| D9  | OLED DC |
| D30 | OLED Reset |

### Audio

Audio uses the Daisy Seed's built-in stereo codec.

| Signal | Pin |
|--------|-----|
| Audio Out L | Pin 18 (OUT L) |
| Audio Out R | Pin 19 (OUT R) |
| Audio In L | Pin 16 (IN L) |
| Audio In R | Pin 17 (IN R) |

## CV Input Scaling

Eurorack CV signals (0-10V or +/-5V) must be scaled to Daisy's 0-3.3V ADC range.

### Voltage Divider Circuit

```
CV Input (0-10V)
    |
    R1 (100k)
    |
    +-----> To ADC
    |
    R2 (33k)
    |
   GND
```

Attenuation: `3.3V / 10V = 0.33` (ratio ~3.03:1)

## Assembly Notes

1. **Power**: Daisy Seed requires 5V via USB or Eurorack +12V with regulator
2. **Mounting**: Use 2.54mm headers for Seed module
3. **Encoder**: Ensure proper pull-up resistors if not using internal pull-ups
4. **OLED**: Connect via SPI1 (SCK, MOSI pins)

## Troubleshooting

| Issue | Possible Cause | Solution |
|-------|----------------|----------|
| No audio | Seed not initialized | Check power, reprogram |
| ADC noise | Poor grounding | Add decoupling caps |
| Encoder skips | No debouncing | Increase debounce time |
| Display blank | Wrong SPI config | Check DC/Reset pins |
