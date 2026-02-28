/**
 * @file Com.h
 * @brief Communication Module (Com) - Communication Layer.
 * @details Lớp cuối cùng trong Communication stack (CanIf → PduR → Com).
 *          Giải mã dữ liệu CAN thành tín hiệu ứng dụng và lưu
 *          vào buffer nội bộ để tầng Application truy xuất.
 *
 *          Hỗ trợ tín hiệu:
 *          - Engine Speed (RPM): giải mã từ CAN data bytes
 */

#ifndef COM_H
#define COM_H

#include "..\PduR\PduR.h"
#include <stdint.h>


/**
 * @brief Nhận và xử lý PDU indication từ PduR.
 * @details Giải mã CAN data bytes theo bảng lệnh:
 *
 *          | data[0] | Lệnh       | Xử lý                                    |
 *          |---------|------------|-------------------------------------------|
 *          | 0x03    | Set Speed  | RPM = (data[1] << 8) | data[2]           |
 *          | 0x04    | Stop       | RPM = 0                                   |
 *          | Khác    | Unknown    | Log warning                               |
 *
 *          Yêu cầu tối thiểu 3 byte (cmd + high + low).
 * @param[in] pduId PDU ID (chỉ xử lý giá trị 1 = ENGINE_SPEED).
 * @param[in] data  Mảng data bytes từ CAN frame.
 * @param[in] dlc   Data Length Code.
 * @return 0 nếu xử lý thành công, -1 nếu PDU ID không phải ENGINE_SPEED.
 */
int Com_Indication(PduIdType pduId, uint8_t *data, uint8_t dlc);

/**
 * @brief Lấy giá trị tốc độ động cơ đã giải mã.
 * @details Truy xuất giá trị RPM từ buffer nội bộ g_engine_rpm.
 *          Buffer được cập nhật bởi Com_Indication().
 * @param[out] rpm Con trỏ nhận giá trị tốc độ (vòng/phút).
 * @return 0 nếu thành công, -1 nếu rpm là NULL.
 */
int Com_EngineSpeed(uint16_t *rpm);

#endif /* COM_H */
