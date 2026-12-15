# Kế hoạch và kết quả kiểm thử

Thành viên 3 phụ trách file này. Kết quả tích hợp bên dưới được chạy trên **máy
demo** bằng tài khoản thường. Ca 26 cần root chuẩn bị dữ liệu trước khi kiểm thử.

## Môi trường

Máy demo là VM `hoang` của Hoàng. Thông tin máy cá nhân còn thiếu được ghi là
**Chưa xác nhận**.

| Mục | TV1 | TV2 | TV3 |
|---|---|---|---|
| Tên | Hậu | Yên | Hoàng |
| `uname -sr` | NetBSD 10.1 | Chưa xác nhận | NetBSD 10.1 |
| `uname -m` | amd64 | Chưa xác nhận | amd64 |
| `cc --version` (dòng đầu) | cc (nb3 20231008) 10.5.0 | Chưa xác nhận | cc (nb3 20231008) 10.5.0 |
| Tên trường Birth trong `struct stat` | Chưa xác nhận | Chưa xác nhận | `st_birthtim` (struct timespec) |
| Là máy demo? (x) | | | x |

Ngày kiểm thử bản tích hợp trên máy demo: **2026-12-15**, commit `086ce0b`.

## Kết quả bản tích hợp

| Kiểm tra | Kết quả thực tế |
|---|---|
| `make clean && make EXTRA_CFLAGS=-Werror` | Đạt, không cảnh báo |
| `make check` (UID 1000) | **48 đạt, 0 lỗi, 1 bỏ qua** trong lần chạy tự động. Ca 26 được chạy thủ công và đạt. Socket `/var/run/log` và block device `/dev/altmem0` đều đạt. |
| [Kịch bản demo](../docs/DEMO.md) | Các lệnh chạy được. Hard link trùng thiết bị và inode, symlink và `-L` đúng, thư mục `1777` và `Rdev` của `/dev/null` đúng, mã thoát cho link gãy theo `-L`, nhiều đường dẫn và tùy chọn sai lần lượt là `1`, `1`, `2`. |
| Hồi quy định dạng | Đạt với kích thước 123456789012 byte và inode 123456789012345. Các nhãn `Blocks`, `Inode` và `Links` vẫn có khoảng trắng đứng trước. |
| Đích symlink và biên bộ đệm | CLI in đủ đích dài 900 byte. `get_link_target()` thành công khi bộ đệm vừa đủ. Bộ đệm ngắn hơn hoặc có kích thước 0 trả `ENAMETOOLONG`. |
| Chủ sở hữu không có tên (ca 26) | **Đạt thủ công** trên NetBSD 10.1 amd64, ngày 2026-12-15, commit `84b4cda`. Root gán UID 4242 cho file thử. `stat` xác nhận UID 4242 và `getent passwd 4242` không tìm thấy tên. `fileinfo` chạy bằng UID 1000, trả `0` và in `Owner:   (unknown) (4242)`. |

## Bản sửa tích hợp chạy trên máy Hậu

Run ID `20261215-142125-10181`, tài khoản thường `PhanThiHau`, NetBSD 10.1 amd64.
Đây là lần kiểm thử riêng trên máy Hậu; máy demo chính thức của nhóm là VM `hoang` của Hoàng như ghi ở trên.

| Hạng mục | Kết quả thực tế |
|---|---|
| `make clean && make EXTRA_CFLAGS=-Werror` | Đạt |
| `make check` | 48 passed, 0 failed, 1 skipped |
| Kiểm tra display bổ sung | 7 passed, 0 failed |
| Kiểm tra trực tiếp API người 1 | 16/16 passed |
| Symlink có đích dài 518 byte | PASS, nội dung không bị thay đổi/cắt cụt |

Trong lần chạy riêng trên máy Hậu, ca real-file owner không có tên SKIP do cần root tạo dữ liệu; kiểm tra owner/group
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

Kết quả dưới đây là của bản tích hợp `086ce0b` trên máy demo. Các ca đối chiếu tự
động dùng `stat` làm tham chiếu.

| # | Ca kiểm thử | Cách tạo / lệnh | Kết quả mong đợi | Đối chiếu | Kết quả thực tế |
|---|---|---|---|---|---|
| 1 | Không có đối số | `./fileinfo` | usage ra stderr, mã 2 | S | Đạt |
| 2 | Tùy chọn lạ / chỉ có `-L` | `./fileinfo -x f`, `./fileinfo -L` | usage, mã 2 | S | Đạt |
| 3 | `-h` / `--help` | | hướng dẫn ra stdout, mã 0 | S | Đạt |
| 4 | File thường | `echo hello > plain` | đủ các dòng theo mẫu, khớp `stat` | S | Đạt |
| 5 | File rỗng | `: > empty` | `Size: 0 bytes` | S | Đạt |
| 6 | Thư mục | `mkdir dir` | `Directory` + dòng `Note:` | S | Đạt |
| 7 | Tên có khoảng trắng / tiếng Việt | `: > "has space"`, `: > "tệp thử"` | nhận đủ đường dẫn (chạy qua SSH) | S | Đạt |
| 8 | Đường dẫn tương đối, tuyệt đối, `.` | | lấy được thuộc tính | S | Đạt |
| 9 | File ẩn | `: > .hidden` | lấy được thuộc tính | S | Đạt |
| 10 | Đường dẫn bắt đầu bằng `-` | `./fileinfo -- ./-dash` | xử lý như đường dẫn | S | Đạt |
| 11 | Không tồn tại | `./fileinfo missing` | `fileinfo: missing: No such file or directory`, mã 1 | S | Đạt |
| 12 | Thư mục cha không có quyền `x` | `chmod 600 noperm` rồi `noperm/inside` | `Permission denied`, mã 1 (bỏ qua nếu chạy bằng root) | S | Đạt |
| 13 | File không có quyền đọc | `chmod 000 noread` | vẫn lấy được metadata | S | Đạt |
| 14 | Symlink đến file / thư mục | `ln -s` | `Symbolic Link`, `-> đích`, thuộc tính của link | S | Đạt |
| 15 | Symlink gãy | `ln -s no-such-target broken` | vẫn in metadata của link | S | Đạt |
| 16 | `-L` với symlink | `./fileinfo -L link` | thuộc tính của đích | S | Đạt |
| 17 | `-L` với link gãy | `./fileinfo -L broken` | `No such file or directory`, mã 1 | S | Đạt |
| 18 | Hard link | `ln plain hard` | cùng inode/device, `Links: 2` | S | Đạt |
| 19 | Bit đặc biệt | file `4755`, `2755`, `4644`, `2644`; thư mục `1777`, `1666` | `-rwsr-xr-x`, `-rwxr-sr-x`, `-rwSr--r--`, `-rw-r-Sr--`, `drwxrwxrwt`, `drw-rw-rwT` | S | Đạt |
| 20 | FIFO | `mkfifo fifo` | `Fifo File` | S | Đạt |
| 21 | Socket | `/var/run/log` | `Socket` (bỏ qua nếu không có) | S | Đạt |
| 22 | Character device | `/dev/null` | `Character Device` + dòng `Rdev: 2,2` | S | Đạt |
| 23 | Block device | tự tìm trong `/dev` | `Block Device` + dòng `Rdev:` | S | Đạt |
| 24 | File lớn (> 4 GiB, file thưa) | `dd if=/dev/zero of=big bs=1 count=1 seek=5368709120` (trong `$HOME`) | `Size: 5368709121`, không tràn số | S | Đạt |
| 25 | Nhiều đường dẫn | `./fileinfo plain missing dir`; `./fileinfo plain dir` | in plain và dir, báo lỗi missing, mã 1; không lỗi thì mã 0 | S | Đạt |
| 26 | UID không có tên | root: `chown 4242 f` trên file thử, sau đó chạy `fileinfo f` bằng user thường | `Owner: (unknown) (4242)` | T | Đạt trên file thật, mã thoát `0` |
| 27 | Thời gian đến nano giây | `touch -t 202001020304.05 old` | cả 4 mốc khớp `stat -x` đến nano giây, có múi giờ | S | Đạt |

Chỉ tạo và đổi quyền trên dữ liệu thử trong thư mục tạm; không đụng file quan trọng.

## Lỗi phát hiện

| Ngày | Ca | Mô tả | Người sửa | Trạng thái |
|---|---|---|---|---|
| 2026-12-15 | Dữ liệu rộng | `Blocks`, `Inode`, `Links` dính vào giá trị trước đó khi hết phần đệm | [PR #2](https://github.com/hoanhoanbl/unix/pull/2) | Đã sửa và kiểm tra hồi quy |
