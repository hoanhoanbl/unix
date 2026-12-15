# Kế hoạch và kết quả kiểm thử

Thành viên 3 phụ trách file này. Kết quả kiểm thử chính thức phải chạy **trên máy
demo** (NetBSD), bằng tài khoản thường (không dùng root). Mỗi người tự kiểm tra
phần mình trên máy ảo của mình.

## Môi trường

Mỗi người điền một cột ở Mốc 0, rồi nhóm chốt máy demo (ghi cả trong `TASKS.md`,
mục "Môi trường làm việc"):

| Mục | TV1 | TV2 | TV3 |
|---|---|---|---|
| Tên | ........ | ........ | ........ |
| `uname -sr` | ........ | ........ | ........ |
| `uname -m` | ........ | ........ | ........ |
| `cc --version` (dòng đầu) | ........ | ........ | ........ |
| Tên trường Birth trong `struct stat` | ........ | ........ | ........ |
| Là máy demo? (x) | | | |

Ngày kiểm thử cuối trên máy demo: ................

## Kiểm tra bản khung

- **2026-12-15**, trên máy ảo NetBSD của chủ repo, bản khung trước khi đổi header:
  `make` build được; chạy `./fileinfo Makefile` báo `Function not implemented`
  đúng với stub; `make clean` xóa file `fileinfo`.
- **2026-12-15**, máy ảo của chủ repo (NetBSD 10.1 amd64, `cc (nb3 20231008)
  10.5.0`), bản khung sau khi đổi header (commit `f6fa86d`: `follow_links`,
  `format_mode()`, `get_link_target()`, `-D_NETBSD_SOURCE`), tải về bằng `ftp`:

| Lệnh | Kết quả |
|---|---|
| `make clean && make EXTRA_CFLAGS=-Werror` | Đạt, không cảnh báo |
| `./fileinfo Makefile` | `fileinfo: Makefile: Function not implemented`, `exit=1` (đúng với stub) |
| `./fileinfo` | `usage: fileinfo path`, `exit=2` (đúng) |
| `grep -i birth /usr/include/sys/stat.h` | Có `struct timespec st_birthtim` (kèm `st_birthtime`, `st_birthtimensec`) |
| `make check` | Chưa chạy |

Từ kết quả này: dùng `st_birthtim.tv_sec` và `st_birthtim.tv_nsec` cho dòng `Birth`
trên NetBSD 10.1. Máy khác phiên bản cần xác nhận lại.

Sau mỗi commit đổi header hoặc Makefile, người đổi chạy lại ba lệnh đầu rồi ghi kết
quả (tên người chạy, phiên bản NetBSD) vào đây:

```sh
make clean && make EXTRA_CFLAGS=-Werror
./fileinfo Makefile; echo "exit=$?"
./fileinfo;          echo "exit=$?"
```

## Chạy tự động

```sh
make check
```

`tests/run_tests.sh` tự tạo dữ liệu thử trong `/tmp`, chạy `fileinfo`, so từng
trường với `stat -f` và in PASS/FAIL. Thư mục tạm tự xóa khi script kết thúc.

### Đối chiếu trường với `stat -f` của NetBSD

| Dòng output | Trường | Định dạng `stat -f` |
|---|---|---|
| `Type:` | loại | `%HT` |
| `Mode:` chuỗi | quyền ký tự | `%Sp` |
| `Mode:` bát phân | quyền + bit đặc biệt | `%Mp%Lp` |
| `Size:` | kích thước | `%z` |
| `Blocks:` / `IO Block:` | | `%b` / `%k` |
| `Device:` | major,minor của `st_dev` | `%Hd,%Ld` |
| `Rdev:` | major,minor của `st_rdev` | `%Hr,%Lr` |
| `Inode:` / `Links:` | | `%i` / `%l` |
| `Owner:` | tên (UID) | `%Su (%u)` |
| `Group:` | tên (GID) | `%Sg (%g)` |
| `Access/Modify/Change/Birth:` (đến giây) | | `stat -t '%Y-%m-%d %H:%M:%S %z' -f '%Sa'` (`%Sm`, `%Sc`, `%SB`) |
| Đích symlink | | `%Y` |

Phần nano giây đối chiếu thủ công bằng `stat -x`. Thành viên 3 chạy thử từng định
dạng trên máy ảo trước khi dùng trong script (xem `man 1 stat`); sửa bảng này nếu
khác.

## Ca nghiệm thu

Cột "Đối chiếu": **S** = script tự so; **T** = kiểm tra thủ công.

| # | Ca kiểm thử | Cách tạo / lệnh | Kết quả mong đợi | Đối chiếu | Kết quả thực tế |
|---|---|---|---|---|---|
| 1 | Không có đối số | `./fileinfo` | usage ra stderr, mã 2 | S | Chưa kiểm thử |
| 2 | Tùy chọn lạ | `./fileinfo -x f` | usage, mã 2 | S | Chưa kiểm thử |
| 3 | `-h` / `--help` | | hướng dẫn ra stdout, mã 0 | S | Chưa kiểm thử |
| 4 | File thường | `echo hi > f` | đủ các dòng theo mẫu, khớp `stat -f` | S | Chưa kiểm thử |
| 5 | File rỗng | `: > empty` | `Size: 0 bytes` | S | Chưa kiểm thử |
| 6 | Thư mục | `mkdir d` | `Directory` + ghi chú size | S | Chưa kiểm thử |
| 7 | Tên có khoảng trắng / tiếng Việt | `: > "tệp thử"` | nhận đủ đường dẫn (chạy qua SSH) | T | Chưa kiểm thử |
| 8 | Đường dẫn tương đối, tuyệt đối, `.` | | lấy được thuộc tính | S | Chưa kiểm thử |
| 9 | File ẩn | `: > .hidden` | lấy được thuộc tính | S | Chưa kiểm thử |
| 10 | Đường dẫn bắt đầu bằng `-` | `./fileinfo -- -f` | xử lý như đường dẫn | S | Chưa kiểm thử |
| 11 | Không tồn tại | `./fileinfo missing` | `fileinfo: missing: No such file or directory`, mã 1 | S | Chưa kiểm thử |
| 12 | Thư mục cha không có quyền `x` | `chmod 600 p` rồi `p/f` | `Permission denied`, mã 1 | S | Chưa kiểm thử |
| 13 | File không có quyền đọc | `chmod 000 f` | vẫn lấy được metadata | S | Chưa kiểm thử |
| 14 | Symlink đến file / thư mục | `ln -s` | `Symbolic Link`, `-> đích`, thuộc tính của link | S | Chưa kiểm thử |
| 15 | Symlink gãy | `ln -s khong-co broken` | vẫn in metadata của link | S | Chưa kiểm thử |
| 16 | `-L` với symlink | `./fileinfo -L link` | thuộc tính của đích | S | Chưa kiểm thử |
| 17 | `-L` với link gãy | `./fileinfo -L broken` | `No such file or directory`, mã 1 | S | Chưa kiểm thử |
| 18 | Hard link | `ln f h` | cùng inode/device, `Links: 2` | S | Chưa kiểm thử |
| 19 | Bit đặc biệt | `chmod 4755`, `2755`, `1777`, `4644`, `1666` | `s`, `s`, `t`, `S`, `T` đúng chỗ | S | Chưa kiểm thử |
| 20 | FIFO | `mkfifo p` | `Fifo File` | S | Chưa kiểm thử |
| 21 | Socket | `/var/run/log` | `Socket` | S | Chưa kiểm thử |
| 22 | Character device | `/dev/null` | `Character Device` + dòng `Rdev:` | S | Chưa kiểm thử |
| 23 | Block device | tìm bằng `ls -l /dev \| grep '^b'` | `Block Device` + dòng `Rdev:` | S | Chưa kiểm thử |
| 24 | File lớn (> 4 GiB, file thưa) | `dd if=/dev/zero of=big bs=1 count=1 seek=5368709120` | size đúng, không tràn số | S | Chưa kiểm thử |
| 25 | Nhiều đường dẫn, có một cái lỗi | `./fileinfo f missing d` | in f và d, báo lỗi missing, mã 1 | S | Chưa kiểm thử |
| 26 | UID không có tên | file của UID không tồn tại (cần root tạo `chown 4242`) | `(unknown) (4242)` | T | Chưa kiểm thử |
| 27 | Thời gian có nano giây | so với `stat -x` | khớp đến nano giây, có múi giờ | T | Chưa kiểm thử |

Chỉ tạo và đổi quyền trên dữ liệu thử trong thư mục tạm; không đụng file quan trọng.

## Lỗi phát hiện

| Ngày | Ca | Mô tả | Người sửa | Trạng thái |
|---|---|---|---|---|
| | | | | |
