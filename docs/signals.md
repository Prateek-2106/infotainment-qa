# CAN Signal Spec

All multi-byte values are little-endian (low byte first). Unused bytes are ignored.

| ID    | Name    | DLC | Bytes | Encoding                         | Valid range |
|-------|---------|-----|-------|----------------------------------|-------------|
| 0x100 | Speed   | 2   | 0–1   | unsigned 16-bit, kph             | 0–250       |
| 0x101 | Gear    | 1   | 0     | 0 = P, 1 = R, 2 = N, 3 = D       | 0–3         |
| 0x102 | Battery | 1   | 0     | unsigned 8-bit, percent          | 0–100       |

## Receiver rules
- Unknown ID → ignored, reported as UnknownId.
- DLC different from the table → ignored, reported as BadLength.
- Value outside the encoding (e.g. gear byte 7) → ignored, reported as InvalidValue.
- Decoded value refused by VehicleState (e.g. speed 300, Park while moving) → reported as Rejected.
- Otherwise the value is applied to VehicleState → reported as Applied.