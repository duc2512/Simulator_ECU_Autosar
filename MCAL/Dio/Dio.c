/**
 * @file Dio.c
 * @brief Hiện thực Driver Digital I/O (DIO).
 * @details Ghi mức logic lên chân I/O số thông qua file CSV.
 *          Kênh 0 được ánh xạ tới key "direction" trong CSV,
 *          dùng để điều khiển hướng quay động cơ.
 */

#include "Dio.h"
#include "..\..\csvlib\csv_io.h"
#include <stdio.h>


/**
 * @brief Khởi tạo module DIO.
 * @details In thông báo "Dio_Init" ra console.
 */
void Dio_Init(void) { printf("Dio_Init\n"); }

/**
 * @brief Ghi mức logic lên kênh DIO.
 * @details Cập nhật key "direction" trong file CSV với giá trị level.
 * @param[in] channelId ID kênh (không sử dụng trong mô phỏng).
 * @param[in] level     Mức logic: 0 = REV, 1 = FWD.
 */
void Dio_WriteChannel(uint8_t channelId, uint8_t level) {
  (void)channelId;
  printf("Dio_WriteChannel: channel=%u level=%u\n", channelId, level);
  csv_setInt("direction", (int)level);
}
