#ifndef TANGGAL_H
#define TANGGAL_H

#include <iostream>
using namespace std;

struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

bool tahunKabisat(int tahun);
int jumlahHariBulan(int bulan, int tahun);
bool validTanggal(Tanggal tgl);
Tanggal tambahHari(Tanggal tgl, int jmlHari);
int hitungHari(Tanggal tgl);
int selisihHari(Tanggal tgl1, Tanggal tgl2);
void tampilTanggal(Tanggal tgl);

#endif
