# Phân công nhiệm vụ — nhóm 3 thành viên

Đề 7: *File and directory — Write a C program that gets file or folder attributes
and displays them on terminal.*

Điền tên thật thay cho Thành viên 1/2/3 khi nhóm chốt phân công. Các ô `[ ]` là
việc **chưa hoàn thành**, không phải chức năng đã có.

## Phạm vi chung

- Chương trình C chạy trên terminal NetBSD. Mỗi thành viên có máy ảo NetBSD riêng
  và tự build/kiểm tra phần mình trên đó; bản tích hợp được kiểm thử chính thức và
  demo trên **một máy demo** do nhóm chọn (xem "Môi trường làm việc").
- Chỉ dùng API POSIX/NetBSD có sẵn trong libc, không dùng thư viện ngoài.
- Nhận một hoặc nhiều đường dẫn file/thư mục qua đối số dòng lệnh.
- Mặc định hiển thị metadata của **chính** đối tượng (`lstat()`), nhận diện được
  symbolic link. Tùy chọn `-L` đi theo link (`stat()`).
- Không liệt kê nội dung thư mục, không duyệt đệ quy, không thay đổi file.
- Tự viết phần định dạng quyền; **không dùng `strmode()`** hay gọi lệnh `stat`/`ls`
  từ trong chương trình.

## Môi trường làm việc

Mỗi thành viên tự chuẩn bị máy ảo NetBSD của mình (cài `git` hoặc SSH nếu muốn,
xem `README.md`). Vì máy có thể khác phiên bản:

- Mỗi người ghi `uname -sr`, `uname -m`, `cc --version` của máy mình vào bảng
  "Môi trường" trong `tests/README.md` ở Mốc 0.
- Nhóm chọn **một máy demo** và ghi vào bảng đó. Chỉ kết quả chạy trên máy demo mới
  tính là kết quả kiểm thử chính thức và dùng cho demo.
- Trước khi tạo PR, mỗi người phải build sạch trên máy của mình. Phần không khớp
  giữa các bản NetBSD (tên trường, chữ của `stat`) báo cả nhóm, không tự sửa riêng.

**Máy demo:** thuộc về ................................ (NetBSD ........ / ........)

## Giao diện dùng chung — chốt ở Mốc 0, trước khi code

`include/fileinfo.h` là hợp đồng chung. Muốn sửa phải được **cả 3 người** đồng ý
trên PR.

```c
/* Thành viên 1 */
int  get_attributes(const char *path, struct stat *attributes, int follow_links);
const char *get_file_type(mode_t mode);
void format_mode(mode_t mode, char out[FILEINFO_MODE_STRLEN]);   /* 10 ký tự + '\0' */
int  get_link_target(const char *path, char *buf, size_t size);

/* Thành viên 2 */
void print_attributes(const char *path, const struct stat *attributes);
```

Quy ước:

- `get_attributes()`: `follow_links == 0` dùng `lstat()`, khác 0 dùng `stat()`.
  Trả `0` khi thành công, `-1` và giữ `errno` khi lỗi. Không in gì.
- `get_file_type()` trả chuỗi tĩnh, bên gọi không sửa/giải phóng. Tên loại dùng
  đúng chữ của `stat -f %HT` trên NetBSD để script kiểm thử so được:
  `Regular File`, `Directory`, `Symbolic Link`, `Fifo File`, `Socket`,
  `Character Device`, `Block Device`, dự phòng `Unknown`.
  (Đã xác nhận trên NetBSD 10.1 ngày 2026-12-15 cho cả 7 loại; `Block Device` đã thử
  với `/dev/altmem0`.)
- `format_mode()` luôn ghi đủ 10 ký tự + `'\0'`.
- `get_link_target()` trả độ dài đích khi thành công, `buf` luôn kết thúc bằng
  `'\0'`. Trả `-1` kèm `errno` khi lỗi; `ENAMETOOLONG` nếu `buf` không đủ chỗ.
- `print_attributes()` chỉ dùng dữ liệu đã có, không gọi lại `stat()`/`lstat()`.
  Được gọi `get_link_target()` khi đối tượng là symbolic link.
- `main()` chỉ gọi `print_attributes()` khi `get_attributes()` thành công.
- Hàm hỗ trợ nội bộ để `static` trong file của mình.

## Mẫu output đã chốt

Mọi chữ chương trình in ra dùng tiếng Anh, bố cục giống `stat -x` để dễ đối chiếu.
Thành viên 2 in theo mẫu này; Thành viên 3 viết script kiểm thử theo mẫu này.
**Không đổi mẫu sau Mốc 0** nếu chưa báo cả nhóm.

File thường:

```text
File:    ./README.md
Type:    Regular File
Size:    2843 bytes        Blocks: 8          IO Block: 4096
Device:  171,1             Inode:  823511     Links: 1
Mode:    -rw-r--r--  (0644)
Owner:   user (1000)
Group:   wheel (0)
Access:  2026-12-15 17:42:27.022218745 +0700
Modify:  2026-12-15 17:41:15.000000000 +0700
Change:  2026-12-15 17:42:26.989644773 +0700
Birth:   2026-12-15 17:41:15.000000000 +0700
```

Các trường hợp riêng (chỉ khác những dòng ghi dưới đây):

```text
File:    /tmp/demo/readme-link -> /home/user/unix/README.md     # symbolic link
File:    /tmp/demo/broken -> /tmp/demo/khong-ton-tai            # link gãy: vẫn in
File:    /tmp/demo/x -> (unreadable: Permission denied)         # readlink() lỗi
Note:    Size is the directory entry itself, not the total size of its contents
                                                                # thư mục: thêm dòng Note ngay sau dòng Size
Rdev:    2,2                                                    # char/block device: thêm dòng này ngay sau dòng Device
Owner:   (unknown) (1001)                                       # không tra được tên
Birth:   (not available)                                        # hệ thống file không lưu
```

Dòng `Size:` của thư mục vẫn giữ nguyên dạng `Size: N bytes  Blocks: N  IO Block: N`;
ghi chú nằm ở dòng `Note:` riêng (script kiểm thử tìm dòng bắt đầu bằng `Note:` và
có chữ `directory`).

- Thời gian: `strftime("%Y-%m-%d %H:%M:%S")` + `.%09ld` (nano giây) + ` %z`, giờ
  địa phương (`localtime_r`).
- `Change` là thời điểm **đổi trạng thái** (inode), không phải thời điểm tạo.
  Thời điểm tạo là `Birth`.
- `Device`/`Rdev` in dạng `major,minor`.
- Nhiều đường dẫn: in lần lượt, các khối cách nhau một dòng trống.
- Lỗi và usage in ra `stderr`:

```text
fileinfo: ./missing: No such file or directory
usage: fileinfo [-L] path ...
```

- Mã thoát: `0` tất cả thành công; `1` có ít nhất một đường dẫn lỗi; `2` sai cách
  dùng (thiếu đường dẫn, tùy chọn lạ).

## Thành viên 1 — Lấy dữ liệu từ hệ thống

**Tên:** ................................

**File phụ trách:** `src/attributes.c`

**PR#1 — làm trước, ghép vào `main` càng sớm càng tốt (cả nhóm đang chờ):**

- [ ] `get_attributes()`: `lstat()` hoặc `stat()` theo `follow_links`; đúng quy
      ước trả về/`errno`.
- [ ] `get_file_type()`: phân loại bằng `S_ISREG`, `S_ISDIR`, `S_ISLNK`,
      `S_ISFIFO`, `S_ISSOCK`, `S_ISCHR`, `S_ISBLK`; dự phòng `Unknown`.
- [ ] Tự kiểm tra bằng output `[stub]` của `display.c`: file, thư mục, symlink,
      link gãy, đường dẫn sai.

**PR#2:**

- [ ] `format_mode()`: ký tự loại + 9 ký tự quyền. Xử lý đủ 6 trường hợp
      `s/S` (setuid, setgid) và `t/T` (sticky) tùy có quyền `x` hay không.
- [ ] `get_link_target()`: dùng `readlink()` (hàm này **không** tự thêm `'\0'`);
      phát hiện bị cắt cụt khi kết quả `>= size`.
- [ ] Kiểm tra: file `chmod 4755`, `2755`, `4644`, `2644`; thư mục `chmod 1777`,
      `1666` (NetBSD không cho người dùng thường đặt sticky bit lên file thường); link dài.
- [ ] `get_attributes()` gọi `lstat()` trước; chỉ `get_link_target()` (readlink) mới
      được chạy sau đó, vì readlink làm đổi atime của link và dòng `Access:` phải
      là giá trị `lstat()` đã đọc.

**Ngoài code:** gộp báo cáo; viết phần lý thuyết `struct stat`, inode, khác nhau
giữa `stat()` và `lstat()`, các loại file trong Unix.

**Bàn giao:** 4 hàm đúng hợp đồng, không còn `ENOSYS`/`??????????`, build sạch cảnh
báo với `EXTRA_CFLAGS=-Werror`.

## Thành viên 2 — Hiển thị

**Tên:** ................................

**File phụ trách:** `src/display.c`

- [ ] Viết lại `print_attributes()` theo **Mẫu output đã chốt**; xóa hết dòng
      `[stub]`.
- [ ] Dùng `get_file_type()` và `format_mode()` của Thành viên 1. Trước khi PR#2 của
      Thành viên 1 vào, cột Mode hiện `??????????` — vẫn căn cột bình thường.
- [ ] Quyền bát phân 4 chữ số: `st_mode & 07777` với `%04o`.
- [ ] Size, Blocks, IO Block, Inode, Links: ép kiểu rõ ràng (`off_t`/`blkcnt_t`
      → `intmax_t` với `%jd`; `ino_t`, `nlink_t`, `blksize_t` → `uintmax_t` với
      `%ju`). Không giả định là `int`.
- [ ] `Device` từ `st_dev`, `Rdev` từ `st_rdev` (chỉ với char/block device) bằng
      `major()`/`minor()`.
- [ ] Owner/Group: `getpwuid()`/`getgrgid()`, luôn in kèm UID/GID; dự phòng
      `(unknown)`.
- [ ] 4 mốc thời gian `st_atim`, `st_mtim`, `st_ctim`, `st_birthtim` (tên trường
      Birth do Thành viên 3 xác nhận ở Mốc 0) với `localtime_r()` + `strftime()`.
- [ ] Symbolic link: dòng `File:` in thêm `-> đích` qua `get_link_target()`.
- [ ] Thư mục: thêm dòng `Note:` ngay sau dòng `Size:` (xem Mẫu output).
- [ ] Trong lúc chờ Thành viên 1: được viết file thử riêng (ví dụ `scratch.c` gọi
      thẳng `lstat()` rồi `print_attributes()`) để có dữ liệu thật. **Không** commit
      file thử này.

**Ngoài code:** làm slide; viết phần lý thuyết quyền truy cập và bit đặc biệt,
UID/GID và `/etc/passwd`/`/etc/group`, các mốc thời gian atime/mtime/ctime/birthtime.

**Bàn giao:** output khớp mẫu cho mọi loại đối tượng, build sạch cảnh báo.

## Thành viên 3 — CLI, môi trường, kiểm thử

**Tên:** Nhu Hoang

**File phụ trách:** `src/main.c`, `Makefile`, `README.md`, `tests/`

**Mốc 0 — làm ngay, cả nhóm cần:**

- [ ] Thu thập `uname -sr`, `uname -m`, `cc --version` của máy từng người vào bảng
      "Môi trường" trong `tests/README.md`; cùng nhóm chốt **máy demo** và điền vào
      mục "Môi trường làm việc" ở trên.
- [x] Xác nhận trên máy của mình (và đối chiếu với máy các bạn nếu bản NetBSD khác
      nhau): tên trường Birth (`grep birth /usr/include/sys/stat.h`), chữ của
      `stat -f %HT` cho từng loại file, các định dạng `stat -f` dùng để đối chiếu.
      Báo cả nhóm nếu khác với TASKS.md.

**CLI (`src/main.c`):**

- [x] `getopt()` với `-L` và `-h`; tự kiểm tra `--help` trước khi gọi `getopt()`;
      hỗ trợ `--` (đường dẫn bắt đầu bằng `-`).
- [x] `-h`/`--help`: in hướng dẫn ra `stdout`, mã `0`.
- [x] Nhiều đường dẫn: lỗi ở một đường dẫn vẫn chạy tiếp các đường dẫn còn lại.
- [x] Thông báo lỗi và mã thoát đúng mẫu ở trên.

**Kiểm thử (`tests/`):**

- [x] Viết `tests/run_tests.sh` (đã có khung): tự tạo dữ liệu thử trong thư mục
      tạm, chạy `fileinfo`, so từng trường với `stat -f`, in PASS/FAIL. Chạy bằng
      `make check`. Script viết theo mẫu output, nên viết xong trước được dù code
      của Thành viên 1/2 chưa xong.
- [ ] Ở Mốc 3: chạy `make check` và các ca thủ công trong `tests/README.md` trên
      **máy demo** (xem "Môi trường làm việc"), ghi kết quả thực tế, báo lỗi cho người phụ trách, kiểm tra lại sau
      khi sửa.
- [ ] Cập nhật `README.md` theo chương trình cuối cùng.

**Ngoài code:** kịch bản demo (lệnh nào, thứ tự nào, ai nói phần nào); viết phần lý
thuyết xử lý tham số dòng lệnh, `errno`/mã thoát, môi trường NetBSD.

**Bàn giao:** chương trình tích hợp chạy được trên NetBSD 10.1, `make check` đạt,
bảng kết quả kiểm thử thực tế.

## Phụ thuộc và cách làm song song

Mỗi người code trong file riêng theo header chung; bản khung luôn build được, nên
không ai phải chờ ai mới bắt đầu code. Chỗ phải chờ chỉ là **thấy kết quả thật**.

| Người | Cần gì của người khác | Nếu chưa có thì | Cách gỡ |
|---|---|---|---|
| TV1 | Không cần | Làm ngay | Output `[stub]` trong `display.c` đủ để tự kiểm tra |
| TV2 | 3 hàm của TV1 | Build được, dòng Type/Mode là chữ giữ chỗ | `format_mode()` stub trả đúng 10 ký tự; file thử riêng gọi `lstat()` |
| TV3 — CLI | Chỉ header | Làm ngay | — |
| TV3 — script | Mẫu output đã chốt | Script FAIL cho đến khi TV1+TV2 xong | Bình thường: test viết trước, PASS dần |
| TV3 — xác nhận chi tiết NetBSD | Không cần | Làm ngay | Làm ở Mốc 0 vì TV2 cần tên trường Birth và cả nhóm cần chữ của `%HT` |

Điểm đồng bộ bắt buộc:

1. Chốt header + mẫu output ở Mốc 0, trước khi ai code.
2. **PR#1 của Thành viên 1** (`get_attributes` + `get_file_type`) là việc duy nhất
   nằm trên đường găng — nhỏ, nên ghép vào `main` trong 1–2 ngày.
3. Ít xung đột Git: mỗi người một file; `Makefile` chỉ Thành viên 3 sửa; header bị khóa.

## Mốc thời gian

| Mốc | Việc | Hạn |
|---|---|---|
| 0 | Cả nhóm chốt header + mẫu output + máy demo; mỗi người ghi phiên bản NetBSD của mình. TV3 xác nhận các chi tiết NetBSD | ..../..../2026 |
| 1 | TV1 ghép PR#1. TV2 làm bố cục, owner/group, thời gian. TV3 làm CLI + script | ..../..../2026 |
| 2 | TV1 ghép PR#2. TV2 thay chữ giữ chỗ bằng hàm thật, ghép PR | ..../..../2026 |
| 3 | TV3 chạy `make check` + ca thủ công trên NetBSD; mỗi người sửa lỗi phần mình | ..../..../2026 |
| 4 | Gộp báo cáo (TV1), slide (TV2), tập demo theo kịch bản (TV3) | ..../..../2026 |

## Quy trình Git và duyệt PR

1. Nhánh riêng tạo từ `main` mới nhất: `feature/attributes` (TV1),
   `feature/display` (TV2), `feature/cli-tests` (TV3). Không push thẳng vào `main`.
2. Trước khi tạo PR: cập nhật từ `main`, chạy trên NetBSD
   `make clean && make EXTRA_CFLAGS=-Werror`, tự kiểm tra phần mình.
3. Duyệt PR theo vòng: **TV1 duyệt cho TV2, TV2 duyệt cho TV3, TV3 duyệt cho TV1**.
   Người duyệt build và chạy thử trên máy ảo của mình, không chỉ đọc code.
4. PR sửa `include/fileinfo.h` hoặc mẫu output cần cả 3 người đồng ý.

## Điều kiện hoàn thành sản phẩm

- [ ] Không còn `ENOSYS`, `not implemented`, `??????????` hay dòng `[stub]`.
- [ ] `make clean && make EXTRA_CFLAGS=-Werror` đạt trên NetBSD 10.1 (amd64).
- [ ] Output khớp mẫu cho file, thư mục, symlink, link gãy, device.
- [ ] Sai đường dẫn, thiếu tham số, tùy chọn lạ, thiếu quyền đều được xử lý đúng mã thoát.
- [ ] `make check` đạt và `tests/README.md` có kết quả thực tế.
- [ ] Báo cáo, slide, kịch bản demo xong; mỗi người giải thích được code của mình.

**Tùy chọn sau khi xong phần chính:** hiển thị file flags của NetBSD (`st_flags`,
ví dụ `uchg`, `nodump`), chế độ in gọn một dòng. Thống nhất người phụ trách trước
khi thêm.
