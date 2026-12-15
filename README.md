# File and Directory Attributes

Chương trình C lấy thuộc tính của file hoặc thư mục và hiển thị trên terminal
(Đề 7 — Lập trình hệ thống Unix). Mỗi thành viên làm trên máy ảo NetBSD của mình
(Oracle VirtualBox); bản tích hợp được kiểm thử chính thức và demo trên một máy
demo do nhóm chọn, xem mục "Môi trường làm việc" trong `TASKS.md`.

## Trạng thái hiện tại

Đây là **khung project cho nhóm 3 người**, chưa phải chương trình hoàn chỉnh. Các
file đã được nối với nhau để biên dịch được, nhưng các hàm vẫn là stub:
`get_attributes()` trả lỗi `ENOSYS`, nên chạy với đường dẫn bất kỳ sẽ báo
`Function not implemented`. Đây là hành vi có chủ đích.

Xem **[TASKS.md](TASKS.md)** để biết nhiệm vụ, mẫu output, phụ thuộc giữa các phần
và tiêu chí hoàn thành.

## Cấu trúc

```text
unix/
├── include/
│   └── fileinfo.h       # Hợp đồng chung giữa 3 thành viên
├── src/
│   ├── attributes.c     # Thành viên 1: lấy thuộc tính, loại file, chuỗi quyền, đích symlink
│   ├── display.c        # Thành viên 2: hiển thị theo mẫu output
│   └── main.c           # Thành viên 3: CLI, tích hợp
├── tests/
│   ├── README.md        # Ca kiểm thử và kết quả thực tế
│   └── run_tests.sh     # Kiểm thử tự động (make check)
├── Makefile
├── README.md
└── TASKS.md             # Phân công công việc
```

## Cách dùng (khi hoàn thiện)

```text
usage: fileinfo [-L] path ...
  -L          đi theo symbolic link (dùng stat() thay vì lstat())
  -h, --help  in hướng dẫn
```

- Mặc định hiển thị thuộc tính của **chính** đường dẫn, kể cả khi đó là symlink.
- Nhận nhiều đường dẫn; lỗi ở một đường dẫn không dừng các đường dẫn còn lại.
- Thông tin ra `stdout`, lỗi ra `stderr`. Mã thoát: `0` thành công, `1` có đường
  dẫn lỗi, `2` sai cách dùng.

## Biên dịch trên NetBSD

```sh
uname -sr
uname -m
command -v cc make
make                                  # build
make clean && make EXTRA_CFLAGS=-Werror   # kiểm tra trước khi tạo PR
make check                            # chạy kiểm thử tự động
make clean                            # xóa file đã build
```

Nếu thiếu trình biên dịch hoặc header C, kiểm tra bộ cài `comp` theo
[hướng dẫn cài đặt NetBSD 10.1 amd64](https://ftp.netbsd.org/pub/NetBSD/NetBSD-10.1/amd64/INSTALL.html).
Gọi `cc` trực tiếp cũng được:

```sh
cc -std=c11 -D_XOPEN_SOURCE=700 -D_NETBSD_SOURCE -Wall -Wextra -Wpedantic -Iinclude \
    src/main.c src/attributes.c src/display.c -o fileinfo
```

`-D_NETBSD_SOURCE` cần cho `st_birthtim`, `major()`/`minor()` trên NetBSD.
`Makefile` viết theo cú pháp chung, chạy được với `make` mặc định của NetBSD.

## Chuẩn bị máy ảo của bạn (tùy chọn): Git và SSH

Mỗi người tự làm một lần trên máy ảo của mình. Mục tiêu: `git clone`/`git pull`
trực tiếp trong máy ảo và gõ lệnh từ terminal của Windows, không phải dán code vào
máy ảo. Bước 3–5 (SSH) chỉ cần nếu bạn muốn dùng terminal Windows; chỉ cần git thì
làm bước 1–2 và 6.

1. **Mạng:** VirtualBox → Settings → Network → Adapter 1 = **NAT**. Kiểm tra
   trong máy ảo: `ping -c 3 cdn.netbsd.org`.
2. **Cài git** (chạy bằng root, `su -`):

   ```sh
   PKG_PATH="https://cdn.NetBSD.org/pub/pkgsrc/packages/NetBSD/$(uname -m)/$(uname -r | cut -d_ -f1)/All"
   export PKG_PATH
   pkg_add pkgin
   pkgin update
   pkgin install git
   ```

   Nếu đường dẫn gói báo 404, mở thư mục `.../packages/NetBSD/amd64/` trên trình
   duyệt để xem tên thư mục phiên bản đúng.
3. **Bật SSH** (root):

   ```sh
   echo 'sshd=YES' >> /etc/rc.conf
   /etc/rc.d/sshd start
   ```

4. **Port forwarding:** VirtualBox → Settings → Network → Adapter 1 → Advanced →
   Port Forwarding: thêm luật TCP, Host IP `127.0.0.1`, Host Port `2222`,
   Guest Port `22`.
5. **Kết nối từ Windows** bằng tài khoản thường của máy ảo (NetBSD mặc định chặn
   đăng nhập root qua SSH):

   ```powershell
   ssh -p 2222 <user>@127.0.0.1
   ```

6. **Lấy code trong máy ảo:**

   ```sh
   git clone https://github.com/hoanhoanbl/unix.git
   cd unix && make
   ```

Terminal SSH hiển thị tiếng Việt tốt hơn console của VirtualBox, nên chạy ca kiểm
thử tên file tiếng Việt qua SSH.

## Demo trên máy demo

Khi các phần đã được tích hợp, chạy trong thư mục repo trên máy demo của nhóm:

```sh
make clean && make
demo_dir=$(mktemp -d) || exit 1
ln -s "$PWD/README.md" "$demo_dir/readme-link"
./fileinfo ./README.md ./src "$demo_dir/readme-link"
./fileinfo -L "$demo_dir/readme-link"
./fileinfo "$demo_dir/missing"; echo "exit=$?"
stat -x ./README.md ./src "$demo_dir/readme-link"
ls -ld ./README.md ./src "$demo_dir/readme-link"
rm "$demo_dir/readme-link"
rmdir "$demo_dir"
```

Đối chiếu từng giá trị với `stat -x`. Giống chương trình, `stat -x` mặc định đọc
thuộc tính của chính symlink (như `lstat()`). Xem
[stat(1) trên NetBSD 10.1](https://man.netbsd.org/NetBSD-10.1/stat.1).

## Làm việc nhóm

1. Clone repo, đọc `TASKS.md`.
2. Tạo nhánh từ `main` mới nhất: `feature/attributes`, `feature/display` hoặc
   `feature/cli-tests`.
3. Chỉ sửa file được phân công. Muốn đổi `include/fileinfo.h` hoặc mẫu output thì
   cả nhóm phải đồng ý trên PR.
4. Trước khi tạo PR: `make clean && make EXTRA_CFLAGS=-Werror` trên NetBSD và tự
   kiểm tra phần mình.
5. Duyệt PR theo vòng: TV1 → TV2 → TV3 → TV1 (người duyệt build và chạy thử).
