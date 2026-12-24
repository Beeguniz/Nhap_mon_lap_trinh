# Đề 3: Chương Trình Quản Lý Thông Tin Phòng Khách Sạn (C++)

## 1. Hướng dẫn biên dịch và chạy
Mở terminal tại thư mục dự án và chạy lệnh:
```powershell
g++ -std=c++20 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

---

## 2. Giải thích chi tiết từng phần code (`main.cpp`)

### 2.1. Khai báo thư viện (Dòng 1 - 7)
- `#include <iostream>`: Dùng cho nhập/xuất dữ liệu (`cin`, `cout`).
- `#include <vector>`: Dùng mảng động `vector<Phong>` để lưu danh sách phòng linh hoạt, không giới hạn số lượng cố định.
- `#include <string>`: Dùng kiểu chuỗi `string` cho mã phòng, loại phòng.
- `#include <iomanip>`: Dùng `setw`, `left`, `fixed`, `setprecision` để căn lề bảng hiển thị đẹp mắt.
- `#include <limits>`: Dùng `numeric_limits<streamsize>::max()` để xóa sạch bộ nhớ đệm bàn phím khi nhập sai.

### 2.2. Cấu trúc dữ liệu `struct Phong` (Dòng 10 - 15)
- `maPhong` (`string`): Mã định danh duy nhất của phòng (ví dụ: `P101`).
- `loaiPhong` (`string`): Loại phòng (`Don`, `Doi`, `VIP`...).
- `giaThue` (`double`): Giá thuê mỗi đêm (VND).
- `dangDuocThue` (`bool`): Tình trạng phòng (`true` = Đang được thuê, `false` = Đang trống).

### 2.3. Các hàm hỗ trợ (Dòng 18 - 50)
- `xoaBoNhoDem()`: Đặt lại trạng thái lỗi của `cin` (`cin.clear()`) và bỏ qua các ký tự thừa còn sót lại trên dòng nhập (`cin.ignore(...)`), giúp tránh trôi lệnh `getline` hoặc lặp vô hạn khi nhập sai kiểu dữ liệu.
- `tonTaiMaPhong(ds, ma)`: Duyệt danh sách `ds` để kiểm tra `ma` đã có chưa, trả về `true` nếu trùng.
- `inTieuDeBang()` & `inMotPhong(p)`: Dùng `setw` căn cột cố định để in danh sách phòng thẳng hàng, dễ đọc.

### 2.4. Các chức năng chính
1. `themPhong(ds)` (Dòng 53 - 103):
   - Nhập mã phòng (kiểm tra không rỗng và không trùng).
   - Nhập loại phòng (kiểm tra không rỗng).
   - Nhập giá thuê (kiểm tra là số và `> 0`).
   - Nhập tình trạng (`0` hoặc `1`).
   - Thêm vào `ds` bằng `ds.push_back(p)`.
2. `hienThiTatCa(ds)` (Dòng 106 - 116):
   - Nếu `ds.empty()` thì thông báo trống; ngược lại in tiêu đề và toàn bộ danh sách.
3. `timKiemTheoMa(ds)` (Dòng 119 - 138):
   - Nhập mã cần tìm, duyệt `ds` để so sánh `p.maPhong == ma`. Nếu thấy thì in thông tin phòng đó, không thấy thì báo không tìm thấy.
4. `hienThiGiaCaoNhat(ds)` (Dòng 141 - 161):
   - Tìm `maxGia` trong danh sách, sau đó in tất cả các phòng có `giaThue == maxGia` (xử lý được trường hợp nhiều phòng cùng có giá cao nhất).
5. `hienThiGiaThapNhat(ds)` (Dòng 164 - 184):
   - Tìm `minGia` trong danh sách, sau đó in tất cả các phòng có `giaThue == minGia`.

### 2.5. Hàm `main()` (Dòng 186 - 228)
- Khởi tạo `vector<Phong> danhSachPhong`.
- Dùng vòng lặp `do ... while (luaChon != 0)` để hiển thị menu liên tục cho đến khi người dùng chọn `0` để thoát.
- Kiểm tra nhập `luaChon` hợp lệ bằng `if (!(cin >> luaChon))` và điều hướng bằng `switch (luaChon)`.

---

## 3. Đánh giá, Kiểm thử & Đề xuất cải tiến

### 3.1. Đánh giá chung
- **Code**: Cấu trúc rõ ràng, tách biệt từng chức năng thành hàm riêng, dễ đọc, dễ bảo trì, không dùng biến toàn cục.
- **Giao diện**: Menu trực quan, danh sách in dạng bảng căn cột gọn gàng.
- **Validation**: Đã kiểm tra rỗng, kiểm tra trùng mã phòng, kiểm tra giá thuê `> 0`, kiểm tra tình trạng chỉ nhận `0`/`1`, và chống lỗi nhập chữ thay vì số ở menu.

### 3.2. Bảng Test Case
| STT | Chức năng | Dữ liệu đầu vào (Input) | Kết quả mong đợi (Expected) | Trạng thái |
|---|---|---|---|---|
| 1 | Thêm phòng hợp lệ | Mã: `P101`, Loại: `Don`, Giá: `500000`, TT: `0` | Thêm thành công vào danh sách | Pass |
| 2 | Thêm phòng trùng mã | Mã: `P101` (đã tồn tại) | Báo lỗi trùng mã, yêu cầu nhập lại | Pass |
| 3 | Nhập giá thuê âm/chữ | Giá: `-100` hoặc `abc` | Báo lỗi giá phải là số dương, yêu cầu nhập lại | Pass |
| 4 | Hiển thị tất cả | Danh sách có 2 phòng | In bảng đầy đủ 2 phòng thẳng hàng | Pass |
| 5 | Tìm kiếm theo mã | Nhập `P101` / `P999` | Hiện phòng `P101` / Báo không tìm thấy `P999` | Pass |
| 6 | Giá cao nhất / thấp nhất | Nhiều phòng có giá khác nhau | In đúng phòng có giá cao nhất / thấp nhất | Pass |

### 3.3. Đề xuất cải tiến
- Lưu và đọc dữ liệu từ file (`rooms.txt` hoặc `.csv`) để không bị mất dữ liệu khi tắt chương trình.
- Bổ sung chức năng **cập nhật tình trạng phòng** (đặt phòng / trả phòng) và **xóa phòng**.
- Sắp xếp danh sách phòng theo giá thuê tăng/giảm dần.

---

## 4. Ảnh chụp màn hình các chức năng
*(Chụp màn hình khi chạy `main.exe` và chèn ảnh vào các mục bên dưới)*
- **Menu chính & Thêm phòng mới**: `![Them phong](images/them_phong.png)`
- **Hiển thị danh sách phòng**: `![Hien thi](images/hien_thi.png)`
- **Tìm kiếm theo mã phòng**: `![Tim kiem](images/tim_kiem.png)`
- **Phòng giá cao nhất / thấp nhất**: `![Gia min max](images/gia_min_max.png)`

---

## 5. Bảng % đóng góp của từng thành viên
| STT | Họ và tên | MSSV | Nhiệm vụ | Đóng góp (%) |
|---|---|---|---|---|
| 1 | Thành viên 1 | ... | Thiết kế `struct`, hàm nhập liệu & validation | ...% |
| 2 | Thành viên 2 | ... | Chức năng hiển thị, tìm kiếm, min/max | ...% |
| 3 | Thành viên 3 | ... | Kiểm thử (Test case), viết báo cáo `README.md` | ...% |
| **Tổng** | | | | **100%** |
