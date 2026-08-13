# EL5072 LVDT Sensor Module Tutorial

This standalone tutorial demonstrates full configuration and real-time displacement measurement for the **Beckhoff EL5072 2-Channel Inductive LVDT Interface**.

## Concepts Demonstrated
1. **CoE SDO Upload**: Uploading SDO parameters (e.g. Excitation current `0x9000:19`).
2. **Sync Manager & OP State Transition**: Registering SM2 Output PDOs (`0x7000:01` & `0x7000:11`) to prevent `SAFEOP E` errors.
3. **32-Bit Position Reading**: Reading 32-bit signed Position Channel 1 (`0x6001:01`).
4. **Zero Homing & mm Scaling**: Calibrating raw counts into millimeter displacement (`displacement_mm = (raw - zero) * gain`).

## How to Build & Run
```bash
make
sudo ./el5072_lvdt_demo
```
