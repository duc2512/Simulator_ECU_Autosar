/**
 * @file Adc.h
 * @brief Driver ADC (Analog-to-Digital Converter) - MCAL Layer.
 * @details Cung cấp API để đọc giá trị analog từ các kênh cảm biến.
 *          Mô phỏng ADC 12-bit (0–4095) với 5 kênh: temp, voltage,
 *          current, torque, rpm. Giá trị được đọc từ file CSV.
 */

#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/***************
 * @typedef Adc_ChannelType
 * @brief Kiểu dữ liệu cho kênh ADC.
 * @details Ánh xạ: 0=temp, 1=voltage, 2=current, 3=torque, 4=rpm.
 */
typedef uint8_t Adc_ChannelType;

/***************
 * @typedef Adc_ValueType
 * @brief Kiểu dữ liệu cho giá trị ADC đọc được.
 * @details Giá trị 12-bit, phạm vi 0–4095.
 */
typedef uint16_t Adc_ValueType;

/** @brief Kênh ADC cho cảm biến nhiệt độ. */
#define ADC_CHANNEL_TEMP 0U
/** @brief Kênh ADC cho cảm biến điện áp. */
#define ADC_CHANNEL_VOLTAGE 1U
/** @brief Kênh ADC cho cảm biến dòng điện. */
#define ADC_CHANNEL_CURRENT 2U
/** @brief Kênh ADC cho cảm biến moment xoắn. */
#define ADC_CHANNEL_TORQUE 3U
/** @brief Kênh ADC cho cảm biến tốc độ vòng quay. */
#define ADC_CHANNEL_RPM 4U

/**
 * @brief Khởi tạo module ADC.
 * @details Thiết lập cấu hình ban đầu cho bộ chuyển đổi ADC.
 *          Trong mô phỏng, chỉ in thông báo khởi tạo.
 */
void Adc_Init(void);

/**
 * @brief Đọc giá trị ADC từ một kênh cụ thể.
 * @details Đọc giá trị integer tương ứng từ file CSV dựa trên channel ID.
 *          Ánh xạ channel → key CSV:
 *          - 0 → "temp"
 *          - 1 → "voltage"
 *          - 2 → "current"
 *          - 3 → "torque"
 *          - 4 → "rpm"
 * @param[in] channelId ID kênh ADC (0–4).
 * @return Giá trị ADC 12-bit (uint16_t), trả về 0 nếu kênh không hợp lệ.
 */
uint16_t Adc_ReadChannel(uint8_t channelId);

#endif /* ADC_H */
