#ifndef ANGGOTA_H
#define ANGGOTA_H

#include <iostream>
#include <string>
using namespace std;

struct InfoAnggota {
    string id;
    string nama;
    string jenis;
};

typedef struct ElmAnggota *adrAnggota;
struct ElmAnggota {
    InfoAnggota info;
    adrAnggota next;
};

struct ListAnggota {
    adrAnggota first;
};

void createListAnggota(ListAnggota &L);
adrAnggota alokasiAnggota(InfoAnggota data);
void insertLastAnggota(ListAnggota &L, adrAnggota p);
void deleteFirstAnggota(ListAnggota &L, adrAnggota &p);
void deleteLastAnggota(ListAnggota &L, adrAnggota &p);
void deleteAfterAnggota(ListAnggota &L, adrAnggota prec, adrAnggota &p);
adrAnggota findAnggota(ListAnggota L, string id);
void hapusAnggota(ListAnggota &L, string id, adrAnggota &p);
void tampilAnggota(ListAnggota L);
int batasPinjam(string jenis);

#endif
