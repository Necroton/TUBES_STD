#include "perpus.h"

int main()
{
    ListAnggota LA;
    ListBuku LB;
    adrAnggota Pa;
    adrBuku Pb;
    adrRelasi Pr;
    int op;
    string ID;
    infotypeAnggota dataA;
    infotypeBuku dataB;
    infotypeRelasi dataR;

    op = 0;
    createListAnggota(LA);
    createListBuku(LB);

    while(op != 7){
        cout << "───────────────────────────" << endl;
        cout << "          Main Menu        " << endl;
        cout << "───────────────────────────" << endl;
        cout << "1.Tampilkan semua data" << endl;
        cout << "2.Tampilkan list buku" << endl;
        cout << "3.Cari data" << endl;
        cout << "4.Update data" << endl;
        cout << "5.Tambah data" << endl;
        cout << "6.Menghapus data" << endl;
        cout << "7.Keluar" << endl;
        cout << "Opsi: ";
        cin >> op;

        while (op != 1 && op != 2 && op != 3 && op != 4 && op != 5 && op != 6 && op != 7){
            cout << "Opsi: ";
            cin >> op;
        }

        switch (op){
        case 1:
            showAllData(LA);
            break;
        case 2:
            showAllBuku(LB);
            break;
        case 3:
            int opPencarian = 0;
            while (opPencarian != 3){
                cout << "───────────────────────────" << endl;
                cout << "         Cari data       " << endl;
                cout << "───────────────────────────" << endl;
                cout << "1.Cari Nama Anggota" << endl;
                cout << "2.Cari Judul Buku" << endl;
                cout << "3.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opPencarian;

                while (opPencarian != 1 && opPencarian != 2 && opPencarian != 3){
                    cout << "Opsi: ";
                    cin >> opPencarian;
                }

                switch (opPencarian){
                case 1:
                    cout << "Input ID anggota: ";
                    cin >> ID;
                    Pa = searchAnggota(LA,ID);
                    cout << endl;
                    if(Pa == nullptr){
                        cout << "ID anggota tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << "ID Anggota: " << Pa->info.idAnggota << endl;
                        cout << "Nama: " << Pa->info.nama << endl;
                        cout << "Email: " << Pa->info.gmail << endl;
                        cout << "Nomor Telepon: " << Pa->info.nomorTelepon << endl;
                        cout << "Masa Membership: " << Pa->info.masaMembership << endl;
                    }
                case 2:
                    cout << "Input ID buku: ";
                    cin >> ID;
                    Pb = searchBuku(LB,ID);
                    cout << endl;
                    if(Pb == nullptr){
                        cout << "ID buku tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << "kodeBuku: " << Pb->info.kodeBuku << endl;
                        cout << "judul: " << Pb->info.judul << endl;
                        cout << "genre: " << Pb->info.genre << endl;
                        cout << "penulis: " << Pb->info.penulis << endl;
                        cout << "stok: " << Pb->info.stok << endl;
                    }
                }
            }
        case 4:
            int opUpdate = 0;
            while (opUpdate != 4){
                cout << "───────────────────────────" << endl;
                cout << "         Update data       " << endl;
                cout << "───────────────────────────" << endl;
                cout << "1.Update data anggota" << endl;
                cout << "2.Update data buku" << endl;
                cout << "3.Update data relasi" << endl;
                cout << "4.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opUpdate;

                while (opUpdate != 1 && opUpdate != 2 && opUpdate != 3 && opUpdate != 4){
                    cout << "Opsi: ";
                    cin >> opUpdate;
                }

                switch (opUpdate){
                case 1:
                    cout << "Input ID anggota yang ingin diupdate: ";
                    cin >> ID;
                    Pa = searchAnggota(LA,ID);
                    if(Pa == nullptr){
                        cout << "ID anggota tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << endl;
                        cout << "Masukkan data baru" << endl;
                        cout << "Nama: " << endl;
                        cin >> dataA.nama;
                        cout << "Email: " << endl;
                        cin >> dataA.gmail;
                        cout << "Nomor Telepon: " << endl;
                        cin >> dataA.nomorTelepon;
                        cout << "Masa Membership: " << endl;
                        cin >> dataA.masaMembership;

                        Pa->info.nama = dataA.nama;
                        Pa->info.gmail = dataA.gmail;
                        Pa->info.nomorTelepon = dataA.nomorTelepon;
                        Pa->info.masaMembership = dataA.masaMembership; 
                    }
                case 2:
                    cout << "Input ID buku yang ingin diupdate: ";
                    cin >> ID;
                    Pb = searchBuku(LB,ID);
                    if(Pb == nullptr){
                        cout << "ID buku tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << endl;
                        cout << "Masukkan data baru" << endl;
                        cout << "Judul: " << endl;
                        cin >> dataB.judul;
                        cout << "Genre: " << endl;
                        cin >> dataB.genre;
                        cout << "Penulis: " << endl;
                        cin >> dataB.penulis;
                        cout << "Stok: " << endl;
                        cin >> dataB.stok;

                        Pb->info.judul = dataB.judul;
                        Pb->info.genre = dataB.genre;
                        Pb->info.penulis = dataB.penulis;
                        Pb->info.stok = dataB.stok; 
                    }
                case 3:
                    cout << "Input ID anggota: ";
                    cin >> ID;
                    Pa = searchAnggota(LA,ID);
                    if(Pa == nullptr){
                        cout << "ID anggota tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << endl;
                        cout << "Masukkan data baru" << endl;
                        cout << "Tanggal Pinjam: " << endl;
                        cin >> dataR.tanggalPinjam;
                        cout << "Tanggal Kembali: " << endl;
                        cin >> dataR.tanggalKembali;
                        cout << "Pelanggaran: " << endl;
                        cin >> dataR.pelanggaran;
                        cout << "Denda: " << endl;
                        cin >> dataR.denda;

                        Pr = Pa->firstRelasi;
                        while (Pr != nullptr){
                            Pr->info.tanggalPinjam = dataR.tanggalPinjam;
                            Pr->info.tanggalKembali = dataR.tanggalKembali;
                            Pr->info.pelanggaran = dataR.pelanggaran;
                            Pr->info.denda = dataR.denda; 
                            Pr = Pr->nextRelasi;
                        }
                    }
                }
            }
        case 5:
            ...
        case 6:
            ...
        }

    }
}
