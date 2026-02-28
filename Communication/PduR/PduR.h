/**
 * @file PduR.h
 * @brief PDU Router Module - Communication Layer.
 * @details Định tuyến Protocol Data Unit (PDU) từ CanIf đến module
 *          đích phù hợp (vd: Com). Đóng vai trò bộ chuyển mạch trung tâm
 *          trong Communication stack theo chuẩn AUTOSAR.
 *
 *          Luồng dữ liệu: CanIf → PduR → Com
 */

#ifndef PDUR_H
#define PDUR_H

#include <stddef.h>
#include <stdint.h>


/***************
 * @typedef PduIdType
 * @brief Kiểu dữ liệu cho PDU ID.
 * @details Mã định danh duy nhất cho mỗi PDU trong hệ thống.
 */
typedef uint16_t PduIdType;

/**
 * @brief Định tuyến PDU nhận được đến module đích.
 * @details Bảng định tuyến:
 *          | PDU ID | Module đích | Hàm gọi            |
 *          |--------|-------------|---------------------|
 *          | 1      | Com         | Com_Indication()    |
 *          | Khác   | (bỏ qua)   | log warning         |
 * @param[in] pduId PDU ID nhận từ CanIf.
 * @param[in] data  Con trỏ tới mảng data bytes.
 * @param[in] dlc   Data Length Code.
 * @return 0 nếu định tuyến thành công, -1 nếu PDU ID không xác định.
 */
int PduR_RouteReceive(PduIdType pduId, uint8_t *data, uint8_t dlc);

#endif /* PDUR_H */
