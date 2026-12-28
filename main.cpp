#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_PHONG = 100; // So luong phong toi da trong mang

// Cau truc luu tru thong tin mot phong khach san
struct Phong {
    string maPhong;
    string loaiPhong;   // Don, Doi, VIP...
    double giaThue;     // Gia thue moi dem (VND)
    bool dangDuocThue;  // true: Dang duoc thue, false: Dang trong
};

// Ham xoa bo nho dem ban phim khi nhap sai hoac truoc getline
void xoaBoNhoDem() {
    cin.clear();
    cin.ignore(1000, '\n');
}

// Ham kiem tra ma phong da ton tai trong danh sach hay chua
bool tonTaiMaPhong(Phong ds[], int n, string ma) {
    for (int i = 0; i < n; i++) {
        if (ds[i].maPhong == ma) {
            return true;
        }
    }
    return false;
}

// Ham hien thi tieu de bang
void inTieuDeBang() {
    cout << left
         << setw(12) << "Ma phong"
         << setw(16) << "Loai phong"
         << setw(18) << "Gia thue (VND)"
         << setw(18) << "Tinh trang" << '\n';
    cout << string(64, '-') << '\n';
}

// Ham in thong tin 1 phong theo dang bang
void inMotPhong(Phong p) {
    string tinhTrang;
    if (p.dangDuocThue == true) {
        tinhTrang = "Dang duoc thue";
    } else {
        tinhTrang = "Dang trong";
    }

    cout << left
         << setw(12) << p.maPhong
         << setw(16) << p.loaiPhong
         << setw(18) << fixed << setprecision(0) << p.giaThue
         << setw(18) << tinhTrang << '\n';
}

// 1. Chuc nang them phong moi
void themPhong(Phong ds[], int& n) {
    if (n >= MAX_PHONG) {
        cout << "\nDanh sach phong da day (toi da " << MAX_PHONG << " phong)!\n";
        return;
    }

    Phong p;
    cout << "\n--- THEM PHONG MOI ---\n";

    // Nhap va kiem tra ma phong khong rong, khong trung
    while (true) {
        cout << "Nhap ma phong (VD: P101): ";
        getline(cin, p.maPhong);
        if (p.maPhong.empty()) {
            cout << "Loi: Ma phong khong duoc de trong!\n";
        } else if (tonTaiMaPhong(ds, n, p.maPhong)) {
            cout << "Loi: Ma phong da ton tai! Vui long nhap ma khac.\n";
        } else {
            break;
        }
    }

    // Nhap loai phong
    while (true) {
        cout << "Nhap loai phong (Don / Doi / VIP): ";
        getline(cin, p.loaiPhong);
        if (!p.loaiPhong.empty()) {
            break;
        }
        cout << "Loi: Loai phong khong duoc de trong!\n";
    }

    // Nhap va kiem tra gia thue > 0
    while (true) {
        cout << "Nhap gia thue moi dem (VND): ";
        if (cin >> p.giaThue && p.giaThue > 0) {
            xoaBoNhoDem();
            break;
        }
        cout << "Loi: Gia thue phai la so duong!\n";
        xoaBoNhoDem();
    }

    // Nhap va kiem tra tinh trang (0 hoac 1)
    int trangThai;
    while (true) {
        cout << "Tinh trang (0 - Dang trong, 1 - Dang duoc thue): ";
        if (cin >> trangThai && (trangThai == 0 || trangThai == 1)) {
            p.dangDuocThue = (trangThai == 1);
            xoaBoNhoDem();
            break;
        }
        cout << "Loi: Vui long chi nhap 0 hoac 1!\n";
        xoaBoNhoDem();
    }

    ds[n] = p; // Luu phong moi vao vi tri cuoi mang
    n++;       // Tang so luong phong hien co len 1
    cout << "=> Them phong thanh cong!\n";
}

// 2. Chuc nang hien thi tat ca phong
void hienThiTatCa(Phong ds[], int n) {
    cout << "\n--- DANH SACH PHONG KHACH SAN ---\n";
    if (n == 0) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }
    inTieuDeBang();
    for (int i = 0; i < n; i++) {
        inMotPhong(ds[i]);
    }
}

// 3. Chuc nang tim kiem phong theo ma phong
void timKiemTheoMa(Phong ds[], int n) {
    cout << "\n--- TIM KIEM PHONG ---\n";
    if (n == 0) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    string ma;
    cout << "Nhap ma phong can tim: ";
    getline(cin, ma);

    for (int i = 0; i < n; i++) {
        if (ds[i].maPhong == ma) {
            cout << "Tim thay phong:\n";
            inTieuDeBang();
            inMotPhong(ds[i]);
            return;
        }
    }
    cout << "Khong tim thay phong co ma \"" << ma << "\".\n";
}

// 4. Chuc nang hien thi phong co gia thue cao nhat
void hienThiGiaCaoNhat(Phong ds[], int n) {
    cout << "\n--- PHONG CO GIA THUE CAO NHAT ---\n";
    if (n == 0) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    double maxGia = ds[0].giaThue;
    for (int i = 1; i < n; i++) {
        if (ds[i].giaThue > maxGia) {
            maxGia = ds[i].giaThue;
        }
    }

    inTieuDeBang();
    for (int i = 0; i < n; i++) {
        if (ds[i].giaThue == maxGia) {
            inMotPhong(ds[i]);
        }
    }
}

// 5. Chuc nang hien thi phong co gia thue thap nhat
void hienThiGiaThapNhat(Phong ds[], int n) {
    cout << "\n--- PHONG CO GIA THUE THAP NHAT ---\n";
    if (n == 0) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    double minGia = ds[0].giaThue;
    for (int i = 1; i < n; i++) {
        if (ds[i].giaThue < minGia) {
            minGia = ds[i].giaThue;
        }
    }

    inTieuDeBang();
    for (int i = 0; i < n; i++) {
        if (ds[i].giaThue == minGia) {
            inMotPhong(ds[i]);
        }
    }
}

int main() {
    Phong danhSachPhong[MAX_PHONG]; // Mang tinh luu toi da 100 phong
    int soLuong = 0;                // Bien dem so phong hien co
    int luaChon;

    do {
        cout << "\n========== QUAN LY PHONG KHACH SAN ==========\n";
        cout << "1. Them phong moi\n";
        cout << "2. Hien thi tat ca phong\n";
        cout << "3. Tim kiem phong theo ma\n";
        cout << "4. Hien thi phong co gia thue cao nhat\n";
        cout << "5. Hien thi phong co gia thue thap nhat\n";
        cout << "0. Thoat chuong trinh\n";
        cout << "=============================================\n";
        cout << "Nhap lua chon cua ban: ";

        if (!(cin >> luaChon)) {
            cout << "Loi: Vui long nhap mot so tu 0 den 5!\n";
            xoaBoNhoDem();
            luaChon = -1;
            continue;
        }
        xoaBoNhoDem();

        switch (luaChon) {
            case 1:
                themPhong(danhSachPhong, soLuong);
                break;
            case 2:
                hienThiTatCa(danhSachPhong, soLuong);
                break;
            case 3:
                timKiemTheoMa(danhSachPhong, soLuong);
                break;
            case 4:
                hienThiGiaCaoNhat(danhSachPhong, soLuong);
                break;
            case 5:
                hienThiGiaThapNhat(danhSachPhong, soLuong);
                break;
            case 0:
                cout << "Da thoat chuong trinh. Tam biet!\n";
                break;
            default:
                cout << "Lua chon khong hop le! Vui long chon tu 0 den 5.\n";
        }
    } while (luaChon != 0);

    return 0;
}
