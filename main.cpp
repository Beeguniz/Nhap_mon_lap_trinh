#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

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
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Ham kiem tra ma phong da ton tai trong danh sach hay chua
bool tonTaiMaPhong(const vector<Phong>& ds, const string& ma) {
    for (const auto& p : ds) {
        if (p.maPhong == ma) {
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
void inMotPhong(const Phong& p) {
    cout << left
         << setw(12) << p.maPhong
         << setw(16) << p.loaiPhong
         << setw(18) << fixed << setprecision(0) << p.giaThue
         << setw(18) << (p.dangDuocThue ? "Dang duoc thue" : "Dang trong") << '\n';
}

// 1. Chuc nang them phong moi
void themPhong(vector<Phong>& ds) {
    Phong p;
    cout << "\n--- THEM PHONG MOI ---\n";

    // Nhap va kiem tra ma phong khong rong, khong trung
    while (true) {
        cout << "Nhap ma phong (VD: P101): ";
        getline(cin, p.maPhong);
        if (p.maPhong.empty()) {
            cout << "Loi: Ma phong khong duoc de trong!\n";
        } else if (tonTaiMaPhong(ds, p.maPhong)) {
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

    ds.push_back(p);
    cout << "=> Them phong thanh cong!\n";
}

// 2. Chuc nang hien thi tat ca phong
void hienThiTatCa(const vector<Phong>& ds) {
    cout << "\n--- DANH SACH PHONG KHACH SAN ---\n";
    if (ds.empty()) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }
    inTieuDeBang();
    for (const auto& p : ds) {
        inMotPhong(p);
    }
}

// 3. Chuc nang tim kiem phong theo ma phong
void timKiemTheoMa(const vector<Phong>& ds) {
    cout << "\n--- TIM KIEM PHONG ---\n";
    if (ds.empty()) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    string ma;
    cout << "Nhap ma phong can tim: ";
    getline(cin, ma);

    for (const auto& p : ds) {
        if (p.maPhong == ma) {
            cout << "Tim thay phong:\n";
            inTieuDeBang();
            inMotPhong(p);
            return;
        }
    }
    cout << "Khong tim thay phong co ma \"" << ma << "\".\n";
}

// 4. Chuc nang hien thi phong co gia thue cao nhat
void hienThiGiaCaoNhat(const vector<Phong>& ds) {
    cout << "\n--- PHONG CO GIA THUE CAO NHAT ---\n";
    if (ds.empty()) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    double maxGia = ds[0].giaThue;
    for (const auto& p : ds) {
        if (p.giaThue > maxGia) {
            maxGia = p.giaThue;
        }
    }

    inTieuDeBang();
    for (const auto& p : ds) {
        if (p.giaThue == maxGia) {
            inMotPhong(p);
        }
    }
}

// 5. Chuc nang hien thi phong co gia thue thap nhat
void hienThiGiaThapNhat(const vector<Phong>& ds) {
    cout << "\n--- PHONG CO GIA THUE THAP NHAT ---\n";
    if (ds.empty()) {
        cout << "Danh sach phong hien dang trong.\n";
        return;
    }

    double minGia = ds[0].giaThue;
    for (const auto& p : ds) {
        if (p.giaThue < minGia) {
            minGia = p.giaThue;
        }
    }

    inTieuDeBang();
    for (const auto& p : ds) {
        if (p.giaThue == minGia) {
            inMotPhong(p);
        }
    }
}

int main() {
    vector<Phong> danhSachPhong;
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
                themPhong(danhSachPhong);
                break;
            case 2:
                hienThiTatCa(danhSachPhong);
                break;
            case 3:
                timKiemTheoMa(danhSachPhong);
                break;
            case 4:
                hienThiGiaCaoNhat(danhSachPhong);
                break;
            case 5:
                hienThiGiaThapNhat(danhSachPhong);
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
