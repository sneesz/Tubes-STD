#include "Tanggal.h"

bool tahunKabisat(int tahun) {
    return (tahun % 400 == 0) || (tahun % 4 == 0 && tahun % 100 != 0);
}

int jumlahHariBulan(int bulan, int tahun) {
    int hari = 31;
    if (bulan == 4 || bulan == 6 || bulan == 9 || bulan == 11) {
        hari = 30;
    } else if (bulan == 2) {
        if (tahunKabisat(tahun)) {
            hari = 29;
        } else {
            hari = 28;
        }
    }
    return hari;
}

bool validTanggal(Tanggal tgl) {
    return (tgl.tahun >= 1 && tgl.tahun <= 9999 && tgl.bulan >= 1 && tgl.bulan <= 12 &&
            tgl.hari >= 1 && tgl.hari <= jumlahHariBulan(tgl.bulan, tgl.tahun));
}

Tanggal tambahHari(Tanggal tgl, int jmlHari) {
    int i = 0;
    while (i < jmlHari) {
        tgl.hari = tgl.hari + 1;
        if (tgl.hari > jumlahHariBulan(tgl.bulan, tgl.tahun)) {
            tgl.hari = 1;
            tgl.bulan = tgl.bulan + 1;
            if (tgl.bulan > 12) {
                tgl.bulan = 1;
                tgl.tahun = tgl.tahun + 1;
            }
        }
        i = i + 1;
    }
    return tgl;
}

int hitungHari(Tanggal tgl) {
    int total = tgl.hari;
    for (int tahunKe = 1; tahunKe < tgl.tahun; tahunKe++) {
        if (tahunKabisat(tahunKe)) {
            total = total + 366;
        } else {
            total = total + 365;
        }
    }
    for (int bulanKe = 1; bulanKe < tgl.bulan; bulanKe++) {
        total = total + jumlahHariBulan(bulanKe, tgl.tahun);
    }
    return total;
}

int selisihHari(Tanggal tgl1, Tanggal tgl2) {
    return hitungHari(tgl1) - hitungHari(tgl2);
}

void tampilTanggal(Tanggal tgl) {
    if (tgl.hari < 10) cout << "0";
    cout << tgl.hari << "-";
    if (tgl.bulan < 10) cout << "0";
    cout << tgl.bulan << "-" << tgl.tahun;
}
