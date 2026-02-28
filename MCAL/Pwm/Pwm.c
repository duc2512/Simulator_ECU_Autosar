/**
 * @file Pwm.c
 * @brief Hiện thực Driver PWM.
 * @details Ghi giá trị duty cycle vào file CSV thông qua csvlib.
 *          Kênh 0 được ánh xạ tới key "duty" trong CSV,
 *          dùng để điều khiển tốc độ động cơ.
 */

#include "Pwm.h"
#include "..\..\csvlib\csv_io.h"
#include <stdio.h>


/**
 * @brief Khởi tạo module PWM.
 * @details In thông báo "Pwm_Init" ra console.
 */
void Pwm_Init(void) { printf("Pwm_Init\n"); }

/**
 * @brief Đặt giá trị duty cycle cho kênh PWM.
 * @details Ghi giá trị duty vào key "duty" trong file CSV.
 * @param[in] channelId ID kênh PWM (không sử dụng trong mô phỏng).
 * @param[in] duty      Giá trị duty cycle (0–100%).
 */
void Pwm_SetDutyCycle(uint8_t channelId, uint16_t duty) {
  (void)channelId;
  printf("Pwm_SetDutyCycle: channel=%u duty=%u\n", channelId, duty);
  csv_setInt("duty", (int)duty);
}
