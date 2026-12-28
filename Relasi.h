#ifndef RELASI_H
#define RELASI_H

#include <iostream>
#include <string>
#include "Tanggal.h"
#include "Anggota.h"
#include "Buku.h"
using namespace std;

struct InfoRelasi {
    adrAnggota anggota;
    adrBuku buku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool sudahPerpanjang;
};

typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    InfoRelasi info;
    adrRelasi next;
};

struct ListRelasi {
    adrRelasi first;
};

void createListRelasi(ListRelasi &L);
adrRelasi alokasiRelasi(InfoRelasi data);
void insertFirstRelasi(ListRelasi &L, adrRelasi p);
void deleteFirstRelasi(ListRelasi &L, adrRelasi &p);
void deleteAfterRelasi(ListRelasi &L, adrRelasi prec, adrRelasi &p);
adrRelasi findRelasi(ListRelasi L, adrAnggota agt, adrBuku bk);
int hitungRelasiAnggota(ListRelasi L, adrAnggota agt);
bool adaTerlambat(ListRelasi L, adrAnggota agt, Tanggal hariIni);
void hapusRelasi(ListRelasi &L, adrRelasi target);
void hapusRelasiAnggota(ListRelasi &L, adrAnggota agt);
void hapusRelasiBuku(ListRelasi &L, adrBuku bk);
void tampilBukuAnggota(ListRelasi L, adrAnggota agt);
void tampilPeminjamBuku(ListRelasi L, adrBuku bk);
int prosesPinjamRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int lamaPinjam);
int prosesKembaliRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int dendaPerHari, int &totalDenda);
int prosesPerpanjangRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int lamaPerpanjang);
void tampilAnggotaTerlambat(ListAnggota LA, ListRelasi L, Tanggal hariIni, int dendaPerHari);

#endif
