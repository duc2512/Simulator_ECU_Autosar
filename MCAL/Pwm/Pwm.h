/**
 * @file Pwm.h
 * @brief Driver PWM (Pulse Width Modulation) - MCAL Layer.
 * @details Cung cấp API để điều khiển tín hiệu PWM.
 *          Trong dự án mô phỏng, PWM ghi giá trị duty cycle
 *          vào file CSV thay vì cấu hình timer phần cứng.
 */

#ifndef PWM_H
#define PWM_H

#include <stdint.h>

/***************
 * @typedef Pwm_ChannelType
 * @brief Kiểu dữ liệu cho kênh PWM.
 * @details Định danh kênh PWM cụ thể trên vi điều khiển.
 */
typedef uint8_t Pwm_ChannelType;

/***************
 * @typedef Pwm_DutyCycleType
 * @brief Kiểu dữ liệu cho giá trị duty cycle.
 * @details Giá trị từ 0 đến 100, biểu diễn phần trăm (%).
 */
typedef uint16_t Pwm_DutyCycleType;

/**
 * @brief Khởi tạo module PWM.
 * @details Thiết lập cấu hình ban đầu cho các kênh PWM.
 *          Trong mô phỏng, chỉ in thông báo khởi tạo.
 */
void Pwm_Init(void);

/**
 * @brief Đặt giá trị duty cycle cho kênh PWM.
 * @details Cập nhật key "duty" trong file CSV.
 *          Giá trị duty biểu diễn phần trăm thời gian xung HIGH.
 * @param[in] channelId ID kênh PWM (hiện tại chỉ dùng kênh 0).
 * @param[in] duty      Giá trị duty cycle (0–100%).
 */
void Pwm_SetDutyCycle(uint8_t channelId, uint16_t duty);

#endif /* PWM_H */
