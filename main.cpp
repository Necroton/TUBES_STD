#include "perpus.h"

int main()
{
    ListAnggota LA;
    ListBuku LB;
    adrAnggota Pa;
    adrBuku Pb;
    adrRelasi pr;
    int op;
    string ID;

    op = 0;
    createListAnggota(LA);
    createListBuku(LB);

    while(op != 7){
        cout << "───────────────────────────" << endl;
        cout << "          Main Menu        " << endl;
        cout << "───────────────────────────" << endl;
        cout << "1.Tampilkan semua data" << endl;
        cout << "2.Tampilkan list buku" << endl;
        cout << "3.Pencarian" << endl;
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
        case 2:
            showAllBuku(LB);
        case 3:
            int opPencarian = 0;
            while (opPencarian != 3){
                cout << "───────────────────────────" << endl;
                cout << "           Pencarian       " << endl;
                cout << "───────────────────────────" << endl;
                cout << "1.Cari Nama Anggota" << endl;
                cout << "2.Cari Judul Buku" << endl;
                cout << "3.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opPencarian;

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
            ...
        case 5:
            ...
        case 6:
            ...
        }

    }
}
