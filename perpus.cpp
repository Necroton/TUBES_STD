#include "perpus.h"
#include <iostream>

using namespace std;

void createListAnggota(ListAnggota &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListBuku(ListBuku &L) {
    L.first = nullptr;
    L.last = nullptr;
}

adrAnggota createElmAnggota(infotypeAnggota data) {
    adrAnggota p;

    p = new elmAnggota;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    p->firstRelasi = nullptr;

    return p;
}

void insertLastAnggota(ListAnggota &L, adrAnggota p) {
    if (L.first == nullptr) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

adrAnggota searchAnggota(ListAnggota L, string idAnggota) {
    adrAnggota temp;

    if (L.first == nullptr) {
        return nullptr;
    } else {
        temp = L.first;
        while (temp != nullptr) {
            if (temp->info.idAnggota == idAnggota) {
                return temp;
            }
            temp = temp->next;
        }
    }
    return nullptr;
}

void deleteAnggota(ListAnggota &L, string idAnggota) {
    adrAnggota temp;
    adrRelasi tempR;

    temp = searchAnggota(L, idAnggota);

    if (temp == nullptr) {
        cout << "List kosong atau anggota tidak ditemukan" <<endl;
    } else {
        while (temp->firstRelasi != nullptr) {
            tempR = temp->firstRelasi;

            if ((tempR->toBuku != nullptr) && (tempR->info.tanggalKembali == "")) {
                (tempR->toBuku)->info.stok = (tempR->toBuku)->info.stok + 1;
            }

            temp->firstRelasi = tempR->nextRelasi;
            tempR->nextRelasi = nullptr;
            tempR->toBuku = nullptr;
        }

        if ((temp == L.first) && (temp == L.last)) {
            L.first = nullptr;
            L.last = nullptr;
        } else if (temp == L.first) {
            L.first = temp->next;
            L.first->prev = nullptr;
            temp->next = nullptr;
        } else if (temp == L.last) {
            L.last = temp->prev;
            L.last->next = nullptr;
            temp->prev = nullptr;
        } else {
            (temp->prev)->next = temp->next;
            (temp->next)->prev = temp->prev;
            temp->next = nullptr;
            temp->prev = nullptr;
        }
        cout << "Data anggota berhasil dihapus!" << endl;
    }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

adrRelasi createElmRelasi(infotypeRelasi data, adrBuku B)
{
    adrRelasi R = new elmRelasi;
    R->info = data;
    R->toBuku = B;
    R->nextRelasi = NULL;
    return R;
}

void insertLastRelasi(adrAnggota P, adrRelasi R)
{
    if (P == NULL || R == NULL) {
        return;
    }
    if (P->firstRelasi == NULL) {
        P->firstRelasi = R;
    } else {
        adrRelasi Q = P->firstRelasi;
        while (Q->nextRelasi != NULL) {
            Q = Q->nextRelasi;
        }
        Q->nextRelasi = R;
    }
}

void pinjamBuku(ListAnggota& LA, ListBuku& LB, string idAnggota, string kodeBuku, string tglPinjam, string tglHariIni)
{
    adrAnggota P = searchAnggota(LA, idAnggota);
    adrBuku B = searchBuku(LB, kodeBuku);

    if (P == NULL) {
        cout << "[GAGAL] Anggota " << idAnggota << " tidak ditemukan." << endl;
        return;
    }
    if (B == NULL) {
        cout << "[GAGAL] Buku " << kodeBuku << " tidak ditemukan." << endl;
        return;
    }
    if (P->info.masaMembership < tglHariIni) {
        cout << "[GAGAL] Membership " << P->info.nama << " sudah habis." << endl;
        return;
    }
    if (B->info.stok <= 0) {
        cout << "[GAGAL] Stok buku \"" << B->info.judul << "\" habis." << endl;
        return;
    }

    infotypeRelasi data;
    data.tanggalPinjam = tglPinjam;
    data.tanggalKembali = "";
    data.pelanggaran = "";
    data.denda = 0;

    adrRelasi R = createElmRelasi(data, B);
    insertLastRelasi(P, R);
    B->info.stok--;

    cout << "[BERHASIL] " << P->info.nama << " meminjam \"" << B->info.judul << "\"." << endl;
}

void kembalikanBuku(ListAnggota& LA, string idAnggota, string kodeBuku, string tglKembali, string pelanggaran, int denda)
{
    adrAnggota P = searchAnggota(LA, idAnggota);
    if (P == NULL) {
        cout << "[GAGAL] Anggota " << idAnggota << " tidak ditemukan." << endl;
    } else {
        adrRelasi R = P->firstRelasi;
        bool ketemu = false;

        while (R != NULL && ketemu == false) {
            if (R->toBuku != nullptr && R->toBuku->info.kodeBuku == kodeBuku && R->info.tanggalKembali == "") {
                R->info.tanggalKembali = tglKembali;
                R->info.pelanggaran = pelanggaran;
                R->info.denda = denda;
                R->toBuku->info.stok++;
                cout << "[BERHASIL] " << P->info.nama << " mengembalikan \"" << R->toBuku->info.judul << "\"." << endl;
                ketemu = true;
            } else {
                R = R->nextRelasi;
            }
        }

        if (ketemu == false) {
            cout << "[GAGAL] Tidak ada peminjaman aktif untuk buku " << kodeBuku << " milik " << idAnggota << "." << endl;
        }
    }
}

void aturDenda(ListAnggota &LA, string idAnggota, int noRelasi, int kategori)
{
    adrAnggota P;
    adrRelasi R;
    int i;

    P = searchAnggota(LA, idAnggota);
    if (P == nullptr) {
        cout << "ID anggota tidak ditemukan" << endl;
    } else {
        R = P->firstRelasi;
        i = 1;
        while (R != nullptr && i < noRelasi) {
            R = R->nextRelasi;
            i = i + 1;
        }

        if (noRelasi < 1 || R == nullptr) {
            cout << "Relasi tidak ditemukan" << endl;
        } else {
            if (kategori == 1) {
                R->info.pelanggaran = "Buku Hilang";
                R->info.denda = 100000;
                cout << "Denda berhasil diatur!" << endl;
            } else if (kategori == 2) {
                R->info.pelanggaran = "Buku Rusak";
                R->info.denda = 50000;
                cout << "Denda berhasil diatur!" << endl;
            } else if (kategori == 3) {
                R->info.pelanggaran = "Telat Mengembalikan";
                R->info.denda = 20000;
                cout << "Denda berhasil diatur!" << endl;
            } else {
                cout << "Kategori pelanggaran tidak valid" << endl;
            }
        }
    }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


adrBuku createElmBuku(infotypeBuku data)
{
    adrBuku p;
    p = new elmBuku;
    p->info.genre = data.genre;
    p->info.judul = data.judul;
    p->info.kodeBuku = data.kodeBuku;
    p->info.penulis = data.penulis;
    p->info.stok = data.stok;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void insertFirstBuku(ListBuku& L, adrBuku B)
{
    if (L.first == nullptr && L.last == nullptr){
        L.first = B;
        L.last = B;
    }else{
        B->next = L.first;
        L.first->prev = B;
        L.first = B;
    }
}

adrBuku searchBuku(ListBuku L, string kodeBuku)
{
    adrBuku q;
    q = L.first;
    while (q != nullptr){
        if (q->info.kodeBuku == kodeBuku){
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

void deleteBuku(ListAnggota& LA, ListBuku& LB, string kodeBuku)
{
    adrBuku T;
    adrAnggota p;
    adrRelasi r,prevR,delR;

    T = searchBuku(LB, kodeBuku);
    p = LA.first;

    if (T == nullptr){
        cout << "Buku tidak ketemu";
    } else {
        while (p != nullptr){
            r = p->firstRelasi;
            prevR = nullptr;

            while(r != nullptr){
                if (r->toBuku == T){
                    delR = r;
                    if (prevR == nullptr){
                        p->firstRelasi = r->nextRelasi;
                        r = p->firstRelasi;
                    }else{
                        prevR->nextRelasi = r->nextRelasi;
                        r = prevR->nextRelasi;
                    }
                    delR->nextRelasi = nullptr;
                    delR->toBuku = nullptr;
                }else{
                    prevR = r;
                    r = r->nextRelasi;
                }
            }
            p = p->next;
        }

        if (LB.first == LB.last){
            LB.first = nullptr;
            LB.last = nullptr;
        }else if (T == LB.first){
            LB.first = T->next;
            LB.first->prev = nullptr;
            T->next = nullptr;
        }else if (T == LB.last){
            LB.last = T->prev;
            LB.last->next = nullptr;
            T->prev = nullptr;
        }else{
            T->prev->next = T->next;
            T->next->prev = T->prev;
            T->prev = nullptr;
            T->next = nullptr;
        }
    }
}

void showAllBuku(ListBuku LB)
{
    adrBuku q;
    int i;

    q = LB.first;
    i = 1;

    if (LB.first == nullptr && LB.last == nullptr){
        cout << "List Buku Kosong";
    }

    while (q != nullptr){
        cout << "------------------------------" << endl;
        cout << "Data ke-" << i << endl;
        cout << "kodeBuku: " << q->info.kodeBuku << endl;
        cout << "judul: " << q->info.judul << endl;
        cout << "genre: " << q->info.genre << endl;
        cout << "penulis: " << q->info.penulis << endl;
        cout << "stok: " << q->info.stok << endl;
        cout << "------------------------------" << endl;
        q = q->next;
        i++;
    }
}

void showAllData(ListAnggota LA)
{
    adrAnggota p;
    adrRelasi q;
    int i,j;
    p = LA.first;
    i = 1;

    if (LA.first == nullptr && LA.last == nullptr){
        cout << "List anggota kosong" <<endl;
    }

    while (p != nullptr){
        cout << "==============================" << endl;
        cout << "Data ke-" << i << endl;
        cout << "ID Anggota: " << p->info.idAnggota << endl;
        cout << "Nama: " << p->info.nama << endl;
        cout << "Email: " << p->info.gmail << endl;
        cout << "Nomor Telepon: " << p->info.nomorTelepon << endl;
        cout << "Masa Membership: " << p->info.masaMembership << endl;
        cout << "------------------------------" << endl;

        cout << "Rinciam Peminjaman" << endl;
        q = p->firstRelasi;
        j = 1;
        if (q == nullptr){
            cout << "Tidak ada peminjaman" << endl;
        }else{
            while (q != nullptr){
                cout << j << ". ";
                if (q->toBuku != nullptr){
                    cout << q->toBuku->info.judul << "(" << q->toBuku->info.kodeBuku << ")" << endl;
                }else{
                    cout << "Data tidak ditemukan";
                }
                cout << "Tanggal Pinjam:" << q->info.tanggalPinjam << endl;
                cout << "Tanggal Kembali: " << q->info.tanggalKembali << endl;
                cout << "Pelanggaran: " << q->info.pelanggaran << endl;
                cout << "Denda: " << q->info.denda << endl;
                q = q->nextRelasi;
                j++;
            }
        }
        cout << "==============================" << endl;
        p = p->next;
        i++;
    }
}
