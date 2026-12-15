# Phân công nhiệm vụ — nhóm 3 thành viên

Điền tên thật thay cho Thành viên 1/2/3 khi nhóm chốt phân công.
Các ô trống bên dưới là việc **chưa hoàn thành**, không phải chức năng đã có.

## Phạm vi chung

- Chương trình C chạy trên terminal NetBSD. Máy ảo **NetBSD 10.1 (amd64)** của
  nhóm trong VirtualBox là môi trường kiểm thử bản tích hợp và demo.
- Thành viên có thể phát triển trên các bản NetBSD khác và dùng chung mã nguồn
  qua Git. Dùng các API POSIX cho chức năng chính.
- Nhận một đường dẫn file hoặc thư mục qua đối số dòng lệnh.
- Hiển thị metadata của chính đối tượng đó; nhận diện được symbolic link.
- Không cần liệt kê nội dung thư mục, duyệt đệ quy hay thay đổi file.

## Thành viên 1 — Lấy thuộc tính

**Tên:** ................................

**File phụ trách:** `src/attributes.c`.

- [ ] Hoàn thiện `get_attributes()` bằng `lstat()`.
- [ ] Trả `0` khi thành công; trả `-1` và giữ `errno` phù hợp khi lỗi.
- [ ] Không in kết quả/lỗi trong hàm này: để `main.c` xử lý thông báo.
- [ ] Hoàn thiện `get_file_type()` bằng `S_ISREG`, `S_ISDIR`, `S_ISLNK`,
      `S_ISFIFO`, `S_ISSOCK`, `S_ISCHR`, `S_ISBLK`; có giá trị dự phòng `Unknown`.
- [ ] Thử file thường, thư mục, symbolic link, link bị gãy và đường dẫn sai.
- [ ] Xác nhận link bị gãy vẫn lấy được thuộc tính của chính link.

**Bàn giao:** hai hàm đúng hợp đồng trong `include/fileinfo.h`, không có placeholder
và không phát sinh cảnh báo khi biên dịch.

## Thành viên 2 — Định dạng và hiển thị

**Tên:** ................................

**File phụ trách:** `src/display.c`.

- [ ] Hoàn thiện `print_attributes()` từ `struct stat` có sẵn.
- [ ] In đường dẫn và loại đối tượng qua `get_file_type()` của thành viên 1.
- [ ] In kích thước byte, inode và số hard link.
- [ ] Hiển thị quyền dạng ký tự (ví dụ `-rw-r--r--`) và bát phân (ví dụ `0644`).
- [ ] Xử lý setuid, setgid, sticky bit (`s/S/t/T`) khi định dạng quyền. Makefile
      bật `_XOPEN_SOURCE=700` để dùng `S_ISVTX` trên NetBSD.
- [ ] Tra tên user/group bằng `getpwuid()`/`getgrgid()`; luôn hiển thị UID/GID,
      dùng ID làm dự phòng nếu không tra được tên.
- [ ] Định dạng `atime`, `mtime`, `ctime` thành ngày giờ dễ đọc, có múi giờ.
- [ ] Ghi đúng `ctime` là thời điểm thay đổi trạng thái, không phải thời gian tạo.
- [ ] Ghi rõ kích thước thư mục không phải tổng dung lượng nội dung bên trong.
- [ ] Kiểm tra định dạng số phù hợp, không giả định kích thước/inode là `int`.

**Bàn giao:** bảng thuộc tính rõ ràng trên terminal; không tự lấy lại metadata
bằng `stat()`/`lstat()` trong phần hiển thị.

## Thành viên 3 — CLI, tích hợp và kiểm thử

**Tên:** ................................

**File phụ trách:** `src/main.c`, `Makefile`, `README.md`, `tests/`.

- [ ] Kiểm tra số lượng tham số và in hướng dẫn dùng khi sai.
- [ ] Thêm `--help` để hiển thị cách sử dụng và trả mã `0`.
- [ ] Gọi hàm lấy thuộc tính rồi gọi hàm hiển thị theo giao diện đã thống nhất.
- [ ] Báo lỗi kèm đường dẫn và nguyên nhân qua `stderr`.
- [ ] Trả mã `0` khi thành công, khác `0` khi thất bại.
- [ ] Xác nhận `uname -sr` và `uname -m` trên máy demo để ghi lại phiên bản và
      kiến trúc. Kiểm tra `cc`, `make`, sau đó chạy `make clean && make`.
- [ ] Thực hiện các ca trong `tests/README.md` trên máy demo. Đối chiếu kết quả với
      `stat -x` và `ls -ld` của NetBSD theo hướng dẫn trong `README.md`.
- [ ] Ghi kết quả thực tế; báo lỗi cho người phụ trách và kiểm tra lại sau khi sửa.
- [ ] Cập nhật hướng dẫn build/chạy theo chương trình cuối cùng.

**Bàn giao:** chương trình tích hợp chạy được trên NetBSD 10.1, hướng dẫn sử dụng
và kết quả kiểm thử. Thành viên 1/2 vẫn tự kiểm tra phần mình trước khi bàn giao.

## Giao diện dùng chung — thống nhất trước khi code

`include/fileinfo.h` là hợp đồng chung; chỉ sửa sau khi cả nhóm thống nhất.

```c
int get_attributes(const char *path, struct stat *attributes);
const char *get_file_type(mode_t mode);
void print_attributes(const char *path, const struct stat *attributes);
```

- `main()` nhận đường dẫn, truyền một `struct stat` cho `get_attributes()`.
- Chỉ gọi `print_attributes()` khi lấy thuộc tính thành công.
- `get_file_type()` trả chuỗi tĩnh; bên gọi không giải phóng chuỗi.
- Không đổi chữ ký hàm riêng lẻ, không ghi đè thay đổi của thành viên khác.
- Các hàm hỗ trợ định dạng có thể để `static` trong `display.c`.

## Thứ tự phối hợp

1. Cả nhóm đọc header, nhận file phụ trách và tạo nhánh riêng.
2. Thành viên 1 và 2 triển khai song song theo hợp đồng trên. Thành viên 2 có thể
   tạm dùng một `struct stat` mẫu trong bản thử riêng, không đưa dữ liệu giả vào bản nộp.
3. Thành viên 3 thử build khung trên máy NetBSD 10.1, rồi chuẩn bị CLI và ca kiểm thử.
4. Ghép phần lấy thuộc tính trước, phần hiển thị sau; build lại sau mỗi lần ghép.
5. Thành viên 3 chạy toàn bộ ca kiểm thử; mỗi người sửa lỗi phần mình.
6. Cả nhóm xác nhận hết placeholder trước khi đánh dấu sản phẩm hoàn thành.

## Điều kiện hoàn thành sản phẩm

- [ ] Không còn stub `ENOSYS` hoặc nội dung hiển thị `not implemented`.
- [ ] Build sạch cảnh báo bằng `make` trên máy demo NetBSD 10.1 (amd64).
- [ ] File, thư mục và symbolic link hiển thị đúng các thuộc tính đã chốt.
- [ ] Sai đường dẫn, thiếu tham số và thiếu quyền đều được xử lý rõ ràng.
- [ ] Có kết quả kiểm thử thực tế, không chỉ danh sách test dự kiến.

**Tùy chọn sau khi xong phần chính:** hiển thị đích symbolic link bằng `readlink()`,
thông tin device/block, hỗ trợ nhiều đường dẫn. Thống nhất người phụ trách trước khi thêm.
