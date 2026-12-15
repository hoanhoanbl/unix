# Kế hoạch và kết quả kiểm thử

Thành viên 3 phụ trách file này. Kết quả kiểm thử chính thức phải chạy **trên máy
demo** (NetBSD), bằng tài khoản thường (không dùng root). Mỗi người tự kiểm tra
phần mình trên máy ảo của mình.

## Môi trường

Mỗi người điền một cột ở Mốc 0, rồi nhóm chốt máy demo (ghi cả trong `TASKS.md`,
mục "Môi trường làm việc"):

| Mục | TV1 | TV2 | TV3 |
|---|---|---|---|
| Tên | Hậu | Yên | Hoàng |
| `uname -sr` | NetBSD 10.1 | ........ | NetBSD 10.1 |
| `uname -m` | amd64 | ........ | amd64 |
| `cc --version` (dòng đầu) | cc (nb3 20231008) 10.5.0 | ........ | cc (nb3 20231008) 10.5.0 |
| Tên trường Birth trong `struct stat` | ........ | ........ | `st_birthtim` (struct timespec) |
| Là máy demo? (x) | | | |

Ngày kiểm thử cuối trên máy demo: ................

## Bản sửa tích hợp chạy trên máy Hậu

Run ID `20261215-142125-10181`, tài khoản thường `PhanThiHau`, NetBSD 10.1 amd64.
Đây là kết quả phát triển trên máy Hậu; nhóm chưa xác nhận đây là máy demo chính thức.

| Hạng mục | Kết quả thực tế |
|---|---|
| `make clean && make EXTRA_CFLAGS=-Werror` | Đạt |
| `make check` | 48 passed, 0 failed, 1 skipped |
| Kiểm tra display bổ sung | 7 passed, 0 failed |
| Kiểm tra trực tiếp API người 1 | 16/16 passed |
| Symlink có đích dài 518 byte | PASS, nội dung không bị thay đổi/cắt cụt |

Ca real-file owner không có tên vẫn SKIP do cần root tạo dữ liệu; kiểm tra owner/group
giả lập của formatter đã PASS. Nguồn C tải về từ lần chạy đã được đối chiếu SHA256
với bản sửa cục bộ. Log và hình trích xuất output được lưu trong bộ minh chứng của báo cáo.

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
| `make check` | Chạy được, thoát mã 1 vì bản khung chưa có `get_attributes()` |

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
make check            # build rồi chạy: sh tests/run_tests.sh ./fileinfo
sh tests/run_tests.sh ./fileinfo
```

`tests/run_tests.sh` tự tạo dữ liệu thử trong `/tmp`, chạy `fileinfo` và so từng
trường với `stat(1)` của NetBSD, in `PASS`/`FAIL`/`SKIP` cho từng ca kèm giá trị
mong đợi và giá trị nhận được khi sai. Thư mục tạm tự xóa khi script kết thúc.
Thoát `0` khi mọi ca đạt (ca `SKIP` không tính là lỗi), `1` khi có ca lỗi, `2` khi
chưa build hoặc không tạo được thư mục tạm.

Ghi chú về môi trường (đã gặp trên NetBSD 10.1):

- `/tmp` là tmpfs 256 MB, không tạo được file thưa lớn, nên ca 24 đặt file trong
  thư mục home (`$HOME`) và xóa ngay sau khi chạy.
- Người dùng thường không đặt được sticky bit lên **file thường**
  (`chmod: Inappropriate file type or format`), nên ca 19 thử `1777` và `1666` trên
  **thư mục**.
- Đọc symlink (`readlink`, và cả `stat -f %Y`) làm đổi `atime` của chính link. Script
  lấy `stat -x` **trước** khi chạy `fileinfo`; `get_attributes()` phải gọi `lstat()`
  trước `get_link_target()` để dòng `Access:` khớp.

### Đối chiếu trường với `stat` của NetBSD

Các định dạng dưới đây đã chạy thử trên NetBSD 10.1 (xem `man 1 stat`).

| Dòng output | Trường | Lệnh đối chiếu |
|---|---|---|
| `File:` (symlink) | đích | `stat -f %Y` |
| `Type:` | loại | `stat -f %HT` (`Regular File`, `Directory`, `Symbolic Link`, `Fifo File`, `Socket`, `Character Device`, `Block Device`) |
| `Mode:` chuỗi | quyền ký tự | `stat -f %Sp` |
| `Mode:` bát phân | quyền + bit đặc biệt | 4 chữ số cuối của `stat -f %p` (`%Mp%Lp` bỏ số 0 đầu, sai với mode `000`) |
| `Size:` | kích thước | `stat -f %z` |
| `Blocks:` / `IO Block:` | | `stat -f %b` / `%k` |
| `Device:` | major,minor của `st_dev` | `stat -f '%Hd,%Ld'` |
| `Rdev:` | major,minor của `st_rdev` | `stat -f '%Hr,%Lr'` (chỉ với char/block device) |
| `Inode:` / `Links:` | | `stat -f %i` / `%l` |
| `Owner:` | tên (UID) | `stat -f '%Su (%u)'` |
| `Group:` | tên (GID) | `stat -f '%Sg (%g)'` |
| `Access/Modify/Change/Birth:` | đến nano giây, múi giờ | các dòng cùng tên của `stat -x` (cùng định dạng với `fileinfo`) |

Thêm `-L` vào lệnh `stat` khi đối chiếu với `fileinfo -L`. `stat -x` mặc định đọc
chính symlink, giống `lstat()`.

## Ca nghiệm thu

Cột "Đối chiếu": **S** = `run_tests.sh` tự so; **T** = kiểm tra thủ công. Số ca
trùng với số trong tên ca của `run_tests.sh`.

Trạng thái ngày 2026-12-15 (NetBSD 10.1 amd64): script đã được kiểm tra với một
bản `fileinfo` tham chiếu tạm viết riêng để thử (không nằm trong repo): 48 đạt,
0 lỗi, 1 bỏ qua (ca 26). Với bản khung hiện tại: ca 01-03 đạt, các ca còn lại lỗi
vì `get_attributes()` chưa được viết. Một bản tham chiếu cố tình sai (Links + 1,
thiếu `Rdev` cho block device) bị script bắt lỗi. Cột "Kết quả thực tế" chỉ ghi
**Đạt** cho ca đã chạy trên `fileinfo` thật của nhóm.

| # | Ca kiểm thử | Cách tạo / lệnh | Kết quả mong đợi | Đối chiếu | Kết quả thực tế |
|---|---|---|---|---|---|
| 1 | Không có đối số | `./fileinfo` | usage ra stderr, mã 2 | S | Đạt (2026-12-15, bản khung) |
| 2 | Tùy chọn lạ / chỉ có `-L` | `./fileinfo -x f`, `./fileinfo -L` | usage, mã 2 | S | Đạt (2026-12-15, bản khung) |
| 3 | `-h` / `--help` | | hướng dẫn ra stdout, mã 0 | S | Đạt (2026-12-15, bản khung) |
| 4 | File thường | `echo hello > plain` | đủ các dòng theo mẫu, khớp `stat` | S | Chưa kiểm thử |
| 5 | File rỗng | `: > empty` | `Size: 0 bytes` | S | Chưa kiểm thử |
| 6 | Thư mục | `mkdir dir` | `Directory` + dòng `Note:` | S | Chưa kiểm thử |
| 7 | Tên có khoảng trắng / tiếng Việt | `: > "has space"`, `: > "tệp thử"` | nhận đủ đường dẫn (chạy qua SSH) | S | Chưa kiểm thử |
| 8 | Đường dẫn tương đối, tuyệt đối, `.` | | lấy được thuộc tính | S | Chưa kiểm thử |
| 9 | File ẩn | `: > .hidden` | lấy được thuộc tính | S | Chưa kiểm thử |
| 10 | Đường dẫn bắt đầu bằng `-` | `./fileinfo -- ./-dash` | xử lý như đường dẫn | S | Chưa kiểm thử |
| 11 | Không tồn tại | `./fileinfo missing` | `fileinfo: missing: No such file or directory`, mã 1 | S | Chưa kiểm thử |
| 12 | Thư mục cha không có quyền `x` | `chmod 600 noperm` rồi `noperm/inside` | `Permission denied`, mã 1 (bỏ qua nếu chạy bằng root) | S | Chưa kiểm thử |
| 13 | File không có quyền đọc | `chmod 000 noread` | vẫn lấy được metadata | S | Chưa kiểm thử |
| 14 | Symlink đến file / thư mục | `ln -s` | `Symbolic Link`, `-> đích`, thuộc tính của link | S | Chưa kiểm thử |
| 15 | Symlink gãy | `ln -s no-such-target broken` | vẫn in metadata của link | S | Chưa kiểm thử |
| 16 | `-L` với symlink | `./fileinfo -L link` | thuộc tính của đích | S | Chưa kiểm thử |
| 17 | `-L` với link gãy | `./fileinfo -L broken` | `No such file or directory`, mã 1 | S | Chưa kiểm thử |
| 18 | Hard link | `ln plain hard` | cùng inode/device, `Links: 2` | S | Chưa kiểm thử |
| 19 | Bit đặc biệt | file `4755`, `2755`, `4644`, `2644`; thư mục `1777`, `1666` | `-rwsr-xr-x`, `-rwxr-sr-x`, `-rwSr--r--`, `-rw-r-Sr--`, `drwxrwxrwt`, `drw-rw-rwT` | S | Chưa kiểm thử |
| 20 | FIFO | `mkfifo fifo` | `Fifo File` | S | Chưa kiểm thử |
| 21 | Socket | `/var/run/log` | `Socket` (bỏ qua nếu không có) | S | Chưa kiểm thử |
| 22 | Character device | `/dev/null` | `Character Device` + dòng `Rdev: 2,2` | S | Chưa kiểm thử |
| 23 | Block device | tự tìm trong `/dev` | `Block Device` + dòng `Rdev:` | S | Chưa kiểm thử |
| 24 | File lớn (> 4 GiB, file thưa) | `dd if=/dev/zero of=big bs=1 count=1 seek=5368709120` (trong `$HOME`) | `Size: 5368709121`, không tràn số | S | Chưa kiểm thử |
| 25 | Nhiều đường dẫn | `./fileinfo plain missing dir`; `./fileinfo plain dir` | in plain và dir, báo lỗi missing, mã 1; không lỗi thì mã 0 | S | Chưa kiểm thử |
| 26 | UID không có tên | root: `chown 4242 f` | `Owner: (unknown) (4242)` | T | Chưa kiểm thử |
| 27 | Thời gian đến nano giây | `touch -t 202001020304.05 old` | cả 4 mốc khớp `stat -x` đến nano giây, có múi giờ | S | Chưa kiểm thử |

Chỉ tạo và đổi quyền trên dữ liệu thử trong thư mục tạm; không đụng file quan trọng.

## Lỗi phát hiện

| Ngày | Ca | Mô tả | Người sửa | Trạng thái |
|---|---|---|---|---|
| | | | | |
