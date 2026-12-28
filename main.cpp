#include <iostream>
#include <string>
#include "Relasi.h"
#include "BST.h"
using namespace std;

int bacaAngka() {
    int angka;
    cin >> angka;
    return angka;
}

Tanggal bacaTanggalHariIni() {
    Tanggal tgl;
    do {
        cout << "Masukkan tanggal hari ini (hari bulan tahun, contoh 13 12 2026): ";
        tgl.hari = bacaAngka();
        tgl.bulan = bacaAngka();
        tgl.tahun = bacaAngka();
        if (!validTanggal(tgl)) {
            cout << "Tanggal tidak valid." << endl;
        }
    } while (!validTanggal(tgl));
    return tgl;
}

Tanggal buatTanggal(int hari, int bulan, int tahun) {
    Tanggal tgl;
    tgl.hari = hari;
    tgl.bulan = bulan;
    tgl.tahun = tahun;
    return tgl;
}

void tambahAnggotaContoh(ListAnggota &LA, string id, string nama, string jenis) {
    InfoAnggota data;
    data.id = id;
    data.nama = nama;
    data.jenis = jenis;
    insertLastAnggota(LA, alokasiAnggota(data));
}

adrBuku tambahBukuContoh(ListBuku &LB, BinTree &katalog, string kode, string judul, string penulis, int jumlah) {
    InfoBuku data;
    InfoKatalog node;
    adrBuku p;
    data.kode = kode;
    data.judul = judul;
    data.penulis = penulis;
    data.jumlah = jumlah;
    data.tersedia = jumlah;
    data.frekuensi = 0;
    p = alokasiBuku(data);
    insertFirstBuku(LB, p);
    node.kode = kode;
    node.buku = p;
    insertBST(node, katalog);
    return p;
}

void isiDataContoh(ListAnggota &LA, ListBuku &LB, ListRelasi &LR, BinTree &katalog, int lamaPinjam, int dendaPerHari) {
    int denda;
    adrBuku b1, b2;

    tambahAnggotaContoh(LA, "A01", "Alya", "Mahasiswa");
    tambahAnggotaContoh(LA, "A02", "Nae", "Mahasiswa");
    tambahAnggotaContoh(LA, "A03", "Angga", "Dosen");

    b1 = tambahBukuContoh(LB, katalog, "B101", "Struktur Data Lanjut", "Intan", 3);
    b2 = tambahBukuContoh(LB, katalog, "B102", "Basis Data Terdistribusi", "Alex", 2);
    tambahBukuContoh(LB, katalog, "B103", "Rekayasa Perangkat Lunak", "Intan", 1);

    prosesPinjamRelasi(LR, findAnggota(LA, "A01"), b1, buatTanggal(1, 12, 2026), lamaPinjam);
    prosesPinjamRelasi(LR, findAnggota(LA, "A02"), b2, buatTanggal(11, 12, 2026), lamaPinjam);
    prosesPinjamRelasi(LR, findAnggota(LA, "A03"), b1, buatTanggal(10, 11, 2026), lamaPinjam);
    prosesKembaliRelasi(LR, findAnggota(LA, "A03"), b1, buatTanggal(15, 11, 2026), dendaPerHari, denda);
}

void tampilMenu(Tanggal hariIni) {
    cout << endl;
    cout << "=========================================" << endl;
    cout << "      PERPUSTAKAAN DIGITAL (MLL-02)" << endl;
    cout << "      Tanggal : ";
    tampilTanggal(hariIni);
    cout << endl;
    cout << "=========================================" << endl;
    cout << "1. Tambah anggota" << endl;
    cout << "2. Tambah buku" << endl;
    cout << "3. Tampil anggota & buku dipinjam" << endl;
    cout << "4. Tampil katalog buku (BST)" << endl;
    cout << "5. Cari buku & peminjamnya" << endl;
    cout << "6. Pinjam buku" << endl;
    cout << "7. Kembalikan buku & hitung denda" << endl;
    cout << "8. Tampil anggota pinjaman terlambat" << endl;
    cout << "9. Tampil buku paling sering dipinjam" << endl;
    cout << "10. Hapus anggota" << endl;
    cout << "11. Perpanjang masa pinjam (maks. 1x)" << endl;
    cout << "12. Rekomendasi buku (penulis sama)" << endl;
    cout << "0. Keluar" << endl;
    cout << "-----------------------------------------" << endl;
    cout << "Pilih menu: ";
}

void menuTambahAnggota(ListAnggota &LA) {
    InfoAnggota data;
    int jenis;
    cout << "ID anggota : ";
    cin >> data.id;
    if (findAnggota(LA, data.id) != nullptr) {
        cout << "ID anggota sudah dipakai." << endl;
    } else {
        cout << "Nama (satu kata, spasi pakai _) : ";
        cin >> data.nama;
        cout << "Jenis (1=Mahasiswa, 2=Dosen) : ";
        jenis = bacaAngka();
        while (jenis != 1 && jenis != 2) {
            cout << "Pilih 1 atau 2 : ";
            jenis = bacaAngka();
        }
        if (jenis == 1) {
            data.jenis = "Mahasiswa";
        } else {
            data.jenis = "Dosen";
        }
        insertLastAnggota(LA, alokasiAnggota(data));
        cout << "Anggota berhasil ditambahkan." << endl;
    }
}

void menuTambahBuku(ListBuku &LB, BinTree &katalog) {
    InfoBuku data;
    cout << "Kode buku : ";
    cin >> data.kode;
    if (findNode(data.kode, katalog) != nullptr) {
        cout << "Kode buku sudah ada di katalog." << endl;
    } else {
        cout << "Judul (satu kata, spasi pakai _)   : ";
        cin >> data.judul;
        cout << "Penulis (satu kata, spasi pakai _) : ";
        cin >> data.penulis;
        cout << "Jumlah eksemplar : ";
        data.jumlah = bacaAngka();
        while (data.jumlah < 1) {
            cout << "Jumlah minimal 1 : ";
            data.jumlah = bacaAngka();
        }
        data.tersedia = data.jumlah;
        data.frekuensi = 0;

        adrBuku p = alokasiBuku(data);
        insertFirstBuku(LB, p);
        InfoKatalog node;
        node.kode = data.kode;
        node.buku = p;
        insertBST(node, katalog);
        cout << "Buku berhasil ditambahkan." << endl;
    }
}

void menuTampilAnggota(ListAnggota LA, ListRelasi LR) {
    adrAnggota p = LA.first;
    if (p == nullptr) {
        cout << "(Belum ada anggota)" << endl;
    }
    while (p != nullptr) {
        cout << p->info.id << " | " << p->info.nama << " | " << p->info.jenis
             << " | batas pinjam: " << batasPinjam(p->info.jenis) << endl;
        tampilBukuAnggota(LR, p);
        p = p->next;
    }
}

void menuCariBuku(BinTree katalog, ListRelasi LR) {
    string kode;
    cout << "Kode buku : ";
    cin >> kode;
    Address nodeBuku = findNode(kode, katalog);
    if (nodeBuku == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
    } else {
        adrBuku buku = nodeBuku->info.buku;
        cout << buku->info.kode << " | " << buku->info.judul << " | " << buku->info.penulis
             << " | tersedia " << buku->info.tersedia << "/" << buku->info.jumlah << endl;
        cout << "  Sedang dipinjam oleh:" << endl;
        tampilPeminjamBuku(LR, buku);
    }
}

void menuPinjam(ListAnggota LA, BinTree katalog, ListRelasi &LR, Tanggal hariIni, int lamaPinjam) {
    string idAnggota, kodeBuku;
    cout << "ID anggota : ";
    cin >> idAnggota;
    cout << "Kode buku  : ";
    cin >> kodeBuku;
    adrAnggota agt = findAnggota(LA, idAnggota);
    Address nodeBuku = findNode(kodeBuku, katalog);
    if (agt == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
    } else if (nodeBuku == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
    } else {
        int status = prosesPinjamRelasi(LR, agt, nodeBuku->info.buku, hariIni, lamaPinjam);
        if (status == 0) {
            cout << "Peminjaman berhasil. Batas kembali: ";
            tampilTanggal(tambahHari(hariIni, lamaPinjam));
            cout << endl;
        } else if (status == 1) {
            cout << "Gagal: eksemplar buku sedang habis." << endl;
        } else if (status == 2) {
            cout << "Gagal: batas pinjam anggota sudah penuh." << endl;
        } else {
            cout << "Gagal: anggota ini sedang meminjam buku yang sama." << endl;
        }
    }
}

void menuKembali(ListAnggota LA, BinTree katalog, ListRelasi &LR, Tanggal hariIni, int dendaPerHari) {
    string idAnggota, kodeBuku;
    int denda;
    cout << "ID anggota : ";
    cin >> idAnggota;
    cout << "Kode buku  : ";
    cin >> kodeBuku;
    adrAnggota agt = findAnggota(LA, idAnggota);
    Address nodeBuku = findNode(kodeBuku, katalog);
    if (agt == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
    } else if (nodeBuku == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
    } else {
        int status = prosesKembaliRelasi(LR, agt, nodeBuku->info.buku, hariIni, dendaPerHari, denda);
        if (status == 0) {
            cout << "Buku berhasil dikembalikan." << endl;
            if (denda > 0) {
                cout << "Terlambat, denda: Rp" << denda << endl;
            } else {
                cout << "Tepat waktu, tidak ada denda." << endl;
            }
        } else {
            cout << "Gagal: anggota ini tidak sedang meminjam buku tersebut." << endl;
        }
    }
}

void menuPerpanjang(ListAnggota LA, BinTree katalog, ListRelasi &LR, Tanggal hariIni, int lamaPerpanjang) {
    string idAnggota, kodeBuku;
    cout << "ID anggota : ";
    cin >> idAnggota;
    cout << "Kode buku  : ";
    cin >> kodeBuku;
    adrAnggota agt = findAnggota(LA, idAnggota);
    Address nodeBuku = findNode(kodeBuku, katalog);
    if (agt == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
    } else if (nodeBuku == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
    } else {
        int status = prosesPerpanjangRelasi(LR, agt, nodeBuku->info.buku, hariIni, lamaPerpanjang);
        if (status == 0) {
            cout << "Perpanjangan berhasil (+" << lamaPerpanjang << " hari)." << endl;
        } else if (status == 1) {
            cout << "Gagal: anggota ini tidak sedang meminjam buku tersebut." << endl;
        } else if (status == 2) {
            cout << "Gagal: pinjaman sudah pernah diperpanjang (maksimal satu kali)." << endl;
        } else {
            cout << "Gagal: pinjaman sudah terlambat, tidak bisa diperpanjang." << endl;
        }
    }
}

void menuRekomendasi(ListBuku LB, BinTree katalog) {
    string kode;
    cout << "Kode buku : ";
    cin >> kode;
    Address nodeBuku = findNode(kode, katalog);
    if (nodeBuku == nullptr) {
        cout << "Buku tidak ditemukan." << endl;
    } else {
        tampilRekomendasi(LB, nodeBuku->info.buku);
    }
}

void menuHapusAnggota(ListAnggota &LA, ListRelasi &LR) {
    string id;
    cout << "ID anggota yang dihapus : ";
    cin >> id;
    adrAnggota agt = findAnggota(LA, id);
    if (agt == nullptr) {
        cout << "Anggota tidak ditemukan." << endl;
    } else {
        adrAnggota p;
        hapusRelasiAnggota(LR, agt);
        hapusAnggota(LA, id, p);
        delete p;
        cout << "Anggota dan data peminjamannya berhasil dihapus." << endl;
    }
}

void bersihkanSemua(ListAnggota &LA, ListBuku &LB, ListRelasi &LR, BinTree &katalog) {
    adrRelasi relasi;
    adrAnggota anggota;
    adrBuku buku;
    while (LR.first != nullptr) {
        deleteFirstRelasi(LR, relasi);
        delete relasi;
    }
    while (LA.first != nullptr) {
        deleteFirstAnggota(LA, anggota);
        delete anggota;
    }
    while (LB.first != nullptr) {
        deleteFirstBuku(LB, buku);
        delete buku;
    }
    hapusPohon(katalog);
}

int main() {
    ListAnggota LA;
    ListBuku LB;
    ListRelasi LR;
    BinTree katalog;
    createListAnggota(LA);
    createListBuku(LB);
    createListRelasi(LR);
    createBST(katalog);

    const int lamaPinjam = 7;
    const int dendaPerHari = 1000;
    const int lamaPerpanjang = 7;

    isiDataContoh(LA, LB, LR, katalog, lamaPinjam, dendaPerHari);
    Tanggal hariIni = bacaTanggalHariIni();

    int pilihan = -1;
    while (pilihan != 0) {
        tampilMenu(hariIni);
        pilihan = bacaAngka();

        if (pilihan == 1) {
            menuTambahAnggota(LA);
        } else if (pilihan == 2) {
            menuTambahBuku(LB, katalog);
        } else if (pilihan == 3) {
            menuTampilAnggota(LA, LR);
        } else if (pilihan == 4) {
            if (katalog == nullptr) {
                cout << "(Belum ada buku)" << endl;
            } else {
                inOrder(katalog);
            }
        } else if (pilihan == 5) {
            menuCariBuku(katalog, LR);
        } else if (pilihan == 6) {
            menuPinjam(LA, katalog, LR, hariIni, lamaPinjam);
        } else if (pilihan == 7) {
            menuKembali(LA, katalog, LR, hariIni, dendaPerHari);
        } else if (pilihan == 8) {
            tampilAnggotaTerlambat(LA, LR, hariIni, dendaPerHari);
        } else if (pilihan == 9) {
            tampilPalingSering(LB);
        } else if (pilihan == 10) {
            menuHapusAnggota(LA, LR);
        } else if (pilihan == 11) {
            menuPerpanjang(LA, katalog, LR, hariIni, lamaPerpanjang);
        } else if (pilihan == 12) {
            menuRekomendasi(LB, katalog);
        } else if (pilihan == 0) {
            cout << "Keluar dari program." << endl;
        } else {
            cout << "Menu tidak ada." << endl;
        }
    }

    bersihkanSemua(LA, LB, LR, katalog);
    return 0;
}
