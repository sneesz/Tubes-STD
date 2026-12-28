#include "Buku.h"

void createListBuku(ListBuku &L) {
    L.first = nullptr;
}

adrBuku alokasiBuku(InfoBuku data) {
    adrBuku p = new ElmBuku;
    p->info = data;
    p->next = nullptr;
    return p;
}

void insertFirstBuku(ListBuku &L, adrBuku p) {
    p->next = L.first;
    L.first = p;
}

void deleteFirstBuku(ListBuku &L, adrBuku &p) {
    p = nullptr;
    if (L.first != nullptr) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

void deleteLastBuku(ListBuku &L, adrBuku &p) {
    p = nullptr;
    if (L.first != nullptr) {
        if (L.first->next == nullptr) {
            deleteFirstBuku(L, p);
        } else {
            adrBuku bantu = L.first;
            while (bantu->next->next != nullptr) {
                bantu = bantu->next;
            }
            p = bantu->next;
            bantu->next = nullptr;
        }
    }
}

void deleteAfterBuku(ListBuku &L, adrBuku prec, adrBuku &p) {
    p = nullptr;
    if (L.first != nullptr && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrBuku findBuku(ListBuku L, string kode) {
    adrBuku p = L.first;
    while (p != nullptr && p->info.kode != kode) {
        p = p->next;
    }
    return p;
}

void hapusBuku(ListBuku &L, string kode, adrBuku &p) {
    p = nullptr;
    if (L.first != nullptr) {
        if (L.first->info.kode == kode) {
            deleteFirstBuku(L, p);
        } else {
            adrBuku prec = L.first;
            while (prec->next != nullptr && prec->next->info.kode != kode) {
                prec = prec->next;
            }
            if (prec->next != nullptr) {
                if (prec->next->next == nullptr) {
                    deleteLastBuku(L, p);
                } else {
                    deleteAfterBuku(L, prec, p);
                }
            }
        }
    }
}

void tampilBuku(ListBuku L) {
    adrBuku p = L.first;
    if (p == nullptr) {
        cout << "(Belum ada buku)" << endl;
    }
    while (p != nullptr) {
        cout << p->info.kode << " | " << p->info.judul << " | " << p->info.penulis
             << " | tersedia " << p->info.tersedia << "/" << p->info.jumlah << endl;
        p = p->next;
    }
}

void tampilPalingSering(ListBuku L) {
    int nilaiMax = 0;
    adrBuku bk = L.first;

    while (bk != nullptr) {
        if (bk->info.frekuensi > nilaiMax) {
            nilaiMax = bk->info.frekuensi;
        }
        bk = bk->next;
    }

    if (nilaiMax == 0) {
        cout << "(Belum ada buku yang pernah dipinjam)" << endl;
    } else {
        bk = L.first;
        while (bk != nullptr) {
            if (bk->info.frekuensi == nilaiMax) {
                cout << bk->info.kode << " | " << bk->info.judul << " | " << bk->info.penulis
                     << " | dipinjam " << nilaiMax << " kali" << endl;
            }
            bk = bk->next;
        }
    }
}

void tampilRekomendasi(ListBuku L, adrBuku bk) {
    int jumlah = 0;
    adrBuku p = L.first;
    cout << "Buku lain dari penulis " << bk->info.penulis << ":" << endl;

    while (p != nullptr) {
        if (p->info.penulis == bk->info.penulis && p != bk) {
            jumlah = jumlah + 1;
            cout << "    - " << p->info.kode << " | " << p->info.judul
                 << " | tersedia " << p->info.tersedia << "/" << p->info.jumlah << endl;
        }
        p = p->next;
    }

    if (jumlah == 0) {
        cout << "    (tidak ada buku lain dari penulis ini)" << endl;
    }
}
