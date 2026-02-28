/**
 * @file Dio.h
 * @brief Driver Digital I/O (DIO) - MCAL Layer.
 * @details Cung cấp API để điều khiển các chân I/O số.
 *          Trong dự án mô phỏng, DIO ghi giá trị hướng quay (direction)
 *          vào file CSV thay vì thanh ghi phần cứng.
 */

#ifndef DIO_H
#define DIO_H

#include <stdint.h>

/***************
 * @typedef Dio_ChannelType
 * @brief Kiểu dữ liệu cho một kênh DIO.
 * @details Đây là kiểu định danh cho một chân (pin) cụ thể.
 */
typedef uint8_t Dio_ChannelType;

/***************
 * @typedef Dio_LevelType
 * @brief Kiểu dữ liệu cho mức logic của kênh DIO.
 * @details Giá trị 0 = LOW (REV), 1 = HIGH (FWD).
 */
typedef uint8_t Dio_LevelType;

/**
 * @brief Khởi tạo module DIO.
 * @details Thiết lập cấu hình ban đầu cho các chân I/O số.
 *          Trong mô phỏng, chỉ in thông báo khởi tạo.
 */
void Dio_Init(void);

/**
 * @brief Ghi mức logic lên một kênh DIO.
 * @details Cập nhật giá trị key "direction" trong file CSV.
 *          - level = 0: chiều ngược (REV)
 *          - level = 1: chiều thuận (FWD)
 * @param[in] channelId ID kênh DIO (hiện tại chỉ dùng kênh 0).
 * @param[in] level     Mức logic cần ghi (0 hoặc 1).
 */
void Dio_WriteChannel(uint8_t channelId, uint8_t level);

#endif /* DIO_H */
