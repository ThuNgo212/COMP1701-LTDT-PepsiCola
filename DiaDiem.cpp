
#include "DiaDiem.h"
#include <fstream>
#include <sstream>
#include <iomanip>

// ================= CONSTRUCTOR =================

DiaDiem::DiaDiem() {
    maDiaDiem = "";
    tenDiaDiem = "";
    diaChi = "";
    moTa = "";
    viDo = 0;
    kinhDo = 0;
}

DiaDiem::DiaDiem(string ma, string ten, string dc,
                 string mota, double vd, double kd) {
    maDiaDiem = ma;
    tenDiaDiem = ten;
    diaChi = dc;
    moTa = mota;
    viDo = vd;
    kinhDo = kd;
}

// ================= GETTER =================

string DiaDiem::getMaDiaDiem() const {
    return maDiaDiem;
}

string DiaDiem::getTenDiaDiem() const {
    return tenDiaDiem;
}

string DiaDiem::getDiaChi() const {
    return diaChi;
}

string DiaDiem::getMoTa() const {
    return moTa;
}

double DiaDiem::getViDo() const {
    return viDo;
}

double DiaDiem::getKinhDo() const {
    return kinhDo;
}

// ================= SETTER =================

void DiaDiem::setMaDiaDiem(string ma) {
    maDiaDiem = ma;
}

void DiaDiem::setTenDiaDiem(string ten) {
    tenDiaDiem = ten;
}

void DiaDiem::setDiaChi(string dc) {
    diaChi = dc;
}

void DiaDiem::setMoTa(string mota) {
    moTa = mota;
}

void DiaDiem::setViDo(double vd) {
    viDo = vd;
}

void DiaDiem::setKinhDo(double kd) {
    kinhDo = kd;
}

// ================= HIEN THI =================

void DiaDiem::hienThi() const {
    cout << "\nMa dia diem: " << maDiaDiem;
    cout << "\nTen dia diem: " << tenDiaDiem;
    cout << "\nDia chi: " << diaChi;
    cout << "\nMo ta: " << moTa;
    cout << "\nVi do: " << viDo;
    cout << "\nKinh do: " << kinhDo;
    cout << "\n-----------------------------";
}

// ================= KHOI TAO FILE =================

void DiaDiem::khoiTaoFile() {
    ifstream file("dia_diem.txt");

    if (!file.good()) {
        ofstream taoFile("dia_diem.txt");
        taoFile.close();
    }

    file.close();
}

// ================= DOC FILE =================

vector<DiaDiem> DiaDiem::docFile() {
    khoiTaoFile();

    vector<DiaDiem> ds;
    ifstream file("dia_diem.txt");

    string dong;

    while (getline(file, dong)) {
        if (dong.empty()) continue;

        stringstream ss(dong);

        string ma, ten, dc, mota;
        double vd, kd;

        string temp;

        if (!getline(ss, ma, '|')) continue;
        if (!getline(ss, ten, '|')) continue;
        if (!getline(ss, dc, '|')) continue;
        if (!getline(ss, mota, '|')) continue;
        if (!getline(ss, temp, '|')) continue;

        try {
            vd = stod(temp);

            if (!(ss >> kd)) continue;

            ds.push_back(
                DiaDiem(ma, ten, dc, mota, vd, kd)
            );
        }
        catch (...) {
            continue;
        }
    }

    file.close();
    return ds;
}

// ================= GHI FILE =================

void DiaDiem::ghiFile(const vector<DiaDiem>& ds) {
    ofstream file("dia_diem.txt");

    if (!file.is_open()) {
        cout << "Khong the mo file de ghi!";
        return;
    }

    file << fixed << setprecision(6);

    for (size_t i = 0; i < ds.size(); i++) {
        file << ds[i].maDiaDiem << "|"
             << ds[i].tenDiaDiem << "|"
             << ds[i].diaChi << "|"
             << ds[i].moTa << "|"
             << ds[i].viDo << "|"
             << ds[i].kinhDo << "\n";
    }

    file.close();
}

// ================= THEM DIA DIEM =================

bool DiaDiem::themDiaDiem(
    vector<DiaDiem>& ds,
    const DiaDiem& dd
) {
    // Kiem tra ma trung
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].maDiaDiem == dd.maDiaDiem) {
            cout << "\nMa dia diem da ton tai!";
            return false;
        }
    }

    // Them vao danh sach
    ds.push_back(dd);

    // Cap nhat file
    ghiFile(ds);

    cout << "\nThem dia diem thanh cong!";
    return true;
}

// ================= XOA DIA DIEM =================

bool DiaDiem::xoaDiaDiem(
    vector<DiaDiem>& ds,
    string ma
) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].maDiaDiem == ma) {

            ds.erase(ds.begin() + i);

            // Cap nhat file
            ghiFile(ds);

            cout << "\nXoa dia diem thanh cong!";
            return true;
        }
    }

    cout << "\nKhong tim thay ma dia diem!";
    return false;
}

// ================= HIEN THI DANH SACH =================

void DiaDiem::hienThiDanhSach(
    const vector<DiaDiem>& ds
) {
    if (ds.empty()) {
        cout << "\nDanh sach dia diem rong!";
        return;
    }

    cout << "\n========== DANH SACH DIA DIEM ==========";

    for (size_t i = 0; i < ds.size(); i++) {
        cout << "\n\nDia diem thu " << i + 1;
        ds[i].hienThi();
    }
}
