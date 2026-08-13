# Analog Input Tutorial Example

This standalone tutorial demonstrates how to read analog inputs (e.g. Beckhoff EL3008 / EL3602 0-10V or +/-10V Analog Inputs) using `ecat_api.h`.

## Concepts Demonstrated
1. **16-Bit Signed PDO Registration**: `ecat_pdo_reg(slave, index, 0x11, 16)`.
2. **ADC Count Reading**: `ecat_rd_s16(pdo)`.
3. **Engineering Unit Conversion**: Converting raw 16-bit integer ADC counts to engineering Volts (-10.0V to +10.0V).

## How to Build & Run
```bash
make
sudo ./analog_input_demo
```
