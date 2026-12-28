#ifndef BUKU_H
#define BUKU_H

#include <iostream>
#include <string>
using namespace std;

struct InfoBuku {
    string kode;
    string judul;
    string penulis;
    int jumlah;
    int tersedia;
    int frekuensi;
};

typedef struct ElmBuku *adrBuku;
struct ElmBuku {
    InfoBuku info;
    adrBuku next;
};

struct ListBuku {
    adrBuku first;
};

void createListBuku(ListBuku &L);
adrBuku alokasiBuku(InfoBuku data);
void insertFirstBuku(ListBuku &L, adrBuku p);
void deleteFirstBuku(ListBuku &L, adrBuku &p);
void deleteLastBuku(ListBuku &L, adrBuku &p);
void deleteAfterBuku(ListBuku &L, adrBuku prec, adrBuku &p);
adrBuku findBuku(ListBuku L, string kode);
void hapusBuku(ListBuku &L, string kode, adrBuku &p);
void tampilBuku(ListBuku L);
void tampilPalingSering(ListBuku L);
void tampilRekomendasi(ListBuku L, adrBuku bk);

#endif
