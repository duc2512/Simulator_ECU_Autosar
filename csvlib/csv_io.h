/**
 * @file csv_io.h
 * @brief Thư viện đọc/ghi file CSV dạng key,value.
 * @details Thay thế lớp truy cập phần cứng (HAL ảo).
 *          Tất cả MCAL driver sử dụng thư viện này để đọc/ghi
 *          giá trị cảm biến và actuator thông qua file CSV.
 */

#ifndef CSV_IO_H
#define CSV_IO_H

#include <stddef.h>

/**
 * @brief Khởi tạo đường dẫn file CSV.
 * @details Nếu không gọi hàm này, đường dẫn mặc định là "UI/data.csv".
 * @param[in] path Đường dẫn tuyệt đối hoặc tương đối tới file CSV.
 * @return 0 nếu thành công, -1 nếu path là NULL.
 */
int csv_init(const char *path);

/**
 * @brief Đọc giá trị integer từ file CSV theo key.
 * @details Tìm dòng có key trùng khớp, parse giá trị sau dấu phẩy thành int.
 * @param[in]  key Tên key cần tìm (vd: "temp", "voltage").
 * @param[out] out Con trỏ nhận giá trị integer đọc được.
 * @return 0 nếu tìm thấy và đọc thành công, -1 nếu lỗi hoặc không tìm thấy.
 */
int csv_getInt(const char *key, int *out);

/**
 * @brief Ghi/cập nhật giá trị integer vào file CSV theo key.
 * @details Nếu key đã tồn tại thì cập nhật giá trị, nếu chưa thì thêm mới.
 *          Sử dụng file tạm (.tmp) rồi rename để đảm bảo an toàn dữ liệu.
 * @param[in] key   Tên key cần ghi (vd: "duty", "direction").
 * @param[in] value Giá trị integer cần ghi.
 */
void csv_setInt(const char *key, int value);

/**
 * @brief Đọc giá trị chuỗi từ file CSV theo key.
 * @details Tìm dòng có key trùng khớp, copy phần sau dấu phẩy vào buffer.
 * @param[in]  key    Tên key cần tìm (vd: "can").
 * @param[out] buf    Buffer nhận chuỗi kết quả.
 * @param[in]  buflen Kích thước tối đa của buffer.
 * @return 0 nếu tìm thấy, -1 nếu lỗi hoặc không tìm thấy.
 */
int csv_getString(const char *key, char *buf, size_t buflen);

#endif /* CSV_IO_H */
