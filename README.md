# File and Directory Attributes

Chương trình C lấy thuộc tính của file hoặc thư mục và hiển thị trên terminal.
Môi trường mục tiêu: **Linux/POSIX**; trên Windows dùng WSL có bản phân phối Linux
hoặc máy ảo Linux. Không cần giao diện đồ họa.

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

## Biên dịch và chạy trên Linux/WSL

Yêu cầu: GCC và GNU Make đã có sẵn.

```bash
make
./fileinfo ./README.md
./fileinfo ./src
./fileinfo "./ten co khoang trang.txt"
make clean
```

Nếu không dùng Make:

```bash
gcc -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic -Iinclude src/main.c src/attributes.c src/display.c -o fileinfo
```

Sau khi hoàn thiện, mỗi lần chạy nhận **một đường dẫn**. Thành công trả mã `0`,
lỗi trả mã khác `0`; thông tin ghi ra `stdout`, lỗi ghi ra `stderr`.

## Làm việc nhóm

1. Mỗi người clone repo và đọc `TASKS.md`.
2. Tạo nhánh cá nhân từ `main` mới nhất: `feature/attributes`, `feature/display`,
   hoặc `feature/cli-tests`.
3. Làm trong file được phân công. Thống nhất với nhóm trước khi đổi `fileinfo.h`.
4. Kiểm tra phần mình, commit, push nhánh và tạo pull request để nhóm ghép vào `main`.
5. Thành viên 3 tích hợp và ghi kết quả kiểm thử; cả nhóm cùng sửa lỗi phần mình.
