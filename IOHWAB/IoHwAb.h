/**
 * @file IoHwAb.h
 * @brief IO Hardware Abstraction Layer.
 * @details Lớp trừu tượng giữa tầng ứng dụng và MCAL.
 *          Cung cấp API cấp cao để:
 *          - Đọc cảm biến: chuyển đổi giá trị ADC thô sang đơn vị vật lý (°C,
 * V, A, Nm, RPM)
 *          - Điều khiển actuator: đặt hướng quay (FWD/REV) và duty cycle PWM
 * (0–100%)
 *
 *          Lớp này che giấu chi tiết phần cứng, giúp tầng ứng dụng
 *          không cần biết kênh ADC, kênh PWM, hay kênh DIO cụ thể.
 */

#ifndef IOHWAB_H
#define IOHWAB_H

#include "..\MCAL\Can\Can.h" /* provides Std_ReturnType (STD_OK/STD_NOT_OK) */
#include <stdint.h>


/***************
 * @typedef direction_e
 * @brief Kiểu liệt kê cho hướng quay động cơ.
 * @details
 *   - DIR_FWD (1): Quay chiều thuận (Forward)
 *   - DIR_REV (0): Quay chiều ngược (Reverse)
 */
typedef enum {
  DIR_FWD = 1, /**< Chiều thuận (Forward) */
  DIR_REV = 0  /**< Chiều ngược (Reverse) */
} direction_e;

/**
 * @brief Đọc giá trị cảm biến nhiệt độ.
 * @details Công thức: temp_C = ADC_raw × 200.0 / 4095
 *          Phạm vi đầu ra: 0 – 200°C
 * @param[out] temp_adc Giá trị ADC thô (12-bit).
 * @param[out] temp_C   Nhiệt độ đã chuyển đổi (°C).
 * @return STD_OK nếu thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType IoHwAb_ReadTemp(uint16_t *temp_adc, float *temp_C);

/**
 * @brief Đọc giá trị cảm biến điện áp.
 * @details Công thức: voltage_V = ADC_raw × 60.0 / 4095
 *          Phạm vi đầu ra: 0 – 60V
 * @param[out] voltage_adc Giá trị ADC thô (12-bit).
 * @param[out] voltage_V   Điện áp đã chuyển đổi (V).
 * @return STD_OK nếu thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType IoHwAb_ReadVoltage(uint16_t *voltage_adc, float *voltage_V);

/**
 * @brief Đọc giá trị cảm biến dòng điện.
 * @details Công thức: current_A = ADC_raw × 50.0 / 4095
 *          Phạm vi đầu ra: 0 – 50A
 * @param[out] current_adc Giá trị ADC thô (12-bit).
 * @param[out] current_A   Dòng điện đã chuyển đổi (A).
 * @return STD_OK nếu thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType IoHwAb_ReadCurrent(uint16_t *current_adc, float *current_A);

/**
 * @brief Đọc giá trị cảm biến moment xoắn.
 * @details Công thức: torque_Nm = ADC_raw × 120.0 / 4095
 *          Phạm vi đầu ra: 0 – 120Nm
 * @param[out] torque_adc Giá trị ADC thô (12-bit).
 * @param[out] torque_Nm  Moment xoắn đã chuyển đổi (Nm).
 * @return STD_OK nếu thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType IoHwAb_ReadTorque(uint16_t *torque_adc, float *torque_Nm);

/**
 * @brief Đọc tốc độ vòng quay (RPM) từ cảm biến.
 * @details Đọc trực tiếp giá trị từ CSV, không cần chuyển đổi.
 * @param[out] rpm Tốc độ vòng quay (vòng/phút).
 * @return STD_OK nếu thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType IoHwAb_ReadRpm(uint16_t *rpm);

/**
 * @brief Đặt hướng quay động cơ.
 * @details Gọi Dio_WriteChannel(0, dir) để ghi giá trị direction vào CSV.
 * @param[in] dir Hướng quay: DIR_FWD (thuận) hoặc DIR_REV (ngược).
 * @return STD_OK luôn thành công.
 */
Std_ReturnType IoHwAb_SetDirection(direction_e dir);

/**
 * @brief Đặt duty cycle PWM cho động cơ.
 * @details Gọi Pwm_SetDutyCycle(0, duty) để ghi giá trị duty vào CSV.
 *          Giá trị sẽ được giới hạn tối đa 100%.
 * @param[in] duty_percent Giá trị duty cycle (0–100%).
 * @return STD_OK luôn thành công.
 */
Std_ReturnType IoHwAb_SetDutyPercent(uint16_t duty_percent);

#endif /* IOHWAB_H */
