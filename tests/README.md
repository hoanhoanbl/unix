# Kế hoạch kiểm thử

Thành viên 3 cập nhật bảng sau khi các thành viên hoàn thiện chức năng.
Hiện chưa chạy các ca nghiệm thu sản phẩm: `get_attributes()` vẫn là stub.

## Kiểm tra khung ban đầu

Đã kiểm tra bằng GCC 13.2 trên Windows (MSYS2/MinGW), chưa nghiệm thu trên Linux:

- Biên dịch ba file với `-Wall -Wextra -Wpedantic -Werror`: đạt.
- Chạy không có tham số: in usage và trả mã `1`.
- Chạy với đường dẫn `README.md` hoặc tên có khoảng trắng: trả mã `1` và báo
  `Function not implemented`, đúng với stub `ENOSYS` hiện tại.
- Build qua Makefile bằng `mingw32-make` trong đường dẫn tạm chỉ có ký tự ASCII: đạt.
  Make trên máy kiểm tra bị lỗi khi thư mục có ký tự Hàn; dùng GCC trực tiếp tại đó.
- File nhị phân `fileinfo.exe` được Git bỏ qua.

Các kiểm tra trên chỉ xác nhận khung được nối và build được; chưa xác nhận tính đúng
của việc lấy/hiển thị metadata. Phần POSIX hoàn chỉnh cần được kiểm tra lại trên Linux.

## Ca nghiệm thu sau khi hoàn thiện

| Ca kiểm thử | Kết quả mong đợi khi hoàn thiện | Kết quả thực tế |
|---|---|---|
| Không truyền đối số hoặc truyền thừa | In usage, mã khác 0 | Chưa kiểm thử |
| `--help` | In hướng dẫn, mã 0 | Chưa kiểm thử |
| File thường | Đúng loại, size, quyền, owner/group, thời gian | Chưa kiểm thử |
| File rỗng | Size bằng 0 | Chưa kiểm thử |
| Thư mục | Đúng loại directory và thuộc tính của thư mục | Chưa kiểm thử |
| Tên có khoảng trắng/tiếng Việt | Nhận đủ đường dẫn, hiển thị đúng | Chưa kiểm thử |
| Đường dẫn tương đối, tuyệt đối, `.` | Lấy được thuộc tính | Chưa kiểm thử |
| File ẩn | Lấy được thuộc tính | Chưa kiểm thử |
| Đường dẫn không tồn tại | Lỗi kèm đường dẫn, mã khác 0 | Chưa kiểm thử |
| Không có quyền tìm kiếm thư mục cha | Báo lỗi quyền truy cập | Chưa kiểm thử |
| File không có quyền đọc, thư mục cha cho phép | Vẫn lấy được metadata | Chưa kiểm thử |
| Symbolic link đến file/thư mục | Nhận diện symbolic link, thông tin của link | Chưa kiểm thử |
| Symbolic link bị gãy | Vẫn lấy được metadata của link | Chưa kiểm thử |
| Hard link | Cùng inode/device với file gốc; số link phù hợp | Chưa kiểm thử |
| Quyền đặc biệt | Chuỗi quyền có `s/S/t/T` đúng | Chưa kiểm thử |
| File lớn | Không tràn số khi in kích thước | Chưa kiểm thử |

## Cách đối chiếu trên Linux

```bash
./fileinfo ./README.md
stat ./README.md
ls -ld ./README.md
```

Với symbolic link, đối chiếu `stat <link>` (không dùng `-L`, vì chương trình mặc định
lấy thông tin của chính link). So sánh giá trị thuộc tính, không cần giống cách căn dòng.
Chạy các ca kiểm tra quyền bằng tài khoản thường, tránh chạy bằng root.
Chỉ tạo và thay quyền trên dữ liệu thử riêng; không dùng file quan trọng.
