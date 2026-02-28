/**
 * @file PduR.c
 * @brief Hiện thực PDU Router Module.
 * @details Nhận PDU từ CanIf, xác định module đích dựa trên PDU ID
 *          và chuyển tiếp dữ liệu. Hiện tại chỉ hỗ trợ:
 *          - PDU ID 1 (ENGINE_SPEED) → Com_Indication()
 */

#include "PduR.h"
#include "..\Com\Com.h"
#include <stdio.h>


/**
 * @brief Định tuyến PDU nhận được đến module đích.
 * @details Tra bảng định tuyến tĩnh:
 *          - pduId == 1 → gọi Com_Indication(pduId, data, dlc)
 *          - pduId khác → log "unknown" và trả về -1
 * @param[in] pduId PDU ID nhận từ CanIf.
 * @param[in] data  Mảng data bytes.
 * @param[in] dlc   Data Length Code.
 * @return 0 nếu thành công, -1 nếu PDU ID không xác định.
 */
int PduR_RouteReceive(PduIdType pduId, uint8_t *data, uint8_t dlc) {
  /* Định tuyến đơn giản: tốc độ động cơ -> Com */
  if (pduId == 1) /* PDU_ENGINE_SPEED */
  {
    printf("PduR: routing pduId=%u to Com\n", pduId);
    Com_Indication(pduId, data, dlc);
    return 0;
  }
  printf("PduR: unknown pduId=%u\n", pduId);
  return -1;
}
