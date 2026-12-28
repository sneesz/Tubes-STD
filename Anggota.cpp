#include "Anggota.h"

void createListAnggota(ListAnggota &L) {
    L.first = nullptr;
}

adrAnggota alokasiAnggota(InfoAnggota data) {
    adrAnggota p = new ElmAnggota;
    p->info = data;
    p->next = nullptr;
    return p;
}

void insertLastAnggota(ListAnggota &L, adrAnggota p) {
    if (L.first == nullptr) {
        L.first = p;
    } else {
        adrAnggota bantu = L.first;
        while (bantu->next != nullptr) {
            bantu = bantu->next;
        }
        bantu->next = p;
    }
}

void deleteFirstAnggota(ListAnggota &L, adrAnggota &p) {
    p = nullptr;
    if (L.first != nullptr) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

void deleteLastAnggota(ListAnggota &L, adrAnggota &p) {
    p = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            deleteFirstAnggota(L, p);
        } else {
            adrAnggota bantu = L.first;
            while (bantu->next->next != nullptr) {
                bantu = bantu->next;
            }
            p = bantu->next;
            bantu->next = nullptr;
        }
    }
}

void deleteAfterAnggota(ListAnggota &L, adrAnggota prec, adrAnggota &p) {
    p = nullptr;
    if (L.first != nullptr && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrAnggota findAnggota(ListAnggota L, string id) {
    adrAnggota p = L.first;
    while (p != nullptr && p->info.id != id) {
        p = p->next;
    }
    return p;
}

void hapusAnggota(ListAnggota &L, string id, adrAnggota &p) {
    p = nullptr;
    if (L.first != nullptr) {
        if (L.first->info.id == id) {
            deleteFirstAnggota(L, p);
        } else {
            adrAnggota prec = L.first;
            while (prec->next != nullptr && prec->next->info.id != id) {
                prec = prec->next;
            }
            if (prec->next != nullptr) {
                if (prec->next->next == nullptr) {
                    deleteLastAnggota(L, p);
                } else {
                    deleteAfterAnggota(L, prec, p);
                }
            }
        }
    }
}

void tampilAnggota(ListAnggota L) {
    adrAnggota p = L.first;
    if (p == nullptr) {
        cout << "(Belum ada anggota)" << endl;
    }
    while (p != nullptr) {
        cout << p->info.id << " | " << p->info.nama << " | " << p->info.jenis
             << " | batas pinjam: " << batasPinjam(p->info.jenis) << endl;
        p = p->next;
    }
}

int batasPinjam(string jenis) {
    int batas = 3;
    if (jenis == "Dosen") {
        batas = 5;
    }
    return batas;
}
