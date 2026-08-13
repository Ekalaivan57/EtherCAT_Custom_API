# Analog Output Tutorial Example

This standalone tutorial demonstrates how to control 0-10V analog outputs (e.g. Beckhoff EL4008 / EL4134) using `ecat_api.h`.

## Concepts Demonstrated
1. **16-Bit Unsigned PDO Output Registration**: `ecat_pdo_reg(slave, index, 0x01, 16)`.
2. **Voltage to DAC Raw Scaling**: Converting 0.0V - 10.0V to 0 - 32767 raw integer DAC counts.
3. **Dynamic Waveform Generation**: Outputs a 0.5 Hz Sine wave on CH1 and 10.0V full-scale on CH2-CH8.
4. **Safe Shutdown**: Zeroing out DAC channels before releasing master.

## How to Build & Run
```bash
make
sudo ./analog_output_demo
```
