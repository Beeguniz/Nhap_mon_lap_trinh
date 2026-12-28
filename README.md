# Đề 3: Chương Trình Quản Lý Thông Tin Phòng Khách Sạn (C++)

## 1. Hướng dẫn biên dịch và chạy
Mở terminal tại thư mục dự án và chạy lệnh:
```powershell
g++ -std=c++20 -Wall -Wextra main.cpp -o main.exe
.\main.exe
```

---

## 2. Giải thích chi tiết từng dòng code (`main.cpp`)

### 2.1. Khai báo thư viện & hằng số
```cpp
#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const int MAX_PHONG = 100;
```
- `#include <iostream>`: Nạp thư viện nhập/xuất chuẩn để dùng `cin` (nhập từ bàn phím) và `cout` (in ra màn hình).
- `#include <string>`: Nạp thư viện chuỗi để dùng kiểu dữ liệu `string` (lưu chữ như `"P101"`, `"VIP"`).
- `#include <iomanip>`: Nạp thư viện định dạng xuất để dùng `setw`, `left`, `fixed`, `setprecision` giúp kẻ bảng thẳng hàng.
- `using namespace std;`: Giúp viết ngắn gọn `cout`, `cin`, `string` thay vì phải viết `std::cout`, `std::cin`, `std::string`.
- `const int MAX_PHONG = 100;`: Khai báo hằng số (`const` = không thể thay đổi giá trị) quy định mảng chứa tối đa 100 phòng.

### 2.2. Cấu trúc dữ liệu `struct Phong`
```cpp
struct Phong {
    string maPhong;
    string loaiPhong;
    double giaThue;
    bool dangDuocThue;
};
```
- `struct Phong { ... };`: Tạo một kiểu dữ liệu mới tên là `Phong` để gom 4 thông tin của một phòng lại thành 1 biến duy nhất. (Lưu ý dấu `;` bắt buộc ở cuối `}`).
- `string maPhong;`: Lưu mã phòng (chuỗi ký tự, ví dụ `"P101"`).
- `string loaiPhong;`: Lưu loại phòng (`"Don"`, `"Doi"`, `"VIP"`).
- `double giaThue;`: Lưu giá thuê mỗi đêm (kiểu số thực `double` để chứa số tiền lớn).
- `bool dangDuocThue;`: Kiểu đúng/sai (`true` = đang được thuê, `false` = đang trống).

### 2.3. Hàm xóa bộ nhớ đệm `xoaBoNhoDem()`
```cpp
void xoaBoNhoDem() {
    cin.clear();
    cin.ignore(1000, '\n');
}
```
- `void`: Hàm không trả về giá trị nào.
- `cin.clear();`: Nếu người dùng nhập chữ vào chỗ đòi nhập số, `cin` sẽ bị "lỗi" và khóa lại. Lệnh này xóa trạng thái lỗi để `cin` hoạt động bình thường trở lại.
- `cin.ignore(1000, '\n');`: Bỏ qua tối đa 1000 ký tự thừa còn sót lại trên dòng nhập cho đến khi gặp phím Enter (`'\n'`), tránh lỗi trôi lệnh `getline` ở phía sau.

### 2.4. Hàm kiểm tra trùng mã `tonTaiMaPhong`
```cpp
bool tonTaiMaPhong(Phong ds[], int n, string ma) {
    for (int i = 0; i < n; i++) {
        if (ds[i].maPhong == ma) {
            return true;
        }
    }
    return false;
}
```
- `bool`: Hàm trả về `true` (đúng) hoặc `false` (sai).
- `Phong ds[]`: Mảng chứa danh sách các phòng.
- `int n`: Số lượng phòng hiện có trong mảng.
- `string ma`: Chuỗi mã phòng cần kiểm tra.
- `for (int i = 0; i < n; i++)`: Vòng lặp duyệt từng phòng từ vị trí `0` đến `n - 1`.
- `if (ds[i].maPhong == ma) return true;`: Nếu mã phòng thứ `i` trùng với `ma` thì lập tức trả về `true` (đã tồn tại).
- `return false;`: Duyệt hết mảng không thấy trùng thì trả về `false`.

### 2.5. Hàm in tiêu đề và in 1 phòng
```cpp
void inTieuDeBang() {
    cout << left
         << setw(12) << "Ma phong"
         << setw(16) << "Loai phong"
         << setw(18) << "Gia thue (VND)"
         << setw(18) << "Tinh trang" << '\n';
    cout << string(64, '-') << '\n';
}
```
- `left`: Căn lề trái cho các cột.
- `setw(12)`: Đặt độ rộng cố định là 12 ký tự cho cột tiếp theo, giúp các cột thẳng hàng.
- `string(64, '-')`: Tạo một chuỗi gồm 64 dấu gạch ngang `-` để làm đường kẻ phân cách.
- `fixed << setprecision(0) << p.giaThue`: In số thực ở dạng số bình thường (không hiện dạng khoa học `1.5e+06`) và `0` chữ số thập phân.
- `if (p.dangDuocThue == true) ... else ...`: Kiểm tra nếu `dangDuocThue` là `true` thì gán chữ `"Dang duoc thue"`, ngược lại (`false`) thì gán `"Dang trong"`.

### 2.6. Chức năng 1: Thêm phòng mới `themPhong(Phong ds[], int& n)`
- `int& n`: Dấu `&` (tham chiếu) cực kỳ quan trọng — khi hàm tăng `n++`, giá trị `soLuong` ở hàm `main()` cũng tăng theo.
- `if (n >= MAX_PHONG) { ... return; }`: Nếu mảng đã đủ 100 phòng thì báo đầy và thoát hàm ngay.
- `while (true) { ... }`: Vòng lặp vô tận dùng để ép người dùng nhập đúng; chỉ khi nào nhập hợp lệ mới gọi `break;` để thoát vòng lặp.
- `getline(cin, p.maPhong);`: Đọc cả dòng chữ (kể cả dấu cách) từ bàn phím vào `p.maPhong`.
- `if (p.maPhong.empty())`: Kiểm tra xem người dùng có bấm Enter bỏ trống không.
- `if (cin >> p.giaThue && p.giaThue > 0)`: Vừa đọc số vào `p.giaThue`, vừa kiểm tra xem đọc có thành công không (không nhập chữ) VÀ giá phải lớn hơn `0`.
- `ds[n] = p; n++;`: Lưu phòng mới `p` vào vị trí cuối cùng hiện tại của mảng (`ds[n]`), sau đó tăng tổng số lượng `n` lên 1.

### 2.7. Chức năng 2: Hiển thị tất cả `hienThiTatCa(Phong ds[], int n)`
- `if (n == 0) { ... return; }`: Nếu chưa có phòng nào (`n == 0`) thì thông báo trống và kết thúc hàm.
- Ngược lại, gọi `inTieuDeBang()` rồi dùng `for (int i = 0; i < n; i++)` gọi `inMotPhong(ds[i])` cho từng phòng.

### 2.8. Chức năng 3: Tìm kiếm theo mã `timKiemTheoMa(Phong ds[], int n)`
- Nhập `ma` cần tìm bằng `getline(cin, ma);`.
- Duyệt `for (int i = 0; i < n; i++)`, nếu `ds[i].maPhong == ma` thì in tiêu đề, in phòng `ds[i]` rồi `return;` thoát hàm luôn.
- Nếu chạy hết vòng lặp mà không `return`, nghĩa là không tìm thấy, in thông báo không tìm thấy.

### 2.9. Chức năng 4 & 5: Tìm giá cao nhất / thấp nhất
- Gán tạm `double maxGia = ds[0].giaThue;` (coi phòng đầu tiên có giá cao nhất).
- Duyệt từ `i = 1` đến `n - 1`: nếu thấy `ds[i].giaThue > maxGia` thì cập nhật `maxGia = ds[i].giaThue;`.
- Sau khi có `maxGia`, duyệt lại mảng từ `0` đến `n - 1`, phòng nào có `ds[i].giaThue == maxGia` thì in ra (cách này in được hết nếu có nhiều phòng cùng giá cao nhất).
- Hàm `hienThiGiaThapNhat` làm tương tự, chỉ đổi dấu `>` thành `<`.

### 2.10. Hàm `main()`
- `Phong danhSachPhong[MAX_PHONG];`: Tạo mảng chứa tối đa 100 phòng.
- `int soLuong = 0;`: Ban đầu chưa có phòng nào nên `soLuong = 0`.
- `do { ... } while (luaChon != 0);`: Vòng lặp `do-while` luôn chạy ít nhất 1 lần để hiện menu, lặp lại liên tục cho đến khi người dùng nhập `0`.
- `if (!(cin >> luaChon))`: Nếu người dùng nhập chữ thay vì số, `cin >> luaChon` trả về `false`, dấu `!` biến thành `true` để vào báo lỗi, gọi `xoaBoNhoDem()`, gán `luaChon = -1` rồi `continue;` quay lại đầu vòng lặp.
- `switch (luaChon) { case 1: ... break; ... }`: Rẽ nhánh theo số người dùng chọn (`1` đến `5` hoặc `0`), nếu nhập số khác thì rơi vào `default:`.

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
