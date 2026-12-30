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

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    dataB.kodeBuku = "B005";
    dataB.judul = "Clean Code";
    dataB.penulis = "Robert C. Martin";
    dataB.stok = 1;
    dataB.genre = "Teknologi";
    insertFirstBuku(LB, createElmBuku(dataB));

    dataB.kodeBuku = "B004";
    dataB.judul = "Atomic Habits";
    dataB.penulis = "James Clear";
    dataB.stok = 4;
    dataB.genre = "Pengembangan Diri";
    insertFirstBuku(LB, createElmBuku(dataB));

    dataB.kodeBuku = "B003";
    dataB.judul = "Filosofi Teras";
    dataB.penulis = "Henry Manampiring";
    dataB.stok = 2;
    dataB.genre = "Self-Improvement";
    insertFirstBuku(LB, createElmBuku(dataB));

    dataB.kodeBuku = "B002";
    dataB.judul = "Bumi Manusia";
    dataB.penulis = "Pramoedya Ananta Toer";
    dataB.stok = 3;
    dataB.genre = "Sejarah";
    insertFirstBuku(LB, createElmBuku(dataB));

    dataB.kodeBuku = "B001";
    dataB.judul = "Laskar Pelangi";
    dataB.penulis = "Andrea Hirata";
    dataB.stok = 4;
    dataB.genre = "Fiksi";
    insertFirstBuku(LB, createElmBuku(dataB));

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    dataA.idAnggota = "A001";
    dataA.nama = "Budi Santoso";
    dataA.masaMembership = "27-08-15";
    dataA.nomorTelepon = "081234567890";
    dataA.gmail = "budi.santoso@gmail.com";
    insertLastAnggota(LA, createElmAnggota(dataA));

    dataA.idAnggota = "A002";
    dataA.nama = "Siti Aminah";
    dataA.masaMembership = "27-12-31";
    dataA.nomorTelepon = "082345678901";
    dataA.gmail = "siti.aminah@gmail.com";
    insertLastAnggota(LA, createElmAnggota(dataA));

    dataA.idAnggota = "A003";
    dataA.nama = "Andi Wijaya";
    dataA.masaMembership = "27-05-20";
    dataA.nomorTelepon = "083456789012";
    dataA.gmail = "andi.wijaya@gmail.com";
    insertLastAnggota(LA, createElmAnggota(dataA));

    dataA.idAnggota = "A004";
    dataA.nama = "Rina Kartika";
    dataA.masaMembership = "27-10-10";
    dataA.nomorTelepon = "084567890123";
    dataA.gmail = "rina.kartika@gmail.com";
    insertLastAnggota(LA, createElmAnggota(dataA));

    dataA.idAnggota = "A005";
    dataA.nama = "Dimas Pratama";
    dataA.masaMembership = "27-03-01";
    dataA.nomorTelepon = "085678901234";
    dataA.gmail = "dimas.pratama@gmail.com";
    insertLastAnggota(LA, createElmAnggota(dataA));

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    pinjamBuku(LA, LB, "A001", "B001", "26-10-05", "26-12-30");
    kembalikanBuku(LA, "A001", "B001", "26-10-12", "-", 0);
    pinjamBuku(LA, LB, "A001", "B003", "26-12-20", "26-12-30");

    pinjamBuku(LA, LB, "A002", "B002", "26-11-01", "26-12-30");
    kembalikanBuku(LA, "A002", "B002", "26-11-25", "Telat Mengembalikan", 20000);
    pinjamBuku(LA, LB, "A002", "B004", "26-12-01", "26-12-30");
    kembalikanBuku(LA, "A002", "B004", "26-12-15", "Buku Rusak", 50000);

    pinjamBuku(LA, LB, "A004", "B005", "26-12-26", "26-12-30");

    pinjamBuku(LA, LB, "A005", "B004", "26-11-10", "26-12-30");
    kembalikanBuku(LA, "A005", "B004", "26-11-16", "-", 0);
    pinjamBuku(LA, LB, "A005", "B002", "26-11-20", "26-12-30");
    aturDenda(LA, "A005", 2, 1);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    while(op != 8){
        cout << "---------------------------" << endl;
        cout << "          Main Menu        " << endl;
        cout << "---------------------------" << endl;
        cout << "1.Tampilkan semua data" << endl;
        cout << "2.Tampilkan list buku" << endl;
        cout << "3.Cari data" << endl;
        cout << "4.Update data" << endl;
        cout << "5.Tambah data" << endl;
        cout << "6.Menghapus data" << endl;
        cout << "7.Atur denda" << endl;
        cout << "8.Keluar" << endl;
        cout << "Opsi: ";
        cin >> op;

        while (op != 1 && op != 2 && op != 3 && op != 4 && op != 5 && op != 6 && op != 7 && op != 8){
            cout << "Opsi: ";
            cin >> op;
        }

        if (op == 1){
            showAllData(LA);
        }else if (op == 2){
            showAllBuku(LB);
        }else if (op == 3){
            int opPencarian = 0;
            while (opPencarian != 3){
                cout << "---------------------------" << endl;
                cout << "         Cari data       " << endl;
                cout << "---------------------------" << endl;
                cout << "1.Cari Nama Anggota" << endl;
                cout << "2.Cari Judul Buku" << endl;
                cout << "3.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opPencarian;

                while (opPencarian != 1 && opPencarian != 2 && opPencarian != 3){
                    cout << "Opsi: ";
                    cin >> opPencarian;
                }

                if (opPencarian == 1){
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
                }else if (opPencarian == 2){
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
        }else if (op == 4){
            int opUpdate = 0;
            while (opUpdate != 4){
                cout << "---------------------------" << endl;
                cout << "         Update data       " << endl;
                cout << "---------------------------" << endl;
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

                if (opUpdate == 1){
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
                        cout << "Masa Membership (YY-MM-DD): " << endl;
                        cin >> dataA.masaMembership;

                        Pa->info.nama = dataA.nama;
                        Pa->info.gmail = dataA.gmail;
                        Pa->info.nomorTelepon = dataA.nomorTelepon;
                        Pa->info.masaMembership = dataA.masaMembership;
                    }
                }else if (opUpdate == 2){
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
                }else if (opUpdate == 3){
                    cout << "Input ID anggota: ";
                    cin >> ID;
                    Pa = searchAnggota(LA,ID);
                    if(Pa == nullptr){
                        cout << "ID anggota tidak ditemukan";
                    }else{
                        cout << "ID ditemukan" << endl;
                        cout << endl;
                        cout << "Masukkan data baru" << endl;
                        cout << "Input kode buku: ";
                        cin >> dataB.kodeBuku;
                        cout << "Tanggal Kembali (YY-MM-DD): " << endl;
                        cin >> dataR.tanggalKembali;
                        cout << "Pelanggaran: " << endl;
                        cin >> dataR.pelanggaran;
                        cout << "Denda: " << endl;
                        cin >> dataR.denda;

                        kembalikanBuku(LA, ID, dataB.kodeBuku, dataR.tanggalKembali, dataR.pelanggaran, dataR.denda);
                    }
                }
            }
        }else if (op == 5){
            int opTambah = 0;
            string tglHariIni;
            while (opTambah != 4){
                cout << "---------------------------" << endl;
                cout << "         Tambah data       " << endl;
                cout << "---------------------------" << endl;
                cout << "1.Tambah data anggota" << endl;
                cout << "2.Tambah data buku" << endl;
                cout << "3.Tambah data relasi" << endl;
                cout << "4.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opTambah;

                while (opTambah != 1 && opTambah != 2 && opTambah != 3 && opTambah != 4){
                    cout << "Opsi: ";
                    cin >> opTambah;
                }

                if (opTambah == 1){
                    cout << "Masukkan data baru" << endl;
                    cout << "ID Anggota: " << endl;
                    cin >> dataA.idAnggota;

                    if (searchAnggota(LA, dataA.idAnggota) != nullptr) {
                        cout << "Nama: " << endl;
                        cin >> dataA.nama;
                        cout << "Email: " << endl;
                        cin >> dataA.gmail;
                        cout << "Nomor Telepon: " << endl;
                        cin >> dataA.nomorTelepon;
                        cout << "Masa Membership (YY-MM-DD): " << endl;
                        cin >> dataA.masaMembership;

                        Pa = createElmAnggota(dataA);
                        insertLastAnggota(LA, Pa);
                        cout << "Data anggota berhasil ditambahkan" << endl;
                    }
                }else if (opTambah == 2){
                    cout << "Masukkan data baru" << endl;
                    cout << "Kode Buku: " << endl;
                    cin >> dataB.kodeBuku;

                    if (searchBuku(LB, dataB.kodeBuku) != nullptr){
                        cout << "Kode buku sudah ada!" << endl;
                    }else{
                        cout << "Judul: " << endl;
                        cin >> dataB.judul;
                        cout << "Genre: " << endl;
                        cin >> dataB.genre;
                        cout << "Penulis: " << endl;
                        cin >> dataB.penulis;
                        cout << "Stok: " << endl;
                        cin >> dataB.stok;

                        Pb = createElmBuku(dataB);
                        insertFirstBuku(LB, Pb);
                        cout << "Data buku berhasil ditambahkan" << endl;
                    }
                } else if (opTambah == 3){
                    cout << "Input ID anggota: ";
                    cin >> ID;
                    cout << "Input kode buku: ";
                    cin >> dataB.kodeBuku;
                    cout << "Tanggal Pinjam (YY-MM-DD): " << endl;
                    cin >> dataR.tanggalPinjam;
                    cout << "Tanggal Hari Ini (YY-MM-DD): " << endl;
                    cin >> tglHariIni;

                    pinjamBuku(LA, LB, ID, dataB.kodeBuku, dataR.tanggalPinjam, tglHariIni);
                }
            }
        }else if (op == 6){
            int opHapus = 0;
            while (opHapus != 3){
                cout << "---------------------------" << endl;
                cout << "       Menghapus data      " << endl;
                cout << "---------------------------" << endl;
                cout << "1.Hapus data anggota" << endl;
                cout << "2.Hapus data buku" << endl;
                cout << "3.Kembali" << endl;
                cout << "Opsi: ";
                cin >> opHapus;

                while (opHapus != 1 && opHapus != 2 && opHapus != 3){
                    cout << "Opsi: ";
                    cin >> opHapus;
                }

                if (opHapus == 1){
                    cout << "Input ID anggota yang ingin dihapus: ";
                    cin >> ID;
                    deleteAnggota(LA, ID);
                }else if (opHapus == 2){
                    cout << "Input kode buku yang ingin dihapus: ";
                    cin >> ID;
                    deleteBuku(LA, LB, ID);
                }
            }
        } else if (op == 7){
            int noRelasi;
            int opPelanggaran;
            int jumlah;

            cout << "---------------------------" << endl;
            cout << "         Atur denda        " << endl;
            cout << "---------------------------" << endl;
            cout << "Input ID anggota: ";
            cin >> ID;
            Pa = searchAnggota(LA, ID);

            if (Pa == nullptr){
                cout << "ID anggota tidak ditemukan" << endl;
            }else if (Pa->firstRelasi == nullptr){
                cout << "Anggota tidak memiliki riwayat peminjaman" << endl;
            }else{
                Pr = Pa->firstRelasi;
                jumlah = 0;
                cout << "Daftar peminjaman:" << endl;
                while (Pr != nullptr){
                    jumlah = jumlah + 1;
                    cout << jumlah << ". ";
                    if (Pr->toBuku != nullptr){
                        cout << Pr->toBuku->info.judul << " (" << Pr->toBuku->info.kodeBuku << ")";
                    }else{
                        cout << "Data buku tidak ditemukan";
                    }
                    cout << " | Pinjam: " << Pr->info.tanggalPinjam
                         << " | Kembali: " << Pr->info.tanggalKembali
                         << " | Pelanggaran: " << Pr->info.pelanggaran
                         << " | Denda: " << Pr->info.denda << endl;
                    Pr = Pr->nextRelasi;
                }

                cout << "Pilih nomor relasi: ";
                cin >> noRelasi;
                while (noRelasi < 1 || noRelasi > jumlah){
                    cout << "Pilih nomor relasi (1-" << jumlah << "): ";
                    cin >> noRelasi;
                }

                cout << "Pilih kategori pelanggaran:" << endl;
                cout << "1.Buku Hilang (Rp100000)" << endl;
                cout << "2.Buku Rusak (Rp50000)" << endl;
                cout << "3.Telat Mengembalikan (Rp20000)" << endl;
                cout << "Opsi: ";
                cin >> opPelanggaran;
                while (opPelanggaran != 1 && opPelanggaran != 2 && opPelanggaran != 3){
                    cout << "Opsi: ";
                    cin >> opPelanggaran;
                }

                aturDenda(LA, ID, noRelasi, opPelanggaran);
            }
        }

        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
        cout << endl;
    }
}
