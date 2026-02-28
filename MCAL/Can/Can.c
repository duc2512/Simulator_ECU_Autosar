/**
 * @file Can.c
 * @brief Hiện thực Driver CAN.
 * @details Đọc và phân tích CAN frame từ file CSV.
 *          CAN frame được lưu dưới dạng chuỗi tại key "can":
 *          "0x3F0 8 03 80 25 00 00 00 00 00"
 *          Sau khi parse, dữ liệu được chuyển lên CanIf (Communication layer).
 */

#include "Can.h"
#include "..\..\csvlib\csv_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/**
 * @brief Khởi tạo module CAN.
 * @details In thông báo "Can_Init" ra console.
 */
void Can_Init(void) { printf("Can_Init\n"); }

/**
 * @brief Nhận và phân tích CAN frame từ file CSV.
 * @details Quy trình parse chuỗi:
 *          1. Đọc CAN ID (hỗ trợ hex 0x... hoặc decimal)
 *          2. Đọc DLC (Data Length Code)
 *          3. Đọc từng data byte (hex)
 *
 * @param[out] canId Con trỏ nhận CAN ID (32-bit).
 * @param[out] data  Mảng nhận data bytes (tối đa 8 byte).
 * @param[out] dlc   Con trỏ nhận Data Length Code.
 * @return STD_OK nếu nhận thành công, STD_NOT_OK nếu lỗi.
 */
Std_ReturnType Can_Receive(uint32_t *canId, uint8_t *data, uint8_t *dlc) {
  char buf[256];
  if (csv_getString("can", buf, sizeof(buf)) != 0)
    return STD_NOT_OK;

  /* Bước 1: Parse CAN ID */
  char *s = buf;
  char idstr[32];
  if (sscanf(s, "%31s", idstr) != 1)
    return STD_NOT_OK;
  uint32_t id = 0;
  if (strncmp(idstr, "0x", 2) == 0) {
    id = (uint32_t)strtoul(idstr, NULL, 16);
  } else {
    id = (uint32_t)strtoul(idstr, NULL, 10);
  }

  /* Bước 2: Parse DLC */
  s = strchr(s, ' ');
  if (!s)
    return STD_NOT_OK;
  while (*s == ' ')
    s++;
  int n = 0;
  if (sscanf(s, "%d", &n) != 1)
    return STD_NOT_OK;

  /* Bước 3: Parse data bytes */
  int idx = 0;
  s = strchr(s, ' ');
  if (!s)
    return STD_NOT_OK;
  while (*s == ' ')
    s++;
  for (int i = 0; i < n && i < 8; i++) {
    int byte = 0;
    if (sscanf(s, "%x", &byte) != 1)
      break;
    data[i] = (uint8_t)byte;
    idx++;
    char *sp = strchr(s, ' ');
    if (!sp)
      break;
    s = sp + 1;
  }
  *dlc = (uint8_t)idx;
  if (canId)
    *canId = id;
  printf("Can_Receive: id=0x%X dlc=%u\n", id, *dlc);
  return STD_OK;
}

/**
 * @brief Hàm poll cấp cao: đọc CAN frame và chuyển lên CanIf.
 * @details Gọi Can_Receive() để lấy frame, nếu OK thì gọi
 *          CanIf_Receive(id, data, dlc) để bắt đầu quá trình
 *          định tuyến trong Communication stack.
 */
void Can_MainFunction_Read(void) {
  uint32_t id = 0;
  uint8_t data[8];
  uint8_t dlc = 0;
  if (Can_Receive(&id, data, &dlc) == STD_OK) {
    /* Chuyển tới tầng CanIf */
    extern int CanIf_Receive(uint32_t canId, uint8_t *data, uint8_t dlc);
    CanIf_Receive(id, data, dlc);
  }
}
