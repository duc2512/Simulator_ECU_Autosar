/**
 * @file csv_io.c
 * @brief Hiện thực thư viện đọc/ghi file CSV dạng key,value.
 * @details File CSV có định dạng mỗi dòng: key,value
 *          Hỗ trợ đọc int, đọc string, ghi int với cơ chế
 *          ghi qua file tạm (.tmp) rồi rename để tránh mất dữ liệu.
 */

#include "csv_io.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/** @brief Đường dẫn file CSV hiện tại (mặc định "UI/data.csv"). */
static char g_csv_path[512] = "UI/data.csv";

/**
 * @brief Khởi tạo đường dẫn file CSV.
 * @param[in] path Đường dẫn file CSV.
 * @return 0 nếu thành công, -1 nếu path là NULL.
 */
int csv_init(const char *path) {
  if (!path)
    return -1;
  strncpy(g_csv_path, path, sizeof(g_csv_path) - 1);
  g_csv_path[sizeof(g_csv_path) - 1] = '\0';
  return 0;
}

/**
 * @brief Đọc toàn bộ nội dung file vào bộ nhớ.
 * @details Cấp phát bộ nhớ động, caller chịu trách nhiệm gọi free().
 * @param[in] path Đường dẫn file cần đọc.
 * @return Con trỏ tới chuỗi null-terminated, NULL nếu lỗi.
 */
static char *read_file(const char *path) {
  FILE *f = fopen(path, "r");
  if (!f)
    return NULL;
  if (fseek(f, 0, SEEK_END) != 0) {
    fclose(f);
    return NULL;
  }
  long sz = ftell(f);
  rewind(f);
  char *buf = (char *)malloc((size_t)sz + 1);
  if (!buf) {
    fclose(f);
    return NULL;
  }
  size_t r = fread(buf, 1, (size_t)sz, f);
  buf[r] = '\0';
  fclose(f);
  return buf;
}

/**
 * @brief Đọc giá trị integer từ file CSV theo key.
 * @param[in]  key Tên key cần tìm.
 * @param[out] out Con trỏ nhận giá trị integer.
 * @return 0 nếu thành công, -1 nếu lỗi.
 */
int csv_getInt(const char *key, int *out) {
  if (!key || !out)
    return -1;
  char *data = read_file(g_csv_path);
  if (!data)
    return -1;
  int ret = -1;
  char *line = strtok(data, "\r\n");
  while (line) {
    char *comma = strchr(line, ',');
    if (comma) {
      size_t klen = (size_t)(comma - line);
      if (strlen(key) == klen && strncmp(line, key, klen) == 0) {
        const char *valstr = comma + 1;
        *out = atoi(valstr);
        ret = 0;
        break;
      }
    }
    line = strtok(NULL, "\r\n");
  }
  free(data);
  return ret;
}

/**
 * @brief Ghi/cập nhật giá trị integer vào file CSV theo key.
 * @details Nếu key tồn tại: cập nhật giá trị.
 *          Nếu key chưa tồn tại: thêm dòng mới.
 *          Sử dụng file tạm (.tmp) + rename để đảm bảo atomic write.
 * @param[in] key   Tên key cần ghi.
 * @param[in] value Giá trị integer.
 */
void csv_setInt(const char *key, int value) {
  if (!key)
    return;
  char *data = read_file(g_csv_path);

  /* Nếu file không tồn tại, tạo mới */
  FILE *f = NULL;
  char tmp_path[520];
  snprintf(tmp_path, sizeof(tmp_path), "%s.tmp", g_csv_path);

  if (!data) {
    f = fopen(tmp_path, "w");
    if (!f)
      return;
    fprintf(f, "%s,%d\n", key, value);
    fclose(f);
    remove(g_csv_path);
    rename(tmp_path, g_csv_path);
    return;
  }

  /* Sửa nội dung trong bộ nhớ và ghi lại */
  char *outbuf = (char *)malloc(strlen(data) + 512);
  if (!outbuf) {
    free(data);
    return;
  }
  outbuf[0] = '\0';

  char *line = strtok(data, "\r\n");
  int found = 0;
  while (line) {
    char *comma = strchr(line, ',');
    if (comma) {
      size_t klen = (size_t)(comma - line);
      if (strlen(key) == klen && strncmp(line, key, klen) == 0) {
        /* Thay giá trị cũ bằng giá trị mới */
        char newline[128];
        snprintf(newline, sizeof(newline), "%s,%d\n", key, value);
        strcat(outbuf, newline);
        found = 1;
      } else {
        strcat(outbuf, line);
        strcat(outbuf, "\n");
      }
    } else {
      strcat(outbuf, line);
      strcat(outbuf, "\n");
    }
    line = strtok(NULL, "\r\n");
  }

  /* Nếu key chưa tồn tại, thêm dòng mới */
  if (!found) {
    char newline[128];
    snprintf(newline, sizeof(newline), "%s,%d\n", key, value);
    strcat(outbuf, newline);
  }

  f = fopen(tmp_path, "w");
  if (f) {
    fwrite(outbuf, 1, strlen(outbuf), f);
    fclose(f);
    remove(g_csv_path);
    rename(tmp_path, g_csv_path);
  }

  free(outbuf);
  free(data);
}

/**
 * @brief Đọc giá trị chuỗi từ file CSV theo key.
 * @param[in]  key    Tên key cần tìm.
 * @param[out] buf    Buffer nhận chuỗi kết quả.
 * @param[in]  buflen Kích thước tối đa của buffer.
 * @return 0 nếu thành công, -1 nếu lỗi.
 */
int csv_getString(const char *key, char *buf, size_t buflen) {
  if (!key || !buf || buflen == 0)
    return -1;
  char *data = read_file(g_csv_path);
  if (!data)
    return -1;
  int ret = -1;
  char *line = strtok(data, "\r\n");
  while (line) {
    char *comma = strchr(line, ',');
    if (comma) {
      size_t klen = (size_t)(comma - line);
      if (strlen(key) == klen && strncmp(line, key, klen) == 0) {
        const char *valstr = comma + 1;
        strncpy(buf, valstr, buflen - 1);
        buf[buflen - 1] = '\0';
        ret = 0;
        break;
      }
    }
    line = strtok(NULL, "\r\n");
  }
  free(data);
  return ret;
}
