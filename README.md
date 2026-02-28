# Project_ECU (Giai đoạn 1)

Mục tiêu: Thư viện CSV và MCAL (Dio, Pwm, Adc, Can) để mô phỏng điều khiển động cơ qua file `UI/data.csv`.

Thư mục:
- `csvlib/` - `csv_io.h/.c`
- `MCAL/` - Dio, Pwm, Adc, Can (driver layer)
- `IOHWAB/` - `IoHwAb.h/.c` (IO Hardware Abstraction layer: read sensors, set direction/duty)
- `Communication/` - `CanIf`, `PduR`, `Com` (CAN routing stack)
- `UI/data.csv` - file input/output mô phỏng
- `main.c` - ví dụ test (bao gồm demo IoHwAb + CAN routing)

**New features (giai đoạn 2):**
- `IoHwAb` APIs: `IoHwAb_ReadTemp`, `IoHwAb_ReadVoltage`, `IoHwAb_ReadCurrent`, `IoHwAb_ReadTorque`, `IoHwAb_ReadRpm`, `IoHwAb_SetDirection`, `IoHwAb_SetDutyPercent`.
- Communication stack: `CanIf` -> `PduR` -> `Com` with `Com_EngineSpeed` to read engine rpm from CAN frame.

Build (Windows with mingw / WSL / Linux):
- make
- ./ecu

Ghi chú:
- `csv_getInt`, `csv_setInt`, `csv_getString` dùng để truy xuất file CSV dạng key,value
- `Can_Receive` parse chuỗi: `0x3F0 8 03 80 25 00 00 00 00 00` (id dlc bytes...)
