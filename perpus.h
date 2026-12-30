#ifndef PERPUS_H_INCLUDED
#define PERPUS_H_INCLUDED
#include <iostream>

using namespace std;

struct infotypeAnggota {
    string idAnggota;
    string nama;
    string masaMembership;
    string nomorTelepon;
    string gmail;
};

struct infotypeBuku {
    string kodeBuku;
    string judul;
    string penulis;
    int stok;
    string genre;
};

struct infotypeRelasi {
    string tanggalPinjam;
    string tanggalKembali;
    string pelanggaran;
    int denda;
};

typedef struct elmAnggota *adrAnggota;
typedef struct elmBuku *adrBuku;
typedef struct elmRelasi *adrRelasi;

struct elmAnggota {
    infotypeAnggota info;
    adrAnggota prev;
    adrAnggota next;
    adrRelasi firstRelasi;
};

struct elmBuku {
    infotypeBuku info;
    adrBuku prev;
    adrBuku next;
};

struct elmRelasi {
    infotypeRelasi info;
    adrBuku toBuku;
    adrRelasi nextRelasi;
};

struct ListAnggota {
    adrAnggota first;
    adrAnggota last;
};

struct ListBuku {
    adrBuku first;
    adrBuku last;
};

void createListAnggota(ListAnggota &L);
// I.S. Sembarang
// F.S. Terbentuk ListAnggota L kosong dengan L.first = NULL dan L.last = NULL

void createListBuku(ListBuku &L);
// I.S. Sembarang
// F.S. Terbentuk ListBuku L kosong dengan L.first = NULL dan L.last = NULL

adrAnggota createElmAnggota(infotypeAnggota data);
// I.S. data anggota terdefinisi
// F.S. Mengembalikan alamat node elmAnggota baru dengan info = data, prev = NULL, next = NULL, dan firstRelasi = NULL

void insertLastAnggota(ListAnggota &L, adrAnggota P);
// I.S. ListAnggota L terdefinisi dan dapat bernilai kosong, P terdefinisi
// F.S. Elemen P ditambahkan sebagai elemen terakhir pada ListAnggota L

adrAnggota searchAnggota(ListAnggota L, string idAnggota);
// I.S. ListAnggota L dan idAnggota terdefinisi
// F.S. Mengembalikan alamat node anggota dengan idAnggota yang sesuai jika ditemukan, atau NULL jika tidak ditemukan

void deleteAnggota(ListAnggota &LA, string idAnggota);
// I.S. ListAnggota LA dan idAnggota terdefinisi
// F.S. Jika anggota ditemukan, seluruh node relasi miliknya dihapus dan stok buku yang masih berstatus dipinjam bertambah 1, lalu node anggota dihapus dari LA


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


adrRelasi createElmRelasi(infotypeRelasi data, adrBuku B);
// I.S. data relasi dan alamat buku B terdefinisi
// F.S. Mengembalikan alamat node elmRelasi baru dengan info = data, toBuku = B, dan nextRelasi = NULL

void insertLastRelasi(adrAnggota P, adrRelasi R);
// I.S. Node anggota P dan node relasi R terdefinisi
// F.S. Elemen R ditambahkan sebagai elemen terakhir pada list relasi milik anggota P

void pinjamBuku(ListAnggota &LA, ListBuku &LB, string idAnggota, string kodeBuku, string tglPinjam, string tglHariIni);
// I.S. ListAnggota LA, ListBuku LB, idAnggota, kodeBuku, tglPinjam, dan tglHariIni terdefinisi
// F.S. Jika anggota ditemukan, masaMembership aktif lebih besar atau sama dengan tglHariIni, dan stok buku lebih dari 0, terbentuk node relasi baru pada anggota tersebut dan stok buku berkurang 1

void kembalikanBuku(ListAnggota &LA, string idAnggota, string kodeBuku, string tglKembali, string pelanggaran, int denda);
// I.S. ListAnggota LA, idAnggota, kodeBuku, tglKembali, pelanggaran, dan denda terdefinisi
// F.S. Struk peminjaman aktif milik anggota tersebut untuk buku terkait diperbarui nilai tanggalKembali, pelanggaran, serta dendanya, dan stok buku bertambah 1

void aturDenda(ListAnggota &LA, string idAnggota, int noRelasi, int kategori);
// I.S. ListAnggota LA, idAnggota, noRelasi, dan kategori terdefinisi
// F.S. Jika anggota dan relasi ditemukan, pelanggaran dan denda pada relasi tersebut diubah sesuai kategori (1: Buku Hilang 100000, 2: Buku Rusak 50000, 3: Telat Mengembalikan 20000)


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


adrBuku createElmBuku(infotypeBuku data);
// I.S. data buku terdefinisi
// F.S. Mengembalikan alamat node elmBuku baru dengan info = data, prev = NULL, dan next = NULL

void insertFirstBuku(ListBuku &L, adrBuku B);
// I.S. ListBuku L terdefinisi dan dapat bernilai kosong, B terdefinisi
// F.S. Elemen B ditambahkan sebagai elemen pertama pada ListBuku L

adrBuku searchBuku(ListBuku L, string kodeBuku);
// I.S. ListBuku L dan kodeBuku terdefinisi
// F.S. Mengembalikan alamat node buku dengan kodeBuku yang sesuai jika ditemukan, atau NULL jika tidak ditemukan

void deleteBuku(ListAnggota &LA, ListBuku &LB, string kodeBuku);
// I.S. ListAnggota LA, ListBuku LB, dan kodeBuku terdefinisi
// F.S. Jika buku ditemukan, seluruh node relasi pada semua anggota yang menunjuk ke buku tersebut dihapus, lalu node buku dihapus dari LB

void showAllBuku(ListBuku LB);
// I.S. ListBuku LB terdefinisi
// F.S. Seluruh data katalog buku beserta sisa stok pada LB ditampilkan ke layar, atau pesan kosong jika LB tidak memiliki elemen

void showAllData(ListAnggota LA);
// I.S. ListAnggota LA terdefinisi
// F.S. Seluruh data anggota beserta rincian struk peminjaman yang terhubung pada masing-masing anggota ditampilkan ke layar
#endif // PERPUS_H_INCLUDED
