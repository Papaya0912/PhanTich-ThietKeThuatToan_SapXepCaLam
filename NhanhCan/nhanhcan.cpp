#include <iostream>
#include <algorithm>

using namespace std;

const int SO_NGAY_TRONG_TUAN = 7;
const int SO_NHAN_VIEN = 8;
const int SO_CA_CAN_LAM = 4;
const int BA_CA = 3;
const int BON_CA = 4;
const int SO_NHAN_VIEN_TRONG_CA = 8;

// Danh sách nhân viên
char nhanVien[SO_NHAN_VIEN] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};

// Bảng đăng ký ca làm (1: có thể làm, 0: không thể làm)
int bangDangKyCaLam[SO_NHAN_VIEN][SO_NGAY_TRONG_TUAN] = {
    {0, 0, 1, 1, 1, 1, 1},
    {0, 1, 1, 0, 1, 1, 1},
    {1, 1, 1, 1, 0, 0, 1},
    {0, 1, 1, 0, 1, 1, 0},
    {1, 0, 1, 0, 1, 1, 1},
    {1, 1, 1, 0, 1, 1, 1},
    {1, 1, 0, 1, 1, 1, 0},
    {0, 1, 0, 1, 1, 1, 1}
    
};

// Lịch làm việc cuối cùng
char lichLamViec[SO_NGAY_TRONG_TUAN][SO_CA_CAN_LAM];

int demSoCa[SO_NHAN_VIEN] = {0};
bool timDuocGiaiPhap = false;

// Kiểm tra ràng buộc của số ca làm việc
bool kiemTraLichTrinh() {
    int dem3Ca = 0, dem4Ca = 0;
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        if (demSoCa[i] == BA_CA) dem3Ca++;
        else if (demSoCa[i] == BON_CA) dem4Ca++;
        else return false;
    }
    return dem3Ca == 4 && dem4Ca == 4;
}

// Nhánh cận: Kiểm tra xem có còn cơ hội đạt số ca hợp lệ không
bool lichConSoCaHopLe(int day) {
    int soNgayConLai = SO_NGAY_TRONG_TUAN - day;
    int can3Ca = 0, can4Ca = 0;
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        if (demSoCa[i] < BA_CA) can3Ca++;
        else if (demSoCa[i] < BON_CA) can4Ca++;
    }
    return (can3Ca + can4Ca) <= soNgayConLai * SO_CA_CAN_LAM;
}

// Sinh tổ hợp nhân viên cho một ca
void sinhToHop(int day) {
    if (day == SO_NGAY_TRONG_TUAN) {
        if (kiemTraLichTrinh()) {
            timDuocGiaiPhap = true;
            cout << "Lịch làm hợp lệ được tìm thấy:\n";
            for (int d = 0; d < SO_NGAY_TRONG_TUAN; d++) {
                cout << "Ngày " << d + 1 << ": ";
                for (int i = 0; i < SO_CA_CAN_LAM; i++) {
                    cout << lichLamViec[d][i] << " ";
                }
                cout << endl;
            }
        }
        return;
    }

    char nhanVienDuTinh[SO_NHAN_VIEN_TRONG_CA];
    int soNhanVien = 0;
    
    // Tổng hợp các nhân viên có thể làm trong ca
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        if (bangDangKyCaLam[i][day] == 1) {
            nhanVienDuTinh[soNhanVien++] = nhanVien[i];
        }
    }

    // Tạo mảng chọn nhân viên từ các tổ hợp
    bool chonNhanVien[SO_NHAN_VIEN_TRONG_CA] = {false};
    for (int i = 0; i < SO_CA_CAN_LAM; i++) {
        chonNhanVien[i] = true;
    }

    do {
        int viTriCa = 0;
        char caHienTai[SO_CA_CAN_LAM];
        
        // Create current shift combination
        for (int i = 0; i < soNhanVien; i++) {
            if (chonNhanVien[i]) {
                caHienTai[viTriCa++] = nhanVienDuTinh[i];
            }
        }

        // Update shift counts
        for (int i = 0; i < SO_CA_CAN_LAM; i++) {
            demSoCa[caHienTai[i] - 'A']++;
        }

        if (lichConSoCaHopLe(day)) {
            // Copy current shift to schedule
            for (int i = 0; i < SO_CA_CAN_LAM; i++) {
                lichLamViec[day][i] = caHienTai[i];
            }
            sinhToHop(day + 1);
        }

        // Backtrack
        for (int i = 0; i < SO_CA_CAN_LAM; i++) {
            demSoCa[caHienTai[i] - 'A']--;
        }

        if (timDuocGiaiPhap) return;
    } while (prev_permutation(chonNhanVien, chonNhanVien + soNhanVien));
}

int main() {
    sinhToHop(0);
    if (!timDuocGiaiPhap) {
        cout << "Không tìm thấy lịch làm hợp lệ.\n";
    }
    return 0;
}