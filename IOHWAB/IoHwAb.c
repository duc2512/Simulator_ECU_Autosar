/**
 * @file IoHwAb.c
 * @brief Hiện thực IO Hardware Abstraction Layer.
 * @details Chuyển đổi giá trị ADC thô (12-bit, 0–4095) sang đơn vị vật lý
 *          bằng công thức tuyến tính: physical = ADC_raw × X_MAX / ADC_MAX
 *
 *          Bảng chuyển đổi:
 *          | Cảm biến  | X_MAX  | Đơn vị |
 *          |-----------|--------|--------|
 *          | Nhiệt độ  | 200    | °C     |
 *          | Điện áp   | 60     | V      |
 *          | Dòng điện | 50     | A      |
 *          | Moment    | 120    | Nm     |
 *          | RPM       | trực tiếp | RPM |
 */

#include "IoHwAb.h"
#include "..\MCAL\Adc\Adc.h"
#include "..\MCAL\Dio\Dio.h"
#include "..\MCAL\Pwm\Pwm.h"
#include "..\csvlib\csv_io.h"
#include <stdio.h>


/** @brief Giá trị tối đa của ADC 12-bit (2^12 - 1 = 4095). */
#define ADC_MAX 4095.0f

/**
 * @brief Đọc cảm biến nhiệt độ.
 * @details Công thức: temp_C = ADC_raw × 200.0 / 4095
 * @param[out] temp_adc Giá trị ADC thô.
 * @param[out] temp_C   Nhiệt độ (°C).
 * @return STD_OK/STD_NOT_OK.
 */
Std_ReturnType IoHwAb_ReadTemp(uint16_t *temp_adc, float *temp_C) {
  if (!temp_adc || !temp_C)
    return STD_NOT_OK;
  int val = 0;
  if (csv_getInt("temp", &val) != 0)
    return STD_NOT_OK;
  *temp_adc = (uint16_t)val;
  *temp_C = (*temp_adc) * 200.0f / ADC_MAX;
  return STD_OK;
}

/**
 * @brief Đọc cảm biến điện áp.
 * @details Công thức: voltage_V = ADC_raw × 60.0 / 4095
 * @param[out] voltage_adc Giá trị ADC thô.
 * @param[out] voltage_V   Điện áp (V).
 * @return STD_OK/STD_NOT_OK.
 */
Std_ReturnType IoHwAb_ReadVoltage(uint16_t *voltage_adc, float *voltage_V) {
  if (!voltage_adc || !voltage_V)
    return STD_NOT_OK;
  int val = 0;
  if (csv_getInt("voltage", &val) != 0)
    return STD_NOT_OK;
  *voltage_adc = (uint16_t)val;
  *voltage_V = (*voltage_adc) * 60.0f / ADC_MAX;
  return STD_OK;
}

/**
 * @brief Đọc cảm biến dòng điện.
 * @details Công thức: current_A = ADC_raw × 50.0 / 4095
 * @param[out] current_adc Giá trị ADC thô.
 * @param[out] current_A   Dòng điện (A).
 * @return STD_OK/STD_NOT_OK.
 */
Std_ReturnType IoHwAb_ReadCurrent(uint16_t *current_adc, float *current_A) {
  if (!current_adc || !current_A)
    return STD_NOT_OK;
  int val = 0;
  if (csv_getInt("current", &val) != 0)
    return STD_NOT_OK;
  *current_adc = (uint16_t)val;
  *current_A = (*current_adc) * 50.0f / ADC_MAX;
  return STD_OK;
}

/**
 * @brief Đọc cảm biến moment xoắn.
 * @details Công thức: torque_Nm = ADC_raw × 120.0 / 4095
 * @param[out] torque_adc Giá trị ADC thô.
 * @param[out] torque_Nm  Moment xoắn (Nm).
 * @return STD_OK/STD_NOT_OK.
 */
Std_ReturnType IoHwAb_ReadTorque(uint16_t *torque_adc, float *torque_Nm) {
  if (!torque_adc || !torque_Nm)
    return STD_NOT_OK;
  int val = 0;
  if (csv_getInt("torque", &val) != 0)
    return STD_NOT_OK;
  *torque_adc = (uint16_t)val;
  *torque_Nm = (*torque_adc) * 120.0f / ADC_MAX;
  return STD_OK;
}

/**
 * @brief Đọc tốc độ vòng quay.
 * @details Đọc trực tiếp từ CSV, không cần chuyển đổi đơn vị.
 * @param[out] rpm Tốc độ (RPM).
 * @return STD_OK/STD_NOT_OK.
 */
Std_ReturnType IoHwAb_ReadRpm(uint16_t *rpm) {
  if (!rpm)
    return STD_NOT_OK;
  int val = 0;
  if (csv_getInt("rpm", &val) != 0)
    return STD_NOT_OK;
  *rpm = (uint16_t)val;
  return STD_OK;
}

/**
 * @brief Đặt hướng quay động cơ.
 * @details Ánh xạ tới kênh Dio 0: DIR_FWD=1 (thuận), DIR_REV=0 (ngược).
 * @param[in] dir Hướng quay.
 * @return STD_OK.
 */
Std_ReturnType IoHwAb_SetDirection(direction_e dir) {
  Dio_WriteChannel(0, (uint8_t)dir);
  return STD_OK;
}

/**
 * @brief Đặt duty cycle PWM.
 * @details Giới hạn giá trị tối đa 100%, gọi Pwm_SetDutyCycle(0, duty).
 * @param[in] duty_percent Phần trăm duty (0–100%).
 * @return STD_OK.
 */
Std_ReturnType IoHwAb_SetDutyPercent(uint16_t duty_percent) {
  if (duty_percent > 100)
    duty_percent = 100;
  Pwm_SetDutyCycle(0, duty_percent);
  return STD_OK;
}
