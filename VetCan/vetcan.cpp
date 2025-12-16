#include <iostream>
#include <algorithm>

using namespace std;

const int SO_NGAY_TRONG_TUAN = 7;
const int SO_NHAN_VIEN = 8;
const int SO_CA_CAN_LAM = 4;
const int BA_CA = 3;
const int BON_CA = 4;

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

// Kiểm tra xem một tổ hợp có thể được chọn làm ca làm việc cho một ngày không
bool kiemTraCaHopLe(char shift[], int size, int day) {
    for (int i = 0; i < size; i++) {
        int idx = shift[i] - 'A';
        if (bangDangKyCaLam[idx][day] == 0) {
            return false;
        }
    }
    return true;
}

// Đếm số ca đã làm của mỗi nhân viên
void soCaDaLam(int demSoCa[]) {
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        demSoCa[i] = 0;
    }
    
    for (int d = 0; d < SO_NGAY_TRONG_TUAN; d++) {
        for (int s = 0; s < SO_CA_CAN_LAM; s++) {
            if (lichLamViec[d][s] != '\0') {
                demSoCa[lichLamViec[d][s] - 'A']++;
            }
        }
    }
}

// Kiểm tra xem lịch trình có đúng yêu cầu không
bool kiemTraLichTrinh() {
    int demSoCa[SO_NHAN_VIEN] = {0};
    soCaDaLam(demSoCa);
    
    int dem3Ca = 0, dem4Ca = 0;
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        if (demSoCa[i] == BA_CA) dem3Ca++;
        else if (demSoCa[i] == BON_CA) dem4Ca++;
        else return false;
    }
    
    return dem3Ca == 4 && dem4Ca == 4;
}

// Sinh tất cả các tổ hợp ca làm và thử lập lịch
bool taoLichLamViec(int ngay) {
    if (ngay == SO_NGAY_TRONG_TUAN) {
        return kiemTraLichTrinh();
    }

    char nhanVienLamDuoc[SO_NHAN_VIEN];
    int soNhanVienLamDuoc = 0;
    
    // Tìm những nhân viên có thể làm việc trong ngày
    for (int i = 0; i < SO_NHAN_VIEN; i++) {
        if (bangDangKyCaLam[i][ngay] == 1) {
            nhanVienLamDuoc[soNhanVienLamDuoc++] = nhanVien[i];
        }
    }

    bool chonNhanVien[SO_NHAN_VIEN] = {false};
    for (int i = 0; i < SO_CA_CAN_LAM; i++) {
        chonNhanVien[i] = true;
    }

    do {
        char caHienTai[SO_CA_CAN_LAM];
        int viTriCa = 0;
        for (int i = 0; i < soNhanVienLamDuoc; i++) {
            if (chonNhanVien[i]) {
                caHienTai[viTriCa++] = nhanVienLamDuoc[i];
            }
        }

        if (kiemTraCaHopLe(caHienTai, SO_CA_CAN_LAM, ngay)) {
            for (int i = 0; i < SO_CA_CAN_LAM; i++) {
                lichLamViec[ngay][i] = caHienTai[i];
            }
            if (taoLichLamViec(ngay + 1)) {
                return true;
            }
        }
    } while (prev_permutation(chonNhanVien, chonNhanVien + soNhanVienLamDuoc));

    return false;
}

int main() {
    // Khởi tạo lịch làm việc rỗng
    for (int i = 0; i < SO_NGAY_TRONG_TUAN; i++) {
        for (int j = 0; j < SO_CA_CAN_LAM; j++) {
            lichLamViec[i][j] = '\0';
        }
    }

    if (taoLichLamViec(0)) {
        cout << "Lịch làm hợp lệ được tìm thấy:\n";
        for (int d = 0; d < SO_NGAY_TRONG_TUAN; d++) {
            cout << "Ngày " << d + 1 << ": ";
            for (int s = 0; s < SO_CA_CAN_LAM; s++) {
                cout << lichLamViec[d][s] << " ";
            }
            cout << endl;
        }
    } else {
        cout << "Không tìm thấy lịch làm hợp lệ.\n";
    }
    return 0;
}