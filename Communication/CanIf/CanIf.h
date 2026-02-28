/**
 * @file CanIf.h
 * @brief CAN Interface Module - Communication Layer.
 * @details Lớp trung gian giữa MCAL/Can driver và PDU Router (PduR).
 *          Ánh xạ CAN ID sang PDU ID để định tuyến dữ liệu
 *          trong Communication stack theo chuẩn AUTOSAR.
 *
 *          Luồng dữ liệu: Can → CanIf → PduR → Com
 */

#ifndef CANIF_H
#define CANIF_H

#include "..\PduR\PduR.h"
#include <stdint.h>


/***************
 * @typedef PduIdType
 * @brief Kiểu dữ liệu cho PDU ID.
 * @details Mã định danh duy nhất cho mỗi Protocol Data Unit (PDU)
 *          trong hệ thống Communication.
 */
typedef uint16_t PduIdType;

/** @brief PDU ID cho tín hiệu tốc độ động cơ (CAN ID 0x3F0). */
#define PDU_ENGINE_SPEED 1

/** @brief PDU ID mặc định cho CAN ID không xác định. */
#define PDU_UNKNOWN 0xFFFF

/**
 * @brief Nhận CAN frame và chuyển tiếp lên PduR.
 * @details Thực hiện:
 *          1. Ánh xạ CAN ID → PDU ID qua CanIf_MatchPduIdFromCanId()
 *          2. Nếu PDU hợp lệ, gọi PduR_RouteReceive() để định tuyến
 *          3. Nếu không nhận diện được, bỏ qua và log warning
 * @param[in] canId CAN ID nhận được từ bus.
 * @param[in] data  Con trỏ tới mảng data bytes.
 * @param[in] dlc   Data Length Code (số byte hữu ích).
 * @return 0 nếu định tuyến thành công, -1 nếu CAN ID không xác định.
 */
int CanIf_Receive(uint32_t canId, uint8_t *data, uint8_t dlc);

/**
 * @brief Ánh xạ CAN ID sang PDU ID.
 * @details Bảng ánh xạ tĩnh:
 *          | CAN ID | PDU ID             |
 *          |--------|--------------------|
 *          | 0x3F0  | PDU_ENGINE_SPEED=1 |
 *          | Khác   | PDU_UNKNOWN=0xFFFF |
 * @param[in] canId CAN ID cần tra cứu.
 * @return PDU ID tương ứng, hoặc PDU_UNKNOWN nếu không tìm thấy.
 */
PduIdType CanIf_MatchPduIdFromCanId(uint32_t canId);

#endif /* CANIF_H */
