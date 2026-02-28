/**
 * @file Adc.c
 * @brief Hiện thực Driver ADC.
 * @details Đọc giá trị cảm biến từ file CSV thông qua csvlib.
 *          Mỗi kênh ADC được ánh xạ tới một key trong file CSV:
 *          channel 0="temp", 1="voltage", 2="current", 3="torque", 4="rpm".
 */

#include "Adc.h"
#include "..\..\csvlib\csv_io.h"
#include <stdio.h>
#include <string.h>


/**
 * @brief Bảng ánh xạ kênh ADC → key CSV.
 * @details Index mảng chính là channel ID.
 */
static const char *adc_keys[] = {"temp", "voltage", "current", "torque", "rpm"};

/**
 * @brief Khởi tạo module ADC.
 * @details In thông báo "Adc_Init" ra console.
 */
void Adc_Init(void) { printf("Adc_Init\n"); }

/**
 * @brief Đọc giá trị ADC từ kênh cụ thể.
 * @details Tra bảng adc_keys[] để lấy key CSV, rồi gọi csv_getInt() để đọc giá
 * trị.
 * @param[in] channelId ID kênh ADC (0–4).
 * @return Giá trị ADC (uint16_t), trả về 0 nếu kênh không hợp lệ hoặc đọc lỗi.
 */
uint16_t Adc_ReadChannel(uint8_t channelId) {
  if (channelId >= (sizeof(adc_keys) / sizeof(adc_keys[0])))
    return 0;
  int val = 0;
  if (csv_getInt(adc_keys[channelId], &val) == 0) {
    printf("Adc_ReadChannel: channel=%u key=%s value=%d\n", channelId,
           adc_keys[channelId], val);
    return (uint16_t)val;
  } else {
    printf("Adc_ReadChannel: channel=%u key=%s not found\n", channelId,
           adc_keys[channelId]);
    return 0;
  }
}
