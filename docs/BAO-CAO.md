# Báo cáo Đề 7 — Thuộc tính file và thư mục trên NetBSD

**Nhóm:** Hậu · Yên · Hoàng

**Sản phẩm:** `fileinfo`, chương trình C chạy trên terminal NetBSD 10.1 amd64

## Mục tiêu và phạm vi

`fileinfo` nhận một hoặc nhiều đường dẫn và in metadata của từng đối tượng. Chương trình đọc được file thường, thư mục, symbolic link, FIFO, socket, thiết bị ký tự và thiết bị khối. Khi gặp một đường dẫn lỗi, chương trình vẫn xử lý các đường dẫn còn lại. Phạm vi chỉ gồm metadata của đối tượng được chỉ định. Với thư mục, `Size` là kích thước do hệ thống file báo cho thư mục đó, không phải tổng kích thước các file bên trong.

## Thiết kế chương trình

| Thành phần | Trách nhiệm | Phụ trách |
|---|---|---|
| [`src/main.c`](../src/main.c) | Phân tích đối số, gọi các bước xử lý theo từng đường dẫn và trả mã thoát | Hoàng |
| [`src/attributes.c`](../src/attributes.c) | Lấy `struct stat`, phân loại, định dạng quyền và đọc đích link | Hậu |
| [`src/display.c`](../src/display.c) | Trình bày metadata, tra chủ sở hữu và nhóm, định dạng thời gian | Yên |
| [`include/fileinfo.h`](../include/fileinfo.h) | Khai báo giao diện dùng chung giữa các thành phần | Cả nhóm |

Luồng xử lý là `getopt()` → duyệt đường dẫn → `get_attributes()` → `print_attributes()`. CLI gọi hàm hiển thị khi lấy được metadata. Bản ghi giữa hai đối tượng hợp lệ được ngăn bằng một dòng trống. Các thông báo lỗi đi qua `stderr`.

## Đọc metadata và xử lý link

`struct stat` lưu inode (`st_ino`), thiết bị chứa đối tượng (`st_dev`), số hard link (`st_nlink`), loại và quyền (`st_mode`), kích thước (`st_size`), UID/GID và thời gian. Một inode nhận diện đối tượng trong hệ thống file tương ứng. Hai hard link đến cùng đối tượng có cùng cặp thiết bị/inode. `st_rdev` mô tả thiết bị được đại diện bởi file thiết bị, còn `st_dev` chỉ thiết bị chứa inode của file đó. Các macro `S_IS*` nhận diện loại đối tượng từ `st_mode`. [NetBSD stat(2)](https://man.netbsd.org/NetBSD-10.1/stat.2)

Mặc định, `lstat()` đọc metadata của chính symbolic link. `-L` chọn `stat()` để đọc metadata của đích, vì vậy link gãy vẫn mô tả được ở chế độ mặc định và báo lỗi với `-L`. `readlink()` đọc chuỗi đích sau khi chương trình đã chụp metadata của link để giữ giá trị atime đã lấy. Hàm bao của chương trình thêm byte NUL và trả `ENAMETOOLONG` nếu bộ đệm không đủ. [NetBSD stat(2)](https://man.netbsd.org/NetBSD-10.1/stat.2) · [NetBSD readlink(2)](https://man.netbsd.org/NetBSD-10.1/readlink.2)

## Quyền, chủ sở hữu và thời gian

- `Mode` có một ký tự loại và ba nhóm `rwx` cho chủ sở hữu, nhóm và người khác. Dạng bát phân dùng `st_mode & 07777`, chẳng hạn `0644`. Bit setuid/setgid hiện `s` khi vị trí tương ứng có quyền `x`, hoặc `S` khi thiếu `x`. Sticky bit hiện `t` hoặc `T` ở vị trí thực thi của nhóm người khác. Thư mục `1777` là ví dụ hiển thị `drwxrwxrwt`. [NetBSD chmod(2)](https://man.netbsd.org/NetBSD-10.1/chmod.2)
- `Owner` và `Group` tra tên bằng `getpwuid()` và `getgrgid()`, từ cơ sở dữ liệu tài khoản và nhóm của hệ thống. `/etc/passwd` và `/etc/group` chứa thông tin tài khoản và nhóm cục bộ. Chương trình luôn in ID số và dùng `(unknown)` khi không tra được tên.
- `Access` là thời gian truy cập, `Modify` là thời gian sửa nội dung, `Change` là thời gian đổi trạng thái inode và `Birth` là thời gian tạo nếu hệ thống file cung cấp. Bản NetBSD dùng các trường `timespec` để in phần nano giây và múi giờ. [NetBSD stat(2)](https://man.netbsd.org/NetBSD-10.1/stat.2)

## Giao diện dòng lệnh và mã thoát

`getopt()` xử lý `-L`, `-h` và dấu kết thúc tùy chọn `--`. Chương trình nhận `--help` ở đối số đầu tiên và bắt đầu duyệt đường dẫn tại `optind`. Khi `stat()` hoặc `lstat()` thất bại, chương trình giữ `errno` rồi dùng `strerror()` để tạo thông báo có tên đường dẫn. [NetBSD getopt(3)](https://man.netbsd.org/NetBSD-10.1/getopt.3) · [NetBSD stat(2)](https://man.netbsd.org/NetBSD-10.1/stat.2)

| Mã | Ý nghĩa |
|---:|---|
| `0` | Tất cả đường dẫn xử lý thành công, hoặc người dùng yêu cầu trợ giúp |
| `1` | Ít nhất một đường dẫn lỗi |
| `2` | Sai tùy chọn hoặc thiếu đường dẫn |

## Build, kiểm thử và demo

Máy demo là VM NetBSD 10.1 amd64 của Hoàng, dùng `cc` 10.5.0 và `make` có sẵn
trong hệ thống. Cờ `_XOPEN_SOURCE=700` bật các khai báo POSIX cần dùng, còn
`_NETBSD_SOURCE` cho phép truy cập các trường và macro riêng của NetBSD như
`st_birthtim`, `major()` và `minor()`. Chương trình liên kết với thư viện C chuẩn.

```sh
make clean && make EXTRA_CFLAGS=-Werror
make check
```

Script kiểm thử tạo dữ liệu tạm và đối chiếu metadata với `stat -f` và `stat -x` của NetBSD. Các nhóm ca gồm CLI, nhiều đường dẫn, quyền và bit đặc biệt, link gãy, thiết bị, file thưa lớn hơn 4 GiB và thời gian tới nano giây. [Môi trường và kết quả kiểm thử](../tests/README.md) ghi rõ bản chạy, kết quả và lý do của ca bỏ qua nếu có. [Kịch bản demo](DEMO.md) có lệnh, kết quả mong đợi và phần trình bày của từng thành viên.
