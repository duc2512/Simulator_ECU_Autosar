/**
 * @file Com.c
 * @brief Hiện thực Communication Module (Com).
 * @details Giải mã dữ liệu CAN thành tín hiệu ứng dụng.
 *          Sử dụng buffer static g_engine_rpm để lưu giá trị RPM
 *          đã giải mã, cho phép tầng Application đọc bất kỳ lúc nào.
 *
 *          Cấu trúc CAN data (3 byte đầu):
 *          Byte 0: Command → 0x03 = Set Speed, 0x04 = Stop
 *          Byte 1: RPM high byte
 *          Byte 2: RPM low byte
 *          → RPM = (byte1 << 8) | byte2
 */

#include "Com.h"
#include <stdio.h>
#include <string.h>

/** @brief Buffer lưu giá trị tốc độ động cơ đã giải mã (RPM). */
static uint16_t g_engine_rpm = 0;

/**
 * @brief Nhận PDU indication và giải mã dữ liệu CAN.
 * @details Xử lý theo command byte (data[0]):
 *          - 0x03: Lệnh đặt tốc độ → RPM = (data[1] << 8) | data[2]
 *          - 0x04: Lệnh dừng → RPM = 0
 *          - Khác: Log unknown command
 * @param[in] pduId PDU ID (chỉ xử lý giá trị 1).
 * @param[in] data  Mảng data bytes.
 * @param[in] dlc   Data Length Code (yêu cầu >= 3).
 * @return 0 nếu thành công, -1 nếu pduId không hợp lệ hoặc dlc < 3.
 */
int Com_Indication(PduIdType pduId, uint8_t *data, uint8_t dlc) {
  if (pduId != 1)
    return -1; /* Chỉ xử lý tốc độ động cơ */
  if (dlc < 3)
    return -1; /* Yêu cầu ít nhất 3 byte: cmd + hi + lo */

  uint8_t cmd = data[0];
  if (cmd == 0x03) /* Lệnh đặt tốc độ */
  {
    uint16_t speed = ((uint16_t)data[1] << 8) | (uint16_t)data[2];
    g_engine_rpm = speed;
    printf("Com: Engine Speed updated = %u rpm\n", g_engine_rpm);
  } else if (cmd == 0x04) /* Lệnh dừng */
  {
    g_engine_rpm = 0;
    printf("Com: Engine stop command -> rpm=0\n");
  } else {
    printf("Com: unknown cmd=0x%02X\n", cmd);
  }
  return 0;
}

/**
 * @brief Lấy giá trị tốc độ động cơ từ buffer nội bộ.
 * @param[out] rpm Con trỏ nhận giá trị RPM.
 * @return 0 nếu thành công, -1 nếu rpm là NULL.
 */
int Com_EngineSpeed(uint16_t *rpm) {
  if (!rpm)
    return -1;
  *rpm = g_engine_rpm;
  return 0;
}
