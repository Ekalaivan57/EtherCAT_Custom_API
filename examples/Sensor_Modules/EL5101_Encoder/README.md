# EL5101 Incremental Encoder Tutorial

This standalone tutorial demonstrates how to read position counter values from a **Beckhoff EL5101 1-Channel 5V Incremental Encoder** using `ecat_api.h`.

## Concepts Demonstrated
1. **16-Bit Unsigned PDO Reading**: `ecat_rd_u16(pdo)`.
2. **Angular Degree Calculation**: Converting raw counter values to angular degrees ($0^\circ - 360^\circ$).

## How to Build & Run
```bash
make
sudo ./el5101_encoder_demo
```
