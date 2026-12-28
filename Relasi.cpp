#include "Relasi.h"

void createListRelasi(ListRelasi &L) {
    L.first = nullptr;
}

adrRelasi alokasiRelasi(InfoRelasi data) {
    adrRelasi p = new ElmRelasi;
    p->info = data;
    p->next = nullptr;
    return p;
}

void insertFirstRelasi(ListRelasi &L, adrRelasi p) {
    p->next = L.first;
    L.first = p;
}

void deleteFirstRelasi(ListRelasi &L, adrRelasi &p) {
    p = nullptr;
    if (L.first != nullptr) {
        p = L.first;
        L.first = p->next;
        p->next = nullptr;
    }
}

void deleteAfterRelasi(ListRelasi &L, adrRelasi prec, adrRelasi &p) {
    p = nullptr;
    if (L.first != nullptr && prec != nullptr && prec->next != nullptr) {
        p = prec->next;
        prec->next = p->next;
        p->next = nullptr;
    }
}

adrRelasi findRelasi(ListRelasi L, adrAnggota agt, adrBuku bk) {
    adrRelasi p = L.first;
    while (p != nullptr && !(p->info.anggota == agt && p->info.buku == bk)) {
        p = p->next;
    }
    return p;
}

int hitungRelasiAnggota(ListRelasi L, adrAnggota agt) {
    int total = 0;
    adrRelasi p = L.first;
    while (p != nullptr) {
        if (p->info.anggota == agt) {
            total = total + 1;
        }
        p = p->next;
    }
    return total;
}

bool adaTerlambat(ListRelasi L, adrAnggota agt, Tanggal hariIni) {
    bool telat = false;
    adrRelasi p = L.first;
    while (p != nullptr && !telat) {
        if (p->info.anggota == agt && selisihHari(hariIni, p->info.tglKembali) > 0) {
            telat = true;
        }
        p = p->next;
    }
    return telat;
}

void hapusRelasi(ListRelasi &L, adrRelasi target) {
    adrRelasi dibuang = nullptr;
    if (L.first == target) {
        deleteFirstRelasi(L, dibuang);
    } else {
        adrRelasi prec = L.first;
        while (prec != nullptr && prec->next != target) {
            prec = prec->next;
        }
        deleteAfterRelasi(L, prec, dibuang);
    }
    delete dibuang;
}

void hapusRelasiAnggota(ListRelasi &L, adrAnggota agt) {
    adrRelasi p = L.first;
    adrRelasi berikut;
    while (p != nullptr) {
        berikut = p->next;
        if (p->info.anggota == agt) {
            p->info.buku->info.tersedia = p->info.buku->info.tersedia + 1;
            hapusRelasi(L, p);
        }
        p = berikut;
    }
}

void hapusRelasiBuku(ListRelasi &L, adrBuku bk) {
    adrRelasi p = L.first;
    adrRelasi berikut;
    while (p != nullptr) {
        berikut = p->next;
        if (p->info.buku == bk) {
            hapusRelasi(L, p);
        }
        p = berikut;
    }
}

void tampilBukuAnggota(ListRelasi L, adrAnggota agt) {
    adrRelasi p = L.first;
    int jumlahPinjam = 0;
    while (p != nullptr) {
        if (p->info.anggota == agt) {
            jumlahPinjam = jumlahPinjam + 1;
            cout << "    - " << p->info.buku->info.kode << " | " << p->info.buku->info.judul
                 << " | pinjam: ";
            tampilTanggal(p->info.tglPinjam);
            cout << " | kembali paling lambat: ";
            tampilTanggal(p->info.tglKembali);
            if (p->info.sudahPerpanjang) {
                cout << " (diperpanjang)";
            }
            cout << endl;
        }
        p = p->next;
    }
    if (jumlahPinjam == 0) {
        cout << "    (tidak sedang meminjam)" << endl;
    }
}

void tampilPeminjamBuku(ListRelasi L, adrBuku bk) {
    adrRelasi p = L.first;
    int jumlahPeminjam = 0;
    while (p != nullptr) {
        if (p->info.buku == bk) {
            jumlahPeminjam = jumlahPeminjam + 1;
            cout << "    - " << p->info.anggota->info.id << " | " << p->info.anggota->info.nama
                 << " | kembali paling lambat: ";
            tampilTanggal(p->info.tglKembali);
            cout << endl;
        }
        p = p->next;
    }
    if (jumlahPeminjam == 0) {
        cout << "    (tidak sedang dipinjam)" << endl;
    }
}

int prosesPinjamRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int lamaPinjam) {
    int status = 0;
    if (bk->info.tersedia <= 0) {
        status = 1;
    } else if (hitungRelasiAnggota(L, agt) >= batasPinjam(agt->info.jenis)) {
        status = 2;
    } else if (findRelasi(L, agt, bk) != nullptr) {
        status = 3;
    } else {
        InfoRelasi dataPinjam;
        dataPinjam.anggota = agt;
        dataPinjam.buku = bk;
        dataPinjam.tglPinjam = hariIni;
        dataPinjam.tglKembali = tambahHari(hariIni, lamaPinjam);
        dataPinjam.sudahPerpanjang = false;
        insertFirstRelasi(L, alokasiRelasi(dataPinjam));
        bk->info.tersedia = bk->info.tersedia - 1;
        bk->info.frekuensi = bk->info.frekuensi + 1;
        status = 0;
    }
    return status;
}

int prosesKembaliRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int dendaPerHari, int &totalDenda) {
    int status = 0;
    totalDenda = 0;
    adrRelasi rel = findRelasi(L, agt, bk);
    if (rel == nullptr) {
        status = 1;
    } else {
        int hariTelat = selisihHari(hariIni, rel->info.tglKembali);
        if (hariTelat > 0) {
            totalDenda = hariTelat * dendaPerHari;
        }
        hapusRelasi(L, rel);
        bk->info.tersedia = bk->info.tersedia + 1;
        status = 0;
    }
    return status;
}

void tampilAnggotaTerlambat(ListAnggota LA, ListRelasi L, Tanggal hariIni, int dendaPerHari) {
    bool adaData = false;
    adrAnggota agt = LA.first;
    while (agt != nullptr) {
        if (adaTerlambat(L, agt, hariIni)) {
            adaData = true;
            cout << agt->info.id << " | " << agt->info.nama << " | " << agt->info.jenis << endl;
            adrRelasi rel = L.first;
            while (rel != nullptr) {
                if (rel->info.anggota == agt) {
                    int hariTelat = selisihHari(hariIni, rel->info.tglKembali);
                    if (hariTelat > 0) {
                        cout << "    - " << rel->info.buku->info.judul << " | batas kembali ";
                        tampilTanggal(rel->info.tglKembali);
                        cout << " | terlambat " << hariTelat << " hari | denda sementara Rp"
                             << hariTelat * dendaPerHari << endl;
                    }
                }
                rel = rel->next;
            }
        }
        agt = agt->next;
    }
    if (!adaData) {
        cout << "(Tidak ada anggota dengan pinjaman terlambat)" << endl;
    }
}

int prosesPerpanjangRelasi(ListRelasi &L, adrAnggota agt, adrBuku bk, Tanggal hariIni, int lamaPerpanjang) {
    int status = 0;
    adrRelasi rel = findRelasi(L, agt, bk);
    if (rel == nullptr) {
        status = 1;
    } else if (rel->info.sudahPerpanjang) {
        status = 2;
    } else if (selisihHari(hariIni, rel->info.tglKembali) > 0) {
        status = 3;
    } else {
        rel->info.tglKembali = tambahHari(rel->info.tglKembali, lamaPerpanjang);
        rel->info.sudahPerpanjang = true;
        status = 0;
    }
    return status;
}
