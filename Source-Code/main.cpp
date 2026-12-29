#include "techstock.h"

int main() {
    ListAkun daftarAkun;
    ListKategori daftarKategori;
    ListProduk katalogProduk;
    QueuePelanggan antrean;
    ListKeranjang keranjang;
    StackAksi undoStack;
    StackAksi redoStack;
    ListTransaksi riwayatTrx;
    adrBST rootBST;

    createListAkun(daftarAkun);
    createListKategori(daftarKategori);
    createListProduk(katalogProduk);
    createQueue(antrean);
    createKeranjang(keranjang);
    createStack(undoStack);
    createStack(redoStack);
    createListTransaksi(riwayatTrx);
    createBST(rootBST);

    string fileAkun = "Akun/akun.txt";
    string fileProduk = "Produk/produk.txt";
    string fileBundling = "Produk/bundling.txt";
    string fileRiwayat = "Transaksi/riwayat.txt";
    string fileLaporan = "Transaksi/laporan_penjualan.txt";

    muatAkun(daftarAkun, fileAkun);
    muatProduk(katalogProduk, daftarKategori, fileProduk);
    muatBundling(katalogProduk, fileBundling);
    muatRiwayatTransaksi(riwayatTrx, fileRiwayat);
    buildBSTFromList(rootBST, katalogProduk);

    bool adaPelangganAktif = false;
    infotypeAntrean pelangganAktif;

    int pilihAwal = -1;
    while (pilihAwal != 0) {
        cout << endl;
        cout << "==========================================" << endl;
        cout << "          APLIKASI TECHSTOCK POS          " << endl;
        cout << "             VERSI FINAL 100%             " << endl;
        cout << "==========================================" << endl;
        cout << "1. Login Pengguna" << endl;
        cout << "0. Keluar Aplikasi" << endl;
        cout << "------------------------------------------" << endl;
        cout << "Pilih menu: ";
        cin >> pilihAwal;

        if (pilihAwal == 1) {
            string user, pass;
            cout << "Username : ";
            cin >> user;
            cout << "Password : ";
            cin >> pass;

            adrAkun akunAktif = cariAkun(daftarAkun, user, pass);
            if (akunAktif == NULL) {
                cout << "Login gagal! Username atau password salah." << endl;
            } else {
                cout << "Login berhasil! Selamat datang, " << akunAktif->info.nama
                     << " (" << akunAktif->info.role << ")" << endl;

                int pilihMenu = -1;
                while (pilihMenu != 0) {
                    cout << endl;
                    cout << "==========================================" << endl;
                    cout << "         MENU UTAMA TECHSTOCK POS         " << endl;
                    cout << "==========================================" << endl;
                    cout << "User Aktif : " << akunAktif->info.nama
                         << " [" << akunAktif->info.role << "]" << endl;
                    cout << "------------------------------------------" << endl;
                    cout << "1. Lihat Katalog Produk (Maju)" << endl;
                    cout << "2. Lihat Katalog Produk (Mundur)" << endl;
                    cout << "3. Cari Produk Cepat (BST / Binary Search)" << endl;
                    cout << "4. Filter Produk per Kategori (MLL 1-N)" << endl;

                    if (akunAktif->info.role == "ADMIN") {
                        cout << "5. [Admin] Tambah Produk Baru" << endl;
                        cout << "6. [Admin] Restock Produk Existing" << endl;
                        cout << "7. [Admin] Hapus Produk Terakhir" << endl;
                        cout << "8. [Admin] Kelola Kategori & Bundling (MLL)" << endl;
                        cout << "9. [Admin] Riwayat & Laporan Penjualan" << endl;
                        cout << "10. [Admin] Lihat Daftar User" << endl;
                        cout << "11. [Admin] Tambah User Baru" << endl;
                    } else {
                        cout << "5. [Kasir] Antrean Pelanggan (Queue FIFO)" << endl;
                        cout << "6. [Kasir] Keranjang, Undo/Redo & Checkout" << endl;
                        cout << "7. [Kasir] Lihat Riwayat Transaksi" << endl;
                    }

                    cout << "0. Logout" << endl;
                    cout << "------------------------------------------" << endl;
                    cout << "Pilih menu: ";
                    cin >> pilihMenu;

                    if (pilihMenu == 1) {
                        printProdukMaju(katalogProduk);
                    } else if (pilihMenu == 2) {
                        printProdukMundur(katalogProduk);
                    } else if (pilihMenu == 3) {
                        int metode;
                        cout << "1. BST | 2. Binary Search (Ordered Array) | 3. Urut ID (Inorder BST): ";
                        cin >> metode;
                        if (metode == 3) {
                            cout << "=== KATALOG TERURUT ID (INORDER BST) ===" << endl;
                            inOrderBST(rootBST);
                        } else {
                            string idCari;
                            cout << "Masukkan ID Produk (contoh PRD-001): ";
                            cin >> idCari;
                            adrProduk P = NULL;
                            if (metode == 1) {
                                P = searchBST(rootBST, idCari);
                            } else {
                                P = binarySearchOrderedArray(katalogProduk, idCari);
                            }
                            if (P != NULL) {
                                cout << "Ditemukan: " << P->info.idProduk << " | "
                                     << P->info.namaProduk << " | "
                                     << P->info.kategori << " | Rp"
                                     << P->info.harga << " | Stok: "
                                     << P->info.stok << endl;
                                printBundling(P);
                            } else {
                                cout << "Produk tidak ditemukan." << endl;
                            }
                        }
                    } else if (pilihMenu == 4) {
                        printKategori(daftarKategori);
                        int nomorKat;
                        cout << "Pilih Nomor Kategori: ";
                        cin >> nomorKat;

                        adrKategori K = daftarKategori.first;
                        int i = 1;
                        while (K != NULL && i < nomorKat) {
                            K = K->next;
                            i++;
                        }

                        if (K != NULL && nomorKat >= 1) {
                            printProdukByKategori(katalogProduk, K->namaKategori);
                        } else {
                            cout << "Nomor kategori tidak valid." << endl;
                        }
                    } else if (pilihMenu == 5 && akunAktif->info.role == "ADMIN") {
                        infotypeProduk dataBaru;
                        cout << "ID Produk (contoh PRD-006)       : ";
                        cin >> dataBaru.idProduk;
                        cout << "Nama Produk (tanpa spasi/pakai _): ";
                        cin >> dataBaru.namaProduk;
                        cout << "Kategori                         : ";
                        cin >> dataBaru.kategori;
                        cout << "Harga                            : ";
                        cin >> dataBaru.harga;
                        cout << "Stok                             : ";
                        cin >> dataBaru.stok;

                        if (cariProduk(katalogProduk, dataBaru.idProduk) != NULL) {
                            cout << "ID produk sudah ada. Tidak boleh duplikat." << endl;
                        } else {
                            adrKategori kat = tambahAtauAmbilKategori(daftarKategori, dataBaru.kategori);
                            adrProduk baru = alokasiProduk(dataBaru, kat);
                            insertLastProduk(katalogProduk, baru);
                            insertBST(rootBST, baru);
                            simpanProduk(katalogProduk, fileProduk);
                            cout << "Produk berhasil ditambahkan dan indeks BST diperbarui!" << endl;
                        }
                    } else if (pilihMenu == 6 && akunAktif->info.role == "ADMIN") {
                        string idRestock;
                        int tambahan;
                        cout << "ID Produk yang akan di-restock: ";
                        cin >> idRestock;
                        adrProduk P = searchBST(rootBST, idRestock);
                        if (P == NULL) {
                            cout << "Produk tidak ditemukan." << endl;
                        } else {
                            cout << "Stok saat ini (" << P->info.namaProduk << "): " << P->info.stok << endl;
                            cout << "Jumlah stok masuk: ";
                            cin >> tambahan;
                            if (tambahan > 0) {
                                P->info.stok += tambahan;
                                simpanProduk(katalogProduk, fileProduk);
                                cout << "Restock berhasil! Stok terbaru: " << P->info.stok << endl;
                            } else {
                                cout << "Jumlah restock harus lebih dari 0." << endl;
                            }
                        }
                    } else if (pilihMenu == 7 && akunAktif->info.role == "ADMIN") {
                        adrProduk P = NULL;
                        deleteLastProduk(katalogProduk, P);
                        if (P != NULL) {
                            cout << "Produk " << P->info.namaProduk << " berhasil dihapus." << endl;
                            dealokasiProduk(P);
                            buildBSTFromList(rootBST, katalogProduk);
                            simpanProduk(katalogProduk, fileProduk);
                            simpanBundling(katalogProduk, fileBundling);
                        } else {
                            cout << "Katalog produk sudah kosong." << endl;
                        }
                    } else if (pilihMenu == 8 && akunAktif->info.role == "ADMIN") {
                        int subMLL;
                        cout << "1. Tambah Kategori Baru | 2. Tambah Relasi Bundling 2 Arah (M-to-N): ";
                        cin >> subMLL;
                        if (subMLL == 1) {
                            string katBaru;
                            cout << "Nama Kategori Baru (pakai _ jika >1): ";
                            cin >> katBaru;
                            tambahAtauAmbilKategori(daftarKategori, katBaru);
                            cout << "Kategori " << katBaru << " berhasil didaftarkan." << endl;
                        } else if (subMLL == 2) {
                            string idAsal, idTarget;
                            cout << "ID Produk Pertama : ";
                            cin >> idAsal;
                            cout << "ID Produk Kedua   : ";
                            cin >> idTarget;
                            adrProduk asal = cariProduk(katalogProduk, idAsal);
                            adrProduk target = cariProduk(katalogProduk, idTarget);
                            if (asal != NULL && target != NULL) {
                                tambahBundling(asal, target);
                                tambahBundling(target, asal);
                                simpanBundling(katalogProduk, fileBundling);
                                cout << "Relasi bundling 2 arah berhasil ditambahkan & disimpan!" << endl;
                            } else {
                                cout << "Salah satu ID produk tidak ditemukan." << endl;
                            }
                        }
                    } else if (pilihMenu == 9 && akunAktif->info.role == "ADMIN") {
                        int subLap;
                        cout << "1. Lihat Riwayat Transaksi | 2. Laporan Penjualan & Ekspor .txt: ";
                        cin >> subLap;
                        if (subLap == 1) {
                            printRiwayatTransaksi(riwayatTrx);
                        } else if (subLap == 2) {
                            printDanEksporLaporan(riwayatTrx, fileLaporan);
                        }
                    } else if (pilihMenu == 10 && akunAktif->info.role == "ADMIN") {
                        printAkun(daftarAkun);
                    } else if (pilihMenu == 11 && akunAktif->info.role == "ADMIN") {
                        string userBaru, passBaru, roleBaru, namaBaru;
                        cout << "Username Baru                    : ";
                        cin >> userBaru;
                        cout << "Password                         : ";
                        cin >> passBaru;
                        cout << "Role (ADMIN/KASIR)               : ";
                        cin >> roleBaru;
                        cout << "Nama Pengguna (pakai _ jika >1)  : ";
                        cin >> namaBaru;

                        if (cariUsername(daftarAkun, userBaru) != NULL) {
                            cout << "Username sudah ada. Tidak boleh duplikat." << endl;
                        } else if (roleBaru != "ADMIN" && roleBaru != "KASIR") {
                            cout << "Role ditolak! Harus ADMIN atau KASIR." << endl;
                        } else {
                            insertLastAkun(daftarAkun, alokasiAkun(userBaru, passBaru, roleBaru, namaBaru));
                            simpanAkun(daftarAkun, fileAkun);
                            cout << "User baru berhasil disimpan ke " << fileAkun << "!" << endl;
                        }
                    } else if (pilihMenu == 5 && akunAktif->info.role == "KASIR") {
                        int subQ;
                        cout << "1. Ambil Antrean | 2. Panggil Berikutnya | 3. Lihat Antrean: ";
                        cin >> subQ;
                        if (subQ == 1) {
                            string namaPel;
                            cout << "Nama Pelanggan (pakai _ jika >1): ";
                            cin >> namaPel;
                            enqueue(antrean, namaPel);
                        } else if (subQ == 2) {
                            bool ok = false;
                            dequeue(antrean, pelangganAktif, ok);
                            if (ok) {
                                adaPelangganAktif = true;
                                cout << "Memanggil A-" << pelangganAktif.nomor
                                     << " (" << pelangganAktif.namaPelanggan << ")" << endl;
                            } else {
                                cout << "Antrean kosong!" << endl;
                            }
                        } else if (subQ == 3) {
                            printQueue(antrean);
                        }
                    } else if (pilihMenu == 6 && akunAktif->info.role == "KASIR") {
                        int subK = -1;
                        while (subK != 0) {
                            cout << endl;
                            cout << "--- MENU KERANJANG, UNDO/REDO & CHECKOUT ---" << endl;
                            if (adaPelangganAktif) {
                                cout << "Pelanggan Aktif: A-" << pelangganAktif.nomor
                                     << " (" << pelangganAktif.namaPelanggan << ")" << endl;
                            } else {
                                cout << "Pelanggan Aktif: Walk-In" << endl;
                            }
                            cout << "1. Tambah Item ke Keranjang" << endl;
                            cout << "2. Hapus Item dari Keranjang" << endl;
                            cout << "3. Undo Aksi Terakhir (Stack)" << endl;
                            cout << "4. Redo Aksi (Stack)" << endl;
                            cout << "5. Lihat Keranjang" << endl;
                            cout << "6. Checkout, Bayar Tunai & Cetak Struk (.txt)" << endl;
                            cout << "0. Kembali ke Menu Utama" << endl;
                            cout << "Pilih: ";
                            cin >> subK;

                            if (subK == 1) {
                                string idP;
                                int qty;
                                cout << "ID Produk : ";
                                cin >> idP;
                                adrProduk P = searchBST(rootBST, idP);
                                if (P == NULL) {
                                    cout << "Produk tidak ditemukan." << endl;
                                } else {
                                    cout << "Qty (Stok tersedia " << P->info.stok << "): ";
                                    cin >> qty;
                                    if (qty <= 0 || qty > P->info.stok) {
                                        cout << "Jumlah tidak valid atau melebihi stok." << endl;
                                    } else {
                                        infotypeItem it = {P->info.idProduk, P->info.namaProduk, P->info.harga, qty};
                                        tambahItemKeranjang(keranjang, it);
                                        infotypeAksi ak = {"TAMBAH", it};
                                        pushStack(undoStack, ak);
                                        clearStack(redoStack);
                                        cout << "Item ditambahkan ke keranjang." << endl;
                                        printBundling(P);
                                    }
                                }
                            } else if (subK == 2) {
                                string idHapus;
                                cout << "ID Produk yang dihapus dari keranjang: ";
                                cin >> idHapus;
                                infotypeItem terhapus;
                                if (hapusItemKeranjang(keranjang, idHapus, terhapus)) {
                                    infotypeAksi ak = {"HAPUS", terhapus};
                                    pushStack(undoStack, ak);
                                    clearStack(redoStack);
                                    cout << "Item dihapus dari keranjang." << endl;
                                } else {
                                    cout << "Item tidak ada di keranjang." << endl;
                                }
                            } else if (subK == 3) {
                                undoAksi(keranjang, undoStack, redoStack);
                            } else if (subK == 4) {
                                redoAksi(keranjang, undoStack, redoStack);
                            } else if (subK == 5) {
                                printKeranjang(keranjang);
                            } else if (subK == 6) {
                                string namaPel = "Walk_In";
                                if (adaPelangganAktif) {
                                    namaPel = pelangganAktif.namaPelanggan;
                                }
                                bool sukses = prosesCheckout(
                                    riwayatTrx,
                                    katalogProduk,
                                    rootBST,
                                    keranjang,
                                    undoStack,
                                    redoStack,
                                    akunAktif->info.nama,
                                    namaPel,
                                    fileProduk,
                                    fileRiwayat
                                );
                                if (sukses) {
                                    adaPelangganAktif = false;
                                }
                            }
                        }
                    } else if (pilihMenu == 7 && akunAktif->info.role == "KASIR") {
                        printRiwayatTransaksi(riwayatTrx);
                    } else if (pilihMenu == 0) {
                        cout << "Logout berhasil." << endl;
                    } else {
                        cout << "Menu tidak tersedia." << endl;
                    }
                }
            }
        } else if (pilihAwal != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }

    clearKeranjang(keranjang);
    clearStack(undoStack);
    clearStack(redoStack);
    clearQueue(antrean);
    clearListTransaksi(riwayatTrx);
    clearBST(rootBST);
    clearListProduk(katalogProduk);
    clearListKategori(daftarKategori);
    clearListAkun(daftarAkun);
    cout << "Seluruh memori telah dibersihkan. Terima kasih telah menggunakan TechStock POS." << endl;
    return 0;
}
