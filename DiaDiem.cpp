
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
    gioMoCua = "";
}

DiaDiem::DiaDiem(string ma, string ten, string dc,
                 string mota, double vd, double kd,
                 string gio) {
    maDiaDiem = ma;
    tenDiaDiem = ten;
    diaChi = dc;
    moTa = mota;
    viDo = vd;
    kinhDo = kd;
    gioMoCua = gio;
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

string DiaDiem::getGioMoCua() const {
    return gioMoCua;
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

void DiaDiem::setGioMoCua(string gio) {
    gioMoCua = gio;
}

// ================= HIEN THI =================

void DiaDiem::hienThi() const {
    cout << "\nMa dia diem: " << maDiaDiem;
    cout << "\nTen: " << tenDiaDiem;
    cout << "\nDia chi: " << diaChi;
    cout << "\nMo ta: " << moTa;
    cout << "\nVi do: " << viDo;
    cout << "\nKinh do: " << kinhDo;
    cout << "\nGio mo cua: " << gioMoCua;
    cout << "\n--------------------------------";
}

// ================= KHOI TAO FILE =================

void DiaDiem::khoiTaoFile() {
    ifstream kiemTra("dia_diem.txt");

    // File da ton tai thi khong ghi de
    if (kiemTra.good()) {
        kiemTra.close();
        return;
    }

    kiemTra.close();

    // Tao file va nap du lieu ban dau
    ofstream file("dia_diem.txt");

    if (!file.is_open()) {
        cout << "Khong the tao file dia_diem.txt!";
        return;
    }

    file << fixed << setprecision(6);

    file <<
    "DD01|Dinh Doc Lap|135 Nam Ky Khoi Nghia, TP. Ho Chi Minh|Chua cap nhat|10.7769|106.6953|Tham khao gio mo cua chinh thuc\n"

    "DD02|Nha tho Duc Ba|1 Cong xa Paris, TP. Ho Chi Minh|Chua cap nhat|10.7798|106.6990|Tham khao gio mo cua chinh thuc\n"

    "DD03|Buu dien Thanh pho|2 Cong xa Paris, TP. Ho Chi Minh|Chua cap nhat|10.7799|106.6998|Tham khao gio mo cua chinh thuc\n"

    "DD04|Pho di bo Nguyen Hue|Duong Nguyen Hue, TP. Ho Chi Minh|Chua cap nhat|10.7745|106.7035|Ca ngay\n"

    "DD05|Cho Ben Thanh|Duong Le Loi, TP. Ho Chi Minh|Chua cap nhat|10.7725|106.6980|Tham khao gio mo cua chinh thuc\n"

    "DD06|Bao tang Chung tich Chien tranh|28 Vo Van Tan, TP. Ho Chi Minh|Chua cap nhat|10.7794|106.6922|Tham khao gio mo cua chinh thuc\n"

    "DD07|Nha hat Thanh pho|7 Cong truong Lam Son, TP. Ho Chi Minh|Chua cap nhat|10.7767|106.7030|Tham khao gio mo cua chinh thuc\n"

    "DD08|Toa nha Bitexco|2 Hai Trieu, TP. Ho Chi Minh|Chua cap nhat|10.7717|106.7044|Tham khao gio mo cua chinh thuc\n"

    "DD09|Thao Cam Vien Sai Gon|2 Nguyen Binh Khiem, TP. Ho Chi Minh|Chua cap nhat|10.7875|106.7050|Tham khao gio mo cua chinh thuc\n"

    "DD10|Ben Nha Rong|1 Nguyen Tat Thanh, TP. Ho Chi Minh|Chua cap nhat|10.7681|106.7068|Tham khao gio mo cua chinh thuc\n"

    "DD11|Chua Ngoc Hoang|73 Mai Thi Luu, TP. Ho Chi Minh|Chua cap nhat|10.7919|106.6985|Tham khao gio mo cua chinh thuc\n";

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
        string vd, kd, gio;

        if (!getline(ss, ma, '|')) continue;
        if (!getline(ss, ten, '|')) continue;
        if (!getline(ss, dc, '|')) continue;
        if (!getline(ss, mota, '|')) continue;
        if (!getline(ss, vd, '|')) continue;
        if (!getline(ss, kd, '|')) continue;
        if (!getline(ss, gio)) continue;

        try {
            double viDo = stod(vd);
            double kinhDo = stod(kd);

            ds.push_back(
                DiaDiem(ma, ten, dc, mota,
                        viDo, kinhDo, gio)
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
        cout << "Khong the ghi file!";
        return;
    }

    file << fixed << setprecision(6);

    for (size_t i = 0; i < ds.size(); i++) {
        file << ds[i].maDiaDiem << "|"
             << ds[i].tenDiaDiem << "|"
             << ds[i].diaChi << "|"
             << ds[i].moTa << "|"
             << ds[i].viDo << "|"
             << ds[i].kinhDo << "|"
             << ds[i].gioMoCua << "\n";
    }

    file.close();
}

// ================= THEM DIA DIEM =================

bool DiaDiem::themDiaDiem(
    vector<DiaDiem>& ds,
    const DiaDiem& dd
) {
    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i].maDiaDiem == dd.maDiaDiem) {
            cout << "\nMa dia diem da ton tai!";
            return false;
        }
    }

    ds.push_back(dd);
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

            ghiFile(ds);

            cout << "\nXoa dia diem thanh cong!";
            return true;
        }
    }

    cout << "\nKhong tim thay dia diem!";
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

    for (size_t i = 0; i < ds.size(); i++) {
        cout << "\nDia diem thu " << i + 1;
        ds[i].hienThi();
    }
}
