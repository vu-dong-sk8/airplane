#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <conio.h>
#include <windows.h>
#include <sstream>
#include <algorithm>

using namespace std;

// ========== CẤU TRÚC DỮ LIỆU ==========

// Cấu trúc Khách hàng
struct KhachHang {
    int stt;
    string cmnd;
    string hoTen;
};

// Cấu trúc Vé
struct Ve {
    string maVe;
    string maChuyenBay;
    string cmnd;
    string hoTen;
    int soGhe;
};

// Cấu trúc Máy bay
struct MayBay {
    string soHieu;
    int soCho;
};

// Cấu trúc Chuyến bay
struct ChuyenBay {
    string maChuyenBay;
    string soHieuMayBay;
    string ngayKhoiHanh;
    string sanBayDen;
    int trangThai; // 0: hủy, 1: còn vé, 2: hết vé, 3: hoàn tất
    vector<Ve> danhSachVe;
    vector<int> danhSachGheTrong;
};

// Cấu trúc Admin
struct Admin {
    string user;
    string password;
};

// ========== BIẾN TOÀN CỤC ==========
vector<MayBay> dsMayBay;
vector<ChuyenBay> dsChuyenBay;
vector<KhachHang> dsKhachHang;
vector<Admin> dsAdmin;

// ========== HÀM HỖ TRỢ ==========

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

void clearScreen() {
    system("cls");
}

string trim(const string& str) {
    size_t first = str.find_first_not_of(' ');
    if (string::npos == first) return "";
    size_t last = str.find_last_not_of(' ');
    return str.substr(first, (last - first + 1));
}

// ========== XỬ LÝ FILE ==========

void taoFileMayBay() {
    ofstream file("MayBay.txt");
    if (file.is_open()) {
        file << "MB001|200\n";
        file << "MB002|180\n";
        file << "MB003|150\n";
        file << "MB004|220\n";
        file << "MB005|160\n";
        file.close();
    }
}

void taoFileChuyenBay() {
    ofstream file("ChuyenBay.txt");
    if (file.is_open()) {
        file << "CB001|MB001|10/11/2025|Ha Noi|1\n";
        file << "CB002|MB002|11/11/2025|Da Nang|1\n";
        file << "CB003|MB003|12/11/2025|Nha Trang|1\n";
        file << "CB004|MB001|13/11/2025|Can Tho|1\n";
        file << "CB005|MB004|14/11/2025|Phu Quoc|1\n";
        file.close();
    }
}

void taoFileKhachHang() {
    ofstream file("KhachHang.txt");
    if (file.is_open()) {
        file << "1|079123456789|Nguyen Van A\n";
        file << "2|079987654321|Tran Thi B\n";
        file << "3|079456123789|Le Van C\n";
        file << "4|079321654987|Pham Thi D\n";
        file << "5|079789456123|Hoang Van E\n";
        file.close();
    }
}

void taoFileAdmin() {
    ofstream file("Admin.txt");
    if (file.is_open()) {
        file << "admin|admin123\n";
        file << "user1|pass123\n";
        file << "manager|manager456\n";
        file.close();
    }
}

void docFileMayBay() {
    dsMayBay.clear();
    ifstream file("MayBay.txt");
    if (!file.is_open()) {
        taoFileMayBay();
        file.open("MayBay.txt");
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        MayBay mb;
        getline(ss, mb.soHieu, '|');
        ss >> mb.soCho;
        dsMayBay.push_back(mb);
    }
    file.close();
}

void docFileChuyenBay() {
    dsChuyenBay.clear();
    ifstream file("ChuyenBay.txt");
    if (!file.is_open()) {
        taoFileChuyenBay();
        file.open("ChuyenBay.txt");
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        ChuyenBay cb;
        getline(ss, cb.maChuyenBay, '|');
        getline(ss, cb.soHieuMayBay, '|');
        getline(ss, cb.ngayKhoiHanh, '|');
        getline(ss, cb.sanBayDen, '|');
        ss >> cb.trangThai;

        // Tìm số chỗ của máy bay
        int soCho = 0;
        for (const auto& mb : dsMayBay) {
            if (mb.soHieu == cb.soHieuMayBay) {
                soCho = mb.soCho;
                break;
            }
        }

        // Khởi tạo danh sách ghế trống
        for (int i = 1; i <= soCho; i++) {
            cb.danhSachGheTrong.push_back(i);
        }

        dsChuyenBay.push_back(cb);
    }
    file.close();

    // Đọc các vé đã đặt
    for (auto& cb : dsChuyenBay) {
        for (int i = 1; i <= 200; i++) {
            string tenFile = cb.maChuyenBay + "_" + to_string(i) + ".txt";
            ifstream fileVe(tenFile);
            if (fileVe.is_open()) {
                Ve ve;
                getline(fileVe, ve.maVe);
                getline(fileVe, ve.maChuyenBay);
                getline(fileVe, ve.cmnd);
                getline(fileVe, ve.hoTen);
                fileVe >> ve.soGhe;
                cb.danhSachVe.push_back(ve);

                // Xóa ghế khỏi danh sách ghế trống
                cb.danhSachGheTrong.erase(
                    remove(cb.danhSachGheTrong.begin(),
                        cb.danhSachGheTrong.end(),
                        ve.soGhe),
                    cb.danhSachGheTrong.end()
                );

                fileVe.close();
            }
        }

        // Cập nhật trạng thái
        if (cb.danhSachGheTrong.empty()) {
            cb.trangThai = 2; // Hết vé
        }
    }
}

void docFileKhachHang() {
    dsKhachHang.clear();
    ifstream file("KhachHang.txt");
    if (!file.is_open()) {
        taoFileKhachHang();
        file.open("KhachHang.txt");
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        KhachHang kh;
        ss >> kh.stt;
        ss.ignore();
        getline(ss, kh.cmnd, '|');
        getline(ss, kh.hoTen);
        dsKhachHang.push_back(kh);
    }
    file.close();
}

void docFileAdmin() {
    dsAdmin.clear();
    ifstream file("Admin.txt");
    if (!file.is_open()) {
        taoFileAdmin();
        file.open("Admin.txt");
    }

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Admin ad;
        getline(ss, ad.user, '|');
        getline(ss, ad.password);
        dsAdmin.push_back(ad);
    }
    file.close();
}

void luuFileChuyenBay() {
    ofstream file("ChuyenBay.txt");
    for (const auto& cb : dsChuyenBay) {
        file << cb.maChuyenBay << "|"
            << cb.soHieuMayBay << "|"
            << cb.ngayKhoiHanh << "|"
            << cb.sanBayDen << "|"
            << cb.trangThai << "\n";
    }
    file.close();
}

void luuFileKhachHang() {
    ofstream file("KhachHang.txt");
    for (const auto& kh : dsKhachHang) {
        file << kh.stt << "|" << kh.cmnd << "|" << kh.hoTen << "\n";
    }
    file.close();
}

void luuVeRaFile(const Ve& ve) {
    ofstream file(ve.maVe + ".txt");
    file << ve.maVe << "\n"
        << ve.maChuyenBay << "\n"
        << ve.cmnd << "\n"
        << ve.hoTen << "\n"
        << ve.soGhe;
    file.close();
}

void xoaFileVe(const string& maVe) {
    remove((maVe + ".txt").c_str());
}

// ========== HIỂN THỊ ==========

void hienThiTieuDe(const string& tieuDe) {
    clearScreen();
    setColor(11); // Cyan
    cout << "\n";
    cout << "========================================================\n";
    cout << "           " << tieuDe << "\n";
    cout << "========================================================\n";
    setColor(7); // White
}

string getTrangThaiString(int trangThai) {
    switch (trangThai) {
    case 0: return "Huy chuyen";
    case 1: return "Con ve";
    case 2: return "Het ve";
    case 3: return "Hoan tat";
    default: return "Khong xac dinh";
    }
}

void hienThiDanhSachChuyenBay() {
    hienThiTieuDe("DANH SACH CHUYEN BAY");

    setColor(14); // Yellow
    cout << left << setw(12) << "Ma CB"
        << setw(12) << "May bay"
        << setw(15) << "Ngay KH"
        << setw(20) << "San bay den"
        << setw(15) << "Trang thai"
        << setw(10) << "So ve" << "\n";
    cout << string(84, '-') << "\n";
    setColor(7);

    for (const auto& cb : dsChuyenBay) {
        cout << left << setw(12) << cb.maChuyenBay
            << setw(12) << cb.soHieuMayBay
            << setw(15) << cb.ngayKhoiHanh
            << setw(20) << cb.sanBayDen
            << setw(15) << getTrangThaiString(cb.trangThai)
            << setw(10) << cb.danhSachVe.size() << "\n";
    }

    setColor(10);
    cout << "\nNhan phim bat ky de tiep tuc...";
    setColor(7);
    _getch();
}

// ========== VALIDATION ==========

bool kiemTraChuoi(const string& str) {
    // Kiểm tra chuỗi không rỗng và không chỉ chứa khoảng trắng
    if (str.empty() || trim(str).empty()) {
        return false;
    }

    // Kiểm tra không chứa ký tự đặc biệt không hợp lệ
    for (char c : str) {
        if (c == '|' || c == '\n' || c == '\r' || c == '\t') {
            return false;
        }
    }
    return true;
}

bool kiemTraCMND(const string& cmnd) {
    string cmndTrim = trim(cmnd);

    // CMND phải có độ dài từ 9-12 ký tự
    if (cmndTrim.length() < 9 || cmndTrim.length() > 12) {
        return false;
    }

    // CMND chỉ chứa số
    for (char c : cmndTrim) {
        if (!isdigit(c)) {
            return false;
        }
    }

    return true;
}

bool kiemTraHoTen(const string& hoTen) {
    string hoTenTrim = trim(hoTen);

    // Họ tên phải có ít nhất 3 ký tự
    if (hoTenTrim.length() < 3) {
        return false;
    }

    // Họ tên chỉ chứa chữ cái và khoảng trắng
    for (char c : hoTenTrim) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }

    // Không được có nhiều khoảng trắng liên tiếp
    for (size_t i = 0; i < hoTenTrim.length() - 1; i++) {
        if (hoTenTrim[i] == ' ' && hoTenTrim[i + 1] == ' ') {
            return false;
        }
    }

    return true;
}

bool kiemTraSoGhe(const string& input, int& soGhe) {
    string inputTrim = trim(input);

    // Kiểm tra chuỗi chỉ chứa số
    if (inputTrim.empty()) {
        return false;
    }

    for (char c : inputTrim) {
        if (!isdigit(c)) {
            return false;
        }
    }

    try {
        soGhe = stoi(inputTrim);
        if (soGhe <= 0) {
            return false;
        }
    }
    catch (...) {
        return false;
    }

    return true;
}

// ========== ĐẶT VÉ ==========

void datVe() {
    hienThiTieuDe("DAT VE");

    // Hiển thị danh sách chuyến bay còn vé
    setColor(10);
    cout << "\nCac chuyen bay con ve:\n";
    setColor(7);
    for (const auto& cb : dsChuyenBay) {
        if (cb.trangThai == 1) {
            cout << cb.maChuyenBay << " - " << cb.sanBayDen
                << " (" << cb.ngayKhoiHanh << ") - Con "
                << cb.danhSachGheTrong.size() << " ghe\n";
        }
    }

    string maChuyenBay;
    cout << "\nNhap ma chuyen bay: ";
    cin >> maChuyenBay;
    cin.ignore();

    maChuyenBay = trim(maChuyenBay);
    if (!kiemTraChuoi(maChuyenBay)) {
        setColor(12);
        cout << "\nMa chuyen bay khong hop le!\n";
        setColor(7);
        _getch();
        return;
    }

    // Tìm chuyến bay
    ChuyenBay* cb = nullptr;
    for (auto& c : dsChuyenBay) {
        if (c.maChuyenBay == maChuyenBay) {
            cb = &c;
            break;
        }
    }

    if (cb == nullptr) {
        setColor(12);
        cout << "\nKhong tim thay chuyen bay!\n";
        setColor(7);
        _getch();
        return;
    }

    if (cb->trangThai != 1) {
        setColor(12);
        cout << "\nChuyen bay khong the dat ve!\n";
        setColor(7);
        _getch();
        return;
    }

    if (cb->danhSachGheTrong.empty()) {
        setColor(12);
        cout << "\nChuyen bay da het ghe!\n";
        setColor(7);
        _getch();
        return;
    }

    // Hiển thị ghế trống
    setColor(10);
    cout << "\nCac ghe con trong: ";
    for (int i = 0; i < cb->danhSachGheTrong.size() && i < 20; i++) {
        cout << cb->danhSachGheTrong[i] << " ";
    }
    if (cb->danhSachGheTrong.size() > 20) {
        cout << "...";
    }
    cout << "\n";
    setColor(7);

    string inputSoGhe;
    int soGhe;
    cout << "Chon so ghe: ";
    getline(cin, inputSoGhe);

    if (!kiemTraSoGhe(inputSoGhe, soGhe)) {
        setColor(12);
        cout << "\nSo ghe khong hop le! Phai la so nguyen duong.\n";
        setColor(7);
        _getch();
        return;
    }

    // Kiểm tra ghế có trống không
    bool gheHopLe = false;
    for (int g : cb->danhSachGheTrong) {
        if (g == soGhe) {
            gheHopLe = true;
            break;
        }
    }

    if (!gheHopLe) {
        setColor(12);
        cout << "\nGhe khong hop le hoac da co nguoi dat!\n";
        setColor(7);
        _getch();
        return;
    }

    string cmnd, hoTen;

    // Nhập và kiểm tra CMND
    bool cmndHopLe = false;
    while (!cmndHopLe) {
        cout << "Nhap CMND (9-12 chu so): ";
        getline(cin, cmnd);
        cmnd = trim(cmnd);

        if (cmnd.empty()) {
            setColor(12);
            cout << "CMND khong duoc de trong!\n";
            setColor(7);
            continue;
        }

        if (!kiemTraCMND(cmnd)) {
            setColor(12);
            cout << "CMND khong hop le! Phai la so, do dai 9-12 chu so.\n";
            setColor(7);

            char choice;
            cout << "Ban co muon nhap lai? (Y/N): ";
            cin >> choice;
            cin.ignore();
            if (choice == 'N' || choice == 'n') {
                return;
            }
        }
        else {
            cmndHopLe = true;
        }
    }

    // Nhập và kiểm tra Họ tên
    bool hoTenHopLe = false;
    while (!hoTenHopLe) {
        cout << "Nhap ho ten (chi chua chu cai): ";
        getline(cin, hoTen);
        hoTen = trim(hoTen);

        if (hoTen.empty()) {
            setColor(12);
            cout << "Ho ten khong duoc de trong!\n";
            setColor(7);
            continue;
        }

        if (!kiemTraHoTen(hoTen)) {
            setColor(12);
            cout << "Ho ten khong hop le! Chi duoc chua chu cai va khoang trang.\n";
            setColor(7);

            char choice;
            cout << "Ban co muon nhap lai? (Y/N): ";
            cin >> choice;
            cin.ignore();
            if (choice == 'N' || choice == 'n') {
                return;
            }
        }
        else {
            hoTenHopLe = true;
        }
    }

    // Tạo vé
    Ve ve;
    ve.maVe = maChuyenBay + "_" + to_string(soGhe);
    ve.maChuyenBay = maChuyenBay;
    ve.cmnd = cmnd;
    ve.hoTen = hoTen;
    ve.soGhe = soGhe;

    // Thêm vé vào chuyến bay
    cb->danhSachVe.push_back(ve);

    // Xóa ghế khỏi danh sách ghế trống
    cb->danhSachGheTrong.erase(
        remove(cb->danhSachGheTrong.begin(),
            cb->danhSachGheTrong.end(),
            soGhe),
        cb->danhSachGheTrong.end()
    );

    // Cập nhật trạng thái
    if (cb->danhSachGheTrong.empty()) {
        cb->trangThai = 2;
    }

    // Lưu vé ra file
    luuVeRaFile(ve);
    luuFileChuyenBay();

    setColor(10);
    cout << "\nDat ve thanh cong! Ma ve: " << ve.maVe << "\n";
    setColor(7);
    _getch();
}

// ========== ĐĂNG NHẬP ==========

bool dangNhap() {
    int soLanNhap = 0;

    while (soLanNhap < 3) {
        hienThiTieuDe("DANG NHAP HE THONG");

        string user, pass = "";
        cout << "User: ";
        cin >> user;

        cout << "Password: ";
        char ch;
        while ((ch = _getch()) != '\r') {
            if (ch == 27) { // ESC
                return false;
            }
            if (ch == '\b') { // Backspace
                if (!pass.empty()) {
                    pass.pop_back();
                    cout << "\b \b";
                }
            }
            else {
                pass += ch;
                cout << '*';
            }
        }
        cout << "\n";

        // Kiểm tra đăng nhập
        bool thanhCong = false;
        for (const auto& ad : dsAdmin) {
            if (ad.user == user && ad.password == pass) {
                thanhCong = true;
                break;
            }
        }

        if (thanhCong) {
            setColor(10);
            cout << "\nDang nhap thanh cong!\n";
            setColor(7);
            Sleep(1000);
            return true;
        }
        else {
            soLanNhap++;
            setColor(12);
            cout << "\nSai thong tin dang nhap! Con " << (3 - soLanNhap) << " lan.\n";
            setColor(7);
            if (soLanNhap < 3) {
                Sleep(1500);
            }
        }
    }

    setColor(12);
    cout << "\nDa nhap sai 3 lan. Thoat he thong!\n";
    setColor(7);
    Sleep(2000);
    return false;
}

// ========== XỬ LÝ ĐẶT VÉ (ADMIN) ==========

void xuLyDatVe() {
    hienThiTieuDe("XU LY DAT VE");

    if (dsKhachHang.empty()) {
        setColor(12);
        cout << "\nKhong co khach hang nao dang cho!\n";
        setColor(7);
        _getch();
        return;
    }

    // Hiển thị danh sách khách hàng chờ
    setColor(10);
    cout << "\nDanh sach khach hang cho mua ve:\n";
    setColor(7);
    for (const auto& kh : dsKhachHang) {
        cout << kh.stt << ". " << kh.hoTen << " - " << kh.cmnd << "\n";
    }

    int stt;
    cout << "\nChon so thu tu khach hang: ";
    cin >> stt;
    cin.ignore();

    KhachHang* kh = nullptr;
    for (auto& k : dsKhachHang) {
        if (k.stt == stt) {
            kh = &k;
            break;
        }
    }

    if (kh == nullptr) {
        setColor(12);
        cout << "\nKhong tim thay khach hang!\n";
        setColor(7);
        _getch();
        return;
    }

    // Hiển thị chuyến bay còn vé
    setColor(10);
    cout << "\nCac chuyen bay con ve:\n";
    setColor(7);
    for (const auto& cb : dsChuyenBay) {
        if (cb.trangThai == 1 && !cb.danhSachGheTrong.empty()) {
            cout << cb.maChuyenBay << " - " << cb.sanBayDen
                << " (" << cb.ngayKhoiHanh << ") - Con "
                << cb.danhSachGheTrong.size() << " ghe\n";
        }
    }

    string maChuyenBay;
    cout << "\nNhap ma chuyen bay: ";
    cin >> maChuyenBay;
    cin.ignore();

    ChuyenBay* cb = nullptr;
    for (auto& c : dsChuyenBay) {
        if (c.maChuyenBay == maChuyenBay) {
            cb = &c;
            break;
        }
    }

    if (cb == nullptr || cb->trangThai != 1) {
        setColor(12);
        cout << "\nChuyen bay khong hop le!\n";
        setColor(7);
        _getch();
        return;
    }

    // Hiển thị ghế trống
    setColor(10);
    cout << "\nCac ghe con trong: ";
    for (int g : cb->danhSachGheTrong) {
        cout << g << " ";
    }
    cout << "\n";
    setColor(7);

    int soGhe;
    cout << "Chon so ghe: ";
    cin >> soGhe;

    bool gheHopLe = false;
    for (int g : cb->danhSachGheTrong) {
        if (g == soGhe) {
            gheHopLe = true;
            break;
        }
    }

    if (!gheHopLe) {
        setColor(12);
        cout << "\nGhe khong hop le!\n";
        setColor(7);
        _getch();
        return;
    }

    // Tạo vé
    Ve ve;
    ve.maVe = maChuyenBay + "_" + to_string(soGhe);
    ve.maChuyenBay = maChuyenBay;
    ve.cmnd = kh->cmnd;
    ve.hoTen = kh->hoTen;
    ve.soGhe = soGhe;

    cb->danhSachVe.push_back(ve);
    cb->danhSachGheTrong.erase(
        remove(cb->danhSachGheTrong.begin(),
            cb->danhSachGheTrong.end(),
            soGhe),
        cb->danhSachGheTrong.end()
    );

    if (cb->danhSachGheTrong.empty()) {
        cb->trangThai = 2;
    }

    // Xóa khách hàng khỏi danh sách chờ
    dsKhachHang.erase(
        remove_if(dsKhachHang.begin(), dsKhachHang.end(),
            [stt](const KhachHang& k) { return k.stt == stt; }),
        dsKhachHang.end()
    );

    luuVeRaFile(ve);
    luuFileChuyenBay();
    luuFileKhachHang();

    setColor(10);
    cout << "\nXu ly dat ve thanh cong! Ma ve: " << ve.maVe << "\n";
    setColor(7);
    _getch();
}

// ========== XỬ LÝ TRẢ VÉ ==========

void xuLyTraVe() {
    hienThiTieuDe("XU LY TRA VE");

    string maVe;
    cout << "Nhap ma ve can tra: ";
    cin >> maVe;
    cin.ignore();

    // Tìm vé
    ChuyenBay* cb = nullptr;
    Ve* ve = nullptr;

    for (auto& c : dsChuyenBay) {
        for (auto& v : c.danhSachVe) {
            if (v.maVe == maVe) {
                cb = &c;
                ve = &v;
                break;
            }
        }
        if (ve != nullptr) break;
    }

    if (ve == nullptr) {
        setColor(12);
        cout << "\nKhong tim thay ve!\n";
        setColor(7);
        _getch();
        return;
    }

    if (cb->trangThai == 3) {
        setColor(12);
        cout << "\nChuyen bay da hoan tat, khong the tra ve!\n";
        setColor(7);
        _getch();
        return;
    }

    int soGhe = ve->soGhe;

    // Xóa vé
    cb->danhSachVe.erase(
        remove_if(cb->danhSachVe.begin(), cb->danhSachVe.end(),
            [maVe](const Ve& v) { return v.maVe == maVe; }),
        cb->danhSachVe.end()
    );

    // Thêm ghế vào danh sách ghế trống
    cb->danhSachGheTrong.push_back(soGhe);
    sort(cb->danhSachGheTrong.begin(), cb->danhSachGheTrong.end());

    // Cập nhật trạng thái
    if (cb->trangThai == 2) {
        cb->trangThai = 1;
    }

    xoaFileVe(maVe);
    luuFileChuyenBay();

    setColor(10);
    cout << "\nTra ve thanh cong!\n";
    setColor(7);
    _getch();
}

// ========== THỐNG KÊ ==========

void hienThiDanhSachKhachTheoChuyenBay() {
    hienThiTieuDe("DANH SACH KHACH HANG THEO CHUYEN BAY");

    string maChuyenBay;
    cout << "Nhap ma chuyen bay: ";
    cin >> maChuyenBay;

    ChuyenBay* cb = nullptr;
    for (auto& c : dsChuyenBay) {
        if (c.maChuyenBay == maChuyenBay) {
            cb = &c;
            break;
        }
    }

    if (cb == nullptr) {
        setColor(12);
        cout << "\nKhong tim thay chuyen bay!\n";
        setColor(7);
        _getch();
        return;
    }

    cout << "\n";
    setColor(14);
    cout << left << setw(15) << "Ma ve"
        << setw(15) << "CMND"
        << setw(25) << "Ho ten"
        << setw(10) << "So ghe" << "\n";
    cout << string(65, '-') << "\n";
    setColor(7);

    for (const auto& ve : cb->danhSachVe) {
        cout << left << setw(15) << ve.maVe
            << setw(15) << ve.cmnd
            << setw(25) << ve.hoTen
            << setw(10) << ve.soGhe << "\n";
    }

    setColor(10);
    cout << "\nTong so khach: " << cb->danhSachVe.size() << "\n";
    cout << "\nNhan phim bat ky de tiep tuc...";
    setColor(7);
    _getch();
}

void hienThiDanhSachGheTrong() {
    hienThiTieuDe("DANH SACH GHE TRONG");

    string maChuyenBay;
    cout << "Nhap ma chuyen bay: ";
    cin >> maChuyenBay;

    ChuyenBay* cb = nullptr;
    for (auto& c : dsChuyenBay) {
        if (c.maChuyenBay == maChuyenBay) {
            cb = &c;
            break;
        }
    }

    if (cb == nullptr) {
        setColor(12);
        cout << "\nKhong tim thay chuyen bay!\n";
        setColor(7);
        _getch();
        return;
    }

    setColor(10);
    cout << "\nCac ghe con trong:\n";
    setColor(7);

    int count = 0;
    for (int g : cb->danhSachGheTrong) {
        cout << setw(4) << g << " ";
        count++;
        if (count % 15 == 0) cout << "\n";
    }

    setColor(10);
    cout << "\n\nTong so ghe trong: " << cb->danhSachGheTrong.size() << "\n";
    cout << "\nNhan phim bat ky de tiep tuc...";
    setColor(7);
    _getch();
}

void thongKeSoChuyenBayCuaMayBay() {
    hienThiTieuDe("THONG KE SO CHUYEN BAY CUA MAY BAY");

    string soHieuMayBay;
    cout << "Nhap so hieu may bay: ";
    cin >> soHieuMayBay;

    int soChuyenBay = 0;
    vector<string> danhSachChuyenBay;

    for (const auto& cb : dsChuyenBay) {
        if (cb.soHieuMayBay == soHieuMayBay) {
            soChuyenBay++;
            danhSachChuyenBay.push_back(cb.maChuyenBay);
        }
    }

    if (soChuyenBay == 0) {
        setColor(12);
        cout << "\nKhong tim thay may bay hoac may bay chua co chuyen bay nao!\n";
        setColor(7);
        _getch();
        return;
    }

    setColor(10);
    cout << "\nSo hieu may bay: " << soHieuMayBay << "\n";
    cout << "So luong chuyen bay: " << soChuyenBay << "\n\n";
    cout << "Danh sach chuyen bay:\n";
    setColor(7);

    for (const auto& ma : danhSachChuyenBay) {
        for (const auto& cb : dsChuyenBay) {
            if (cb.maChuyenBay == ma) {
                cout << "- " << ma << " | " << cb.sanBayDen
                    << " | " << cb.ngayKhoiHanh
                    << " | " << getTrangThaiString(cb.trangThai) << "\n";
                break;
            }
        }
    }

    setColor(10);
    cout << "\nNhan phim bat ky de tiep tuc...";
    setColor(7);
    _getch();
}

void menuThongKe() {
    while (true) {
        hienThiTieuDe("MENU THONG KE");

        setColor(14);
        cout << "\n1. Hien thi danh sach khach cua mot chuyen bay\n";
        cout << "2. Hien thi danh sach ghe con trong cua mot chuyen bay\n";
        cout << "3. Thong ke so luong chuyen bay cua mot may bay\n";
        cout << "0. Quay lai\n";
        setColor(7);

        cout << "\nChon chuc nang: ";
        int chon;
        cin >> chon;
        cin.ignore();

        switch (chon) {
        case 1:
            hienThiDanhSachKhachTheoChuyenBay();
            break;
        case 2:
            hienThiDanhSachGheTrong();
            break;
        case 3:
            thongKeSoChuyenBayCuaMayBay();
            break;
        case 0:
            return;
        default:
            setColor(12);
            cout << "\nLua chon khong hop le!\n";
            setColor(7);
            Sleep(1000);
        }
    }
}

// ========== MENU QUẢN LÝ ==========

void menuQuanLy() {
    while (true) {
        hienThiTieuDe("MENU QUAN LY");

        setColor(14);
        cout << "\n1. Xu ly dat ve\n";
        cout << "2. Xu ly tra ve\n";
        cout << "3. Thong ke\n";
        cout << "0. Dang xuat\n";
        setColor(7);

        cout << "\nChon chuc nang: ";
        int chon;
        cin >> chon;
        cin.ignore();

        switch (chon) {
        case 1:
            xuLyDatVe();
            break;
        case 2:
            xuLyTraVe();
            break;
        case 3:
            menuThongKe();
            break;
        case 0:
            setColor(10);
            cout << "\nDang xuat thanh cong!\n";
            setColor(7);
            Sleep(1000);
            return;
        default:
            setColor(12);
            cout << "\nLua chon khong hop le!\n";
            setColor(7);
            Sleep(1000);
        }
    }
}

// ========== MENU CHÍNH ==========

void menuChinh() {
    while (true) {
        hienThiTieuDe("HE THONG QUAN LY CHUYEN BAY");

        setColor(14);
        cout << "\n1. Hien thi danh sach cac chuyen bay\n";
        cout << "2. Dat ve\n";
        cout << "3. Quan ly\n";
        cout << "0. Thoat\n";
        setColor(7);

        cout << "\nChon chuc nang: ";
        int chon;
        cin >> chon;
        cin.ignore();

        switch (chon) {
        case 1:
            hienThiDanhSachChuyenBay();
            break;
        case 2:
            datVe();
            break;
        case 3:
            if (dangNhap()) {
                menuQuanLy();
            }
            break;
        case 0:
            setColor(10);
            cout << "\nCam on ban da su dung he thong!\n";
            setColor(7);
            Sleep(1500);
            return;
        default:
            setColor(12);
            cout << "\nLua chon khong hop le!\n";
            setColor(7);
            Sleep(1000);
        }
    }
}

// ========== HÀM MAIN ==========

int main() {
    // Thiết lập console
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // Đọc dữ liệu từ file
    docFileMayBay();
    docFileChuyenBay();
    docFileKhachHang();
    docFileAdmin();

    // Hiển thị màn hình chào mừng
    setColor(11);
    cout << "\n\n";
    cout << "        ========================================\n";
    cout << "        |                                      |\n";
    cout << "        |   HE THONG QUAN LY CHUYEN BAY       |\n";
    cout << "        |                                      |\n";
    cout << "        |   Chao mung ban den voi he thong!   |\n";
    cout << "        |                                      |\n";
    cout << "        ========================================\n";
    setColor(7);
    cout << "\n";
    setColor(10);
    cout << "               Nhan phim bat ky de tiep tuc...\n";
    setColor(7);
    _getch();

    // Chạy menu chính
    menuChinh();

    return 0;
}