# Digital Output Tutorial Example

This standalone tutorial demonstrates how to control 24V digital outputs (e.g. Beckhoff EL2004 / EL2008 Digital Outputs) using `ecat_api.h`.

## Concepts Demonstrated
1. **1-Bit PDO Output Registration**: `ecat_pdo_reg(slave, index, subindex, 1)`.
2. **Boolean Output Writing**: `ecat_wr_bit(pdo, state)`.
3. **Safe Shutdown**: Turning OFF all digital outputs before exiting the application.

## How to Build & Run
```bash
make
sudo ./digital_output_demo
```
