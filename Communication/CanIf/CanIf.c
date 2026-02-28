/**
 * @file CanIf.c
 * @brief Hiện thực CAN Interface Module.
 * @details Ánh xạ CAN ID → PDU ID và chuyển tiếp dữ liệu lên PduR.
 *          Hiện tại chỉ hỗ trợ một CAN ID:
 *          - 0x3F0 → PDU_ENGINE_SPEED (tốc độ động cơ)
 */

#include "CanIf.h"
#include "..\PduR\PduR.h"
#include <stdio.h>
#include <string.h>


/**
 * @brief Ánh xạ CAN ID sang PDU ID.
 * @details Bảng ánh xạ tĩnh đơn giản cho demo.
 * @param[in] canId CAN ID cần tra cứu.
 * @return PDU ID tương ứng hoặc PDU_UNKNOWN.
 */
PduIdType CanIf_MatchPduIdFromCanId(uint32_t canId) {
  if (canId == 0x3F0)
    return PDU_ENGINE_SPEED;
  return PDU_UNKNOWN;
}

/**
 * @brief Nhận CAN frame, ánh xạ và chuyển tiếp lên PduR.
 * @details Quy trình:
 *          1. Gọi CanIf_MatchPduIdFromCanId() để lấy PDU ID
 *          2. Nếu PDU_UNKNOWN → log warning và bỏ qua
 *          3. Nếu hợp lệ → gọi PduR_RouteReceive(pduId, data, dlc)
 * @param[in] canId CAN ID nhận được.
 * @param[in] data  Mảng data bytes.
 * @param[in] dlc   Data Length Code.
 * @return 0 nếu thành công, -1 nếu CAN ID không xác định.
 */
int CanIf_Receive(uint32_t canId, uint8_t *data, uint8_t dlc) {
  PduIdType pduId = CanIf_MatchPduIdFromCanId(canId);
  if (pduId == PDU_UNKNOWN) {
    printf("CanIf: Unknown CAN ID 0x%X, ignoring\n", canId);
    return -1;
  }
  printf("CanIf: received id=0x%X -> pduId=%u dlc=%u\n", (unsigned)canId, pduId,
         dlc);
  PduR_RouteReceive(pduId, data, dlc);
  return 0;
}
