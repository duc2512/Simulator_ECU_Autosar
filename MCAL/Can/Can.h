/**
 * @file Can.h
 * @brief Driver CAN (Controller Area Network) - MCAL Layer.
 * @details Cung cấp API để nhận và phân tích CAN frame.
 *          Trong mô phỏng, CAN frame được đọc từ key "can"
 *          trong file CSV với định dạng: "ID DLC B0 B1 ... B7".
 */

#ifndef CAN_H
#define CAN_H

#include <stdint.h>

/***************
 * @typedef Std_ReturnType
 * @brief Kiểu trả về chuẩn AUTOSAR.
 * @details STD_OK (0) = thành công, STD_NOT_OK (1) = thất bại.
 */
typedef enum { STD_OK = 0, STD_NOT_OK = 1 } Std_ReturnType;

/**
 * @brief Khởi tạo module CAN.
 * @details Thiết lập cấu hình ban đầu cho bộ điều khiển CAN.
 *          Trong mô phỏng, chỉ in thông báo khởi tạo.
 */
void Can_Init(void);

/**
 * @brief Nhận một CAN frame từ bus (mô phỏng từ file CSV).
 * @details Đọc chuỗi CAN từ key "can" trong CSV, phân tích (parse)
 *          thành CAN ID, DLC, và mảng data bytes.
 *
 *          Định dạng chuỗi CSV:
 *          "0x3F0 8 03 80 25 00 00 00 00 00"
 *           ^^^^  ^  ^^^^^^^^^^^^^^^^^^^^^^^^
 *           CAN_ID DLC  data bytes (hex)
 *
 * @param[out] canId Con trỏ nhận CAN ID (32-bit).
 * @param[out] data  Mảng nhận data bytes (tối đa 8 byte).
 * @param[out] dlc   Con trỏ nhận Data Length Code.
 * @return STD_OK nếu nhận thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType Can_Receive(uint32_t *canId, uint8_t *data, uint8_t *dlc);

/**
 * @brief Hàm poll chính để đọc CAN frame và định tuyến lên tầng trên.
 * @details Gọi Can_Receive() để đọc frame, nếu thành công thì
 *          chuyển tiếp dữ liệu lên CanIf_Receive() (Communication layer).
 *          Hàm này thường được gọi theo chu kỳ (periodic) trong vòng lặp chính.
 */
void Can_MainFunction_Read(void);

#endif /* CAN_H */
