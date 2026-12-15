# Kịch bản demo `fileinfo`

Thời lượng khoảng 7–9 phút. Thực hiện trên NetBSD 10.1 amd64 bằng tài khoản thường từ thư mục gốc của repo. Dùng [slide PowerPoint](FILEINFO.pptx) và mở terminal song song.

## Chuẩn bị trước khi trình bày

```sh
uname -sr
uname -m
cc --version | head -n 1
make clean && make EXTRA_CFLAGS=-Werror
make check

BIN="$PWD/fileinfo"
D=$(mktemp -d /tmp/fileinfo-demo.XXXXXX)
cd "$D"
printf 'NetBSD demo\n' > plain
mkdir dir shared
chmod 1777 shared
ln plain hard
ln -s plain link
ln -s missing broken
```

## 1. Hậu — Đọc metadata và phân biệt link (2 phút)

```sh
"$BIN" plain hard
stat -f 'device=%d inode=%i links=%l' plain hard
"$BIN" link
"$BIN" -L link
```

Chỉ ra `Device` và `Inode` giống nhau ở hai hard link, cùng `Links: 2`. So sánh `Type: Symbolic Link` và `File: link -> plain` với `Type: Regular File` khi thêm `-L`. Giải thích `lstat()`, `stat()` và thời điểm đọc đích bằng `readlink()`.

## 2. Yên — Đọc kết quả trên terminal (2 phút)

```sh
"$BIN" dir shared /dev/null
stat -x shared
```

Chỉ dòng `Note` sau `Size` của thư mục, quyền `drwxrwxrwt (1777)` của `shared` và `Rdev` của `/dev/null`. Giải thích tên cùng UID/GID và phân biệt `Access`, `Modify`, `Change`, `Birth`.

## 3. Hoàng — CLI, lỗi và kiểm thử (2–3 phút)

```sh
"$BIN" --help
"$BIN" broken
"$BIN" -L broken; printf 'exit=%s\n' "$?"
"$BIN" plain missing dir; printf 'exit=%s\n' "$?"
"$BIN" -x; printf 'exit=%s\n' "$?"
```

Link gãy vẫn hiển thị ở chế độ mặc định. Với `-L`, đích không tồn tại nên mã thoát là `1`. Lệnh nhiều đường dẫn vẫn in `plain` và `dir`, báo lỗi cho `missing` và trả `1`. Tùy chọn lạ trả `2`. Mở [bảng kết quả](../tests/README.md) và giải thích ca cần file mang UID không có tên.

## Kết thúc

```sh
cd -
rm -f "$D/plain" "$D/hard" "$D/link" "$D/broken"
rmdir "$D/dir" "$D/shared" "$D"
```

Để tập trả lời, mỗi người mô tả được phần mình phụ trách và luồng chung từ đối số dòng lệnh đến `struct stat` và kết quả in ra.
