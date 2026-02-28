/**
 * @file main.c
 * @brief Điểm vào chương trình - Application Layer.
 * @details Demo toàn bộ hệ thống ECU mô phỏng:
 *          1. Khởi tạo CSV và các MCAL driver
 *          2. Đặt PWM duty cycle và hướng quay qua IoHwAb
 *          3. Đọc 5 cảm biến (temp, voltage, current, torque, rpm) qua IoHwAb
 *          4. Đọc CAN frame và định tuyến qua Communication stack
 *          5. Lấy giá trị Engine RPM đã giải mã từ Com
 *
 *          Kiến trúc phân lớp: Application → IoHwAb → MCAL → csvlib → CSV file
 *                              Application → Can → CanIf → PduR → Com
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>


#include "Communication/Com/Com.h"
#include "IOHWAB/IoHwAb.h"
#include "MCAL/Adc/Adc.h"
#include "MCAL/Can/Can.h"
#include "MCAL/Dio/Dio.h"
#include "MCAL/Pwm/Pwm.h"
#include "csvlib/csv_io.h"


/**
 * @brief Hàm main - điểm vào chương trình.
 * @details Thực hiện tuần tự các bước demo:
 *          - Khởi tạo hệ thống (CSV + MCAL drivers)
 *          - Test actuator (PWM, DIO) qua IoHwAb
 *          - Test đọc cảm biến qua IoHwAb
 *          - Test Communication stack (CAN → CanIf → PduR → Com)
 * @return 0 khi chương trình kết thúc bình thường.
 */
int main(void) {
  printf("--- Project ECU: MCAL & CSV test (Giai doan 1) ---\n");

  /* Bước 1: Khởi tạo CSV và tất cả MCAL drivers */
  csv_init("UI/data.csv");

  Dio_Init();
  Pwm_Init();
  Adc_Init();
  Can_Init();

  /* Bước 2: Test điều khiển actuator qua IoHwAb */
  printf("--- Test Pwm (set duty 70) via IoHwAb ---\n");
  IoHwAb_SetDutyPercent(70);

  printf("--- Test Dio (set direction REV) via IoHwAb ---\n");
  IoHwAb_SetDirection(DIR_REV);

  /* Bước 3: Đọc các cảm biến vật lý qua IoHwAb */
  printf("--- Read physical sensors via IoHwAb ---\n");
  uint16_t adc_tmp;
  float tmpC;
  if (IoHwAb_ReadTemp(&adc_tmp, &tmpC) == STD_OK)
    printf("ADC=%u Temp=%.2f C\n", adc_tmp, tmpC);

  uint16_t adc_v;
  float v;
  if (IoHwAb_ReadVoltage(&adc_v, &v) == STD_OK)
    printf("ADC=%u V=%.2f V\n", adc_v, v);

  uint16_t adc_i;
  float i;
  if (IoHwAb_ReadCurrent(&adc_i, &i) == STD_OK)
    printf("ADC=%u I=%.2f A\n", adc_i, i);

  uint16_t adc_tq;
  float tq;
  if (IoHwAb_ReadTorque(&adc_tq, &tq) == STD_OK)
    printf("ADC=%u Torque=%.2f Nm\n", adc_tq, tq);

  uint16_t rpm;
  if (IoHwAb_ReadRpm(&rpm) == STD_OK)
    printf("RPM=%u\n", rpm);

  /* Bước 4: Đọc CAN frame và định tuyến qua Communication stack */
  printf("--- Read & route CAN frame ---\n");
  Can_MainFunction_Read();

  /* Bước 5: Lấy giá trị RPM đã giải mã từ Com buffer */
  uint16_t engineRpm = 0;
  if (Com_EngineSpeed(&engineRpm) == 0) {
    printf("Com Engine RPM buffer = %u\n", engineRpm);
  }

  printf("--- Done. Check UI/data.csv to see updated values (duty,direction) "
         "---\n");
  return 0;
}
