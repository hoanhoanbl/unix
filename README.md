# File and Directory Attributes

Chương trình C lấy thuộc tính của file hoặc thư mục và hiển thị trên terminal.
Nhóm phát triển trên NetBSD. Máy ảo **NetBSD 10.1 (amd64) trong Oracle VirtualBox**
là môi trường chuẩn để kiểm thử bản tích hợp và demo.

## Trạng thái ban đầu

Đây là **khung project cho nhóm 3 người**, chưa phải chương trình hoàn chỉnh.
Các file đã được nối với nhau để biên dịch được. `get_attributes()` hiện trả lỗi
`ENOSYS` (chưa triển khai), còn phần hiển thị là placeholder. Vì vậy chạy với một
đường dẫn bất kỳ hiện sẽ báo lỗi chưa triển khai; đây là hành vi có chủ đích.

Xem **[TASKS.md](TASKS.md)** để biết nhiệm vụ, file phụ trách và tiêu chí hoàn thành.

## Cấu trúc

```text
unix/
├── include/
│   └── fileinfo.h       # Khai báo hàm dùng chung
├── src/
│   ├── attributes.c     # Thành viên 1: lấy thuộc tính, nhận diện loại
│   ├── display.c        # Thành viên 2: định dạng, hiển thị
│   └── main.c           # Thành viên 3: CLI, tích hợp
├── tests/
│   └── README.md        # Các trường hợp kiểm thử cần thực hiện
├── Makefile
├── README.md
└── TASKS.md             # Phân công công việc
```

## Biên dịch trên NetBSD

Dùng `cc` và `make` của NetBSD. Kiểm tra môi trường trong terminal của máy ảo.

```sh
uname -sr
uname -m
command -v cc
command -v make
make
```

Nếu thiếu trình biên dịch hoặc header C, kiểm tra bộ phát triển `comp` theo
[hướng dẫn cài đặt NetBSD 10.1 amd64](https://ftp.netbsd.org/pub/NetBSD/NetBSD-10.1/amd64/INSTALL.html).
Dùng `make clean` để xóa bản đã biên dịch. Bạn cũng có thể gọi `cc` trực tiếp.

```sh
cc -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Wpedantic -Iinclude \
    src/main.c src/attributes.c src/display.c -o fileinfo
```

Sau khi hoàn thiện, mỗi lần chạy nhận **một đường dẫn**. Thành công trả mã `0`,
lỗi trả mã khác `0`. Thông tin ghi ra `stdout`, lỗi ghi ra `stderr`.

## Demo trên NetBSD 10.1

Khi các phần đã được tích hợp, chạy `make clean && make` trong thư mục repo trên
máy ảo demo. Xem thuộc tính của một file, một thư mục và một liên kết mềm, sau đó
thử một đường dẫn không tồn tại.

```sh
demo_dir=$(mktemp -d) || exit 1
ln -s "$PWD/README.md" "$demo_dir/readme-link"
./fileinfo ./README.md
./fileinfo ./src
./fileinfo "$demo_dir/readme-link"
./fileinfo "$demo_dir/missing"
stat -x ./README.md ./src "$demo_dir/readme-link"
ls -ld ./README.md ./src "$demo_dir/readme-link"
rm "$demo_dir/readme-link"
rmdir "$demo_dir"
```

Đối chiếu các giá trị thuộc tính. `stat -x` mặc định đọc thuộc tính của chính
liên kết mềm, giống `lstat()` trong chương trình. Xem [stat(1) trên NetBSD 10.1](https://man.netbsd.org/NetBSD-10.1/stat.1).

## Làm việc nhóm

1. Mỗi người clone repo và đọc `TASKS.md`. Thành viên dùng bản NetBSD khác có
   thể biên dịch từ cùng mã nguồn bằng `make` trên máy mình.
2. Tạo nhánh cá nhân từ `main` mới nhất: `feature/attributes`, `feature/display`,
   hoặc `feature/cli-tests`.
3. Làm trong file được phân công. Thống nhất với nhóm trước khi đổi `fileinfo.h`.
4. Kiểm tra phần mình, commit, push nhánh và tạo pull request để nhóm ghép vào `main`.
5. Thành viên 3 tích hợp và ghi kết quả kiểm thử; cả nhóm cùng sửa lỗi phần mình.
