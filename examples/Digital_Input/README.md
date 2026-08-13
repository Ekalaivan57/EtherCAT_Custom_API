# Digital Input Tutorial Example

This standalone tutorial demonstrates how to read digital inputs (e.g. Beckhoff EL1004 / EL1409 / EL1008 24V Digital Inputs) using the custom `ecat_api.h` library.

## Concepts Demonstrated
1. **Auto-Configuration**: Discovers and configures slaves automatically.
2. **1-Bit PDO Registration**: Uses `ecat_pdo_reg(slave, 0x6000, subindex, 1)` to register 1-bit boolean input channels.
3. **Boolean Reading**: Reads 1-bit digital state using `ecat_rd_bit(pdo)`.

## How to Build & Run
```bash
make
sudo ./digital_input_demo
```
