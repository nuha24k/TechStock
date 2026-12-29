#include "techstock.h"

void createListAkun(ListAkun &LA) {
    LA.first = NULL;
}

adrAkun alokasiAkun(string user, string pass, string role, string nama) {
    adrAkun P = new elmAkun;
    P->info.username = user;
    P->info.password = pass;
    P->info.role = role;
    P->info.nama = nama;
    P->next = NULL;
    return P;
}

void insertLastAkun(ListAkun &LA, adrAkun P) {
    if (LA.first == NULL) {
        LA.first = P;
    } else {
        adrAkun Q = LA.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrAkun cariAkun(ListAkun LA, string user, string pass) {
    adrAkun P = LA.first;
    while (P != NULL) {
        if (P->info.username == user && P->info.password == pass) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrAkun cariUsername(ListAkun LA, string user) {
    adrAkun P = LA.first;
    while (P != NULL && P->info.username != user) {
        P = P->next;
    }
    return P;
}

void printAkun(ListAkun LA) {
    int wUser = 8;
    int wRole = 4;
    int wNama = 13;

    adrAkun P = LA.first;
    while (P != NULL) {
        if ((int)P->info.username.length() > wUser) wUser = P->info.username.length();
        if ((int)P->info.role.length() > wRole) wRole = P->info.role.length();
        if ((int)P->info.nama.length() > wNama) wNama = P->info.nama.length();
        P = P->next;
    }

    int totalLebar = wUser + wRole + wNama + 6;
    string garis(totalLebar, '=');

    cout << garis << endl;
    cout << left << setw(wUser) << "USERNAME" << " | "
         << left << setw(wRole) << "ROLE" << " | "
         << left << setw(wNama) << "NAMA PENGGUNA" << endl;
    cout << garis << endl;

    P = LA.first;
    while (P != NULL) {
        cout << left << setw(wUser) << P->info.username << " | "
             << left << setw(wRole) << P->info.role << " | "
             << left << setw(wNama) << P->info.nama << endl;
        P = P->next;
    }
    cout << garis << endl;
}

void simpanAkun(ListAkun LA, string namaFile) {
    ofstream fileOut(namaFile.c_str());
    if (fileOut.is_open()) {
        adrAkun P = LA.first;
        while (P != NULL) {
            fileOut << P->info.username << " "
                    << P->info.password << " "
                    << P->info.role << " "
                    << P->info.nama << endl;
            P = P->next;
        }
        fileOut.close();
    }
}

void muatAkun(ListAkun &LA, string namaFile) {
    ifstream fileIn(namaFile.c_str());
    if (!fileIn.is_open()) {
        insertLastAkun(LA, alokasiAkun("admin", "admin123", "ADMIN", "Ahlan_Admin"));
        insertLastAkun(LA, alokasiAkun("kasir1", "kasir123", "KASIR", "Sofwan_Kasir"));
        simpanAkun(LA, namaFile);
        return;
    }

    string user, pass, role, nama;
    while (fileIn >> user >> pass >> role >> nama) {
        insertLastAkun(LA, alokasiAkun(user, pass, role, nama));
    }
    fileIn.close();
}

void clearListAkun(ListAkun &LA) {
    while (LA.first != NULL) {
        adrAkun P = LA.first;
        LA.first = LA.first->next;
        delete P;
    }
}

void createListKategori(ListKategori &LK) {
    LK.first = NULL;
}

adrKategori alokasiKategori(string namaKat) {
    adrKategori K = new elmKategori;
    K->namaKategori = namaKat;
    K->next = NULL;
    return K;
}

adrKategori cariKategori(ListKategori LK, string namaKat) {
    adrKategori K = LK.first;
    while (K != NULL && K->namaKategori != namaKat) {
        K = K->next;
    }
    return K;
}

adrKategori tambahAtauAmbilKategori(ListKategori &LK, string namaKat) {
    adrKategori K = cariKategori(LK, namaKat);
    if (K != NULL) {
        return K;
    }
    K = alokasiKategori(namaKat);
    if (LK.first == NULL) {
        LK.first = K;
    } else {
        adrKategori Q = LK.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = K;
    }
    return K;
}

void printKategori(ListKategori LK) {
    cout << "===================================" << endl;
    cout << "DAFTAR KATEGORI KOMPONEN (MLL 1-N)" << endl;
    cout << "===================================" << endl;
    adrKategori K = LK.first;
    int no = 1;
    while (K != NULL) {
        cout << no << ". " << K->namaKategori << endl;
        no++;
        K = K->next;
    }
    cout << "===================================" << endl;
}

void clearListKategori(ListKategori &LK) {
    while (LK.first != NULL) {
        adrKategori K = LK.first;
        LK.first = LK.first->next;
        delete K;
    }
}

void createListProduk(ListProduk &LP) {
    LP.first = NULL;
    LP.last = NULL;
}

adrProduk alokasiProduk(infotypeProduk data, adrKategori kat) {
    adrProduk P = new elmProduk;
    P->info = data;
    P->parentKat = kat;
    P->firstBundling = NULL;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void dealokasiProduk(adrProduk &P) {
    adrBundling B = P->firstBundling;
    while (B != NULL) {
        adrBundling hapusB = B;
        B = B->next;
        delete hapusB;
    }
    P->firstBundling = NULL;
    delete P;
    P = NULL;
}

bool isEmptyProduk(ListProduk LP) {
    return LP.first == NULL && LP.last == NULL;
}

void insertLastProduk(ListProduk &LP, adrProduk P) {
    if (isEmptyProduk(LP)) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

void deleteLastProduk(ListProduk &LP, adrProduk &P) {
    if (isEmptyProduk(LP)) {
        P = NULL;
    } else if (LP.first == LP.last) {
        P = LP.last;
        LP.first = NULL;
        LP.last = NULL;
    } else {
        P = LP.last;
        LP.last = LP.last->prev;
        P->prev = NULL;
        LP.last->next = NULL;
    }
}

adrProduk cariProduk(ListProduk LP, string id) {
    adrProduk P = LP.first;
    while (P != NULL && P->info.idProduk != id) {
        P = P->next;
    }
    return P;
}

void printProdukMaju(ListProduk LP) {
    if (isEmptyProduk(LP)) {
        cout << "Katalog produk masih kosong." << endl;
    } else {
        int wId = 2;
        int wNama = 11;
        int wKat = 8;
        int wHarga = 5;
        int wStok = 4;

        adrProduk P = LP.first;
        while (P != NULL) {
            string teksHarga = "Rp" + to_string(P->info.harga);
            string teksStok = to_string(P->info.stok);

            if ((int)P->info.idProduk.length() > wId) wId = P->info.idProduk.length();
            if ((int)P->info.namaProduk.length() > wNama) wNama = P->info.namaProduk.length();
            if ((int)P->info.kategori.length() > wKat) wKat = P->info.kategori.length();
            if ((int)teksHarga.length() > wHarga) wHarga = teksHarga.length();
            if ((int)teksStok.length() > wStok) wStok = teksStok.length();
            P = P->next;
        }

        int totalLebar = wId + wNama + wKat + wHarga + wStok + 12;
        string garis(totalLebar, '=');

        cout << garis << endl;
        cout << left << setw(wId) << "ID" << " | "
             << left << setw(wNama) << "NAMA PRODUK" << " | "
             << left << setw(wKat) << "KATEGORI" << " | "
             << left << setw(wHarga) << "HARGA" << " | "
             << left << setw(wStok) << "STOK" << endl;
        cout << garis << endl;

        P = LP.first;
        while (P != NULL) {
            string teksHarga = "Rp" + to_string(P->info.harga);
            cout << left << setw(wId) << P->info.idProduk << " | "
                 << left << setw(wNama) << P->info.namaProduk << " | "
                 << left << setw(wKat) << P->info.kategori << " | "
                 << left << setw(wHarga) << teksHarga << " | "
                 << left << setw(wStok) << P->info.stok << endl;
            P = P->next;
        }
        cout << garis << endl;
    }
}

void printProdukMundur(ListProduk LP) {
    if (isEmptyProduk(LP)) {
        cout << "Katalog produk masih kosong." << endl;
    } else {
        int wId = 2;
        int wNama = 11;
        int wKat = 8;
        int wHarga = 5;
        int wStok = 4;

        adrProduk P = LP.last;
        while (P != NULL) {
            string teksHarga = "Rp" + to_string(P->info.harga);
            string teksStok = to_string(P->info.stok);

            if ((int)P->info.idProduk.length() > wId) wId = P->info.idProduk.length();
            if ((int)P->info.namaProduk.length() > wNama) wNama = P->info.namaProduk.length();
            if ((int)P->info.kategori.length() > wKat) wKat = P->info.kategori.length();
            if ((int)teksHarga.length() > wHarga) wHarga = teksHarga.length();
            if ((int)teksStok.length() > wStok) wStok = teksStok.length();
            P = P->prev;
        }

        int totalLebar = wId + wNama + wKat + wHarga + wStok + 12;
        string judul = "KATALOG PRODUK DARI INPUT TERBARU (MUNDUR: LAST KE FIRST)";
        if ((int)judul.length() > totalLebar) totalLebar = judul.length();
        string garis(totalLebar, '=');

        cout << garis << endl;
        cout << judul << endl;
        cout << garis << endl;
        cout << left << setw(wId) << "ID" << " | "
             << left << setw(wNama) << "NAMA PRODUK" << " | "
             << left << setw(wKat) << "KATEGORI" << " | "
             << left << setw(wHarga) << "HARGA" << " | "
             << left << setw(wStok) << "STOK" << endl;
        cout << garis << endl;

        P = LP.last;
        while (P != NULL) {
            string teksHarga = "Rp" + to_string(P->info.harga);
            cout << left << setw(wId) << P->info.idProduk << " | "
                 << left << setw(wNama) << P->info.namaProduk << " | "
                 << left << setw(wKat) << P->info.kategori << " | "
                 << left << setw(wHarga) << teksHarga << " | "
                 << left << setw(wStok) << P->info.stok << endl;
            P = P->prev;
        }
        cout << garis << endl;
    }
}

void printProdukByKategori(ListProduk LP, string namaKat) {
    bool ada = false;
    adrProduk P = LP.first;
    cout << "=== PRODUK KATEGORI: " << namaKat << " ===" << endl;
    while (P != NULL) {
        if (P->parentKat != NULL && P->parentKat->namaKategori == namaKat) {
            cout << P->info.idProduk << " | "
                 << P->info.namaProduk << " | Rp"
                 << P->info.harga << " | Stok: "
                 << P->info.stok << endl;
            ada = true;
        }
        P = P->next;
    }
    if (!ada) {
        cout << "Belum ada produk pada kategori ini." << endl;
    }
}

void simpanProduk(ListProduk LP, string namaFile) {
    ofstream fileOut(namaFile.c_str());
    if (fileOut.is_open()) {
        adrProduk P = LP.first;
        while (P != NULL) {
            fileOut << P->info.idProduk << " "
                    << P->info.namaProduk << " "
                    << P->info.kategori << " "
                    << P->info.harga << " "
                    << P->info.stok << endl;
            P = P->next;
        }
        fileOut.close();
    }
}

void muatProduk(ListProduk &LP, ListKategori &LK, string namaFile) {
    ifstream fileIn(namaFile.c_str());
    if (!fileIn.is_open()) {
        infotypeProduk p1 = {"PRD-001", "Intel_Core_i5", "Processor", 3250000, 10};
        infotypeProduk p2 = {"PRD-002", "ASUS_B760M", "Motherboard", 2450000, 6};
        infotypeProduk p3 = {"PRD-003", "RAM_Kingston_16GB", "Memory", 950000, 20};
        infotypeProduk p4 = {"PRD-004", "SSD_Samsung_1TB", "Storage", 1450000, 5};
        infotypeProduk p5 = {"PRD-005", "DeepCool_AK400", "Cooler", 380000, 12};

        insertLastProduk(LP, alokasiProduk(p1, tambahAtauAmbilKategori(LK, p1.kategori)));
        insertLastProduk(LP, alokasiProduk(p2, tambahAtauAmbilKategori(LK, p2.kategori)));
        insertLastProduk(LP, alokasiProduk(p3, tambahAtauAmbilKategori(LK, p3.kategori)));
        insertLastProduk(LP, alokasiProduk(p4, tambahAtauAmbilKategori(LK, p4.kategori)));
        insertLastProduk(LP, alokasiProduk(p5, tambahAtauAmbilKategori(LK, p5.kategori)));

        simpanProduk(LP, namaFile);
        return;
    }

    infotypeProduk d;
    while (fileIn >> d.idProduk >> d.namaProduk >> d.kategori >> d.harga >> d.stok) {
        adrKategori K = tambahAtauAmbilKategori(LK, d.kategori);
        insertLastProduk(LP, alokasiProduk(d, K));
    }
    fileIn.close();
}

void clearListProduk(ListProduk &LP) {
    while (!isEmptyProduk(LP)) {
        adrProduk P = NULL;
        deleteLastProduk(LP, P);
        dealokasiProduk(P);
    }
}

void tambahBundling(adrProduk asal, adrProduk target) {
    if (asal == NULL || target == NULL || asal == target) {
        return;
    }
    adrBundling cek = asal->firstBundling;
    while (cek != NULL) {
        if (cek->produkRekomendasi == target) {
            return;
        }
        cek = cek->next;
    }
    adrBundling B = new elmBundling;
    B->produkRekomendasi = target;
    B->next = asal->firstBundling;
    asal->firstBundling = B;
}

void printBundling(adrProduk P) {
    if (P == NULL) return;
    cout << "Rekomendasi Bundling (MLL M-to-N) untuk " << P->info.namaProduk << ":" << endl;
    adrBundling B = P->firstBundling;
    if (B == NULL) {
        cout << "  - Belum ada rekomendasi bundling." << endl;
    } else {
        while (B != NULL) {
            adrProduk R = B->produkRekomendasi;
            cout << "  -> [" << R->info.idProduk << "] " << R->info.namaProduk
                 << " (Rp" << R->info.harga << ")" << endl;
            B = B->next;
        }
    }
}

void simpanBundling(ListProduk LP, string namaFile) {
    ofstream fileOut(namaFile.c_str());
    if (fileOut.is_open()) {
        adrProduk P = LP.first;
        while (P != NULL) {
            adrBundling B = P->firstBundling;
            while (B != NULL) {
                fileOut << P->info.idProduk << " "
                        << B->produkRekomendasi->info.idProduk << endl;
                B = B->next;
            }
            P = P->next;
        }
        fileOut.close();
    }
}

void muatBundling(ListProduk LP, string namaFile) {
    ifstream fileIn(namaFile.c_str());
    if (!fileIn.is_open()) {
        adrProduk p1 = cariProduk(LP, "PRD-001");
        adrProduk p2 = cariProduk(LP, "PRD-002");
        adrProduk p3 = cariProduk(LP, "PRD-003");
        if (p1 != NULL && p2 != NULL) {
            tambahBundling(p1, p2);
            tambahBundling(p2, p1);
        }
        if (p2 != NULL && p3 != NULL) {
            tambahBundling(p2, p3);
            tambahBundling(p3, p2);
        }
        simpanBundling(LP, namaFile);
        return;
    }

    string idAsal, idTarget;
    while (fileIn >> idAsal >> idTarget) {
        adrProduk asal = cariProduk(LP, idAsal);
        adrProduk target = cariProduk(LP, idTarget);
        if (asal != NULL && target != NULL) {
            tambahBundling(asal, target);
        }
    }
    fileIn.close();
}

void createQueue(QueuePelanggan &Q) {
    Q.head = NULL;
    Q.tail = NULL;
    Q.lastNomor = 0;
}

bool isEmptyQueue(QueuePelanggan Q) {
    return Q.head == NULL && Q.tail == NULL;
}

void enqueue(QueuePelanggan &Q, string namaPelanggan) {
    Q.lastNomor++;
    adrAntrean P = new elmAntrean;
    P->info.nomor = Q.lastNomor;
    P->info.namaPelanggan = namaPelanggan;
    P->next = NULL;
    P->prev = NULL;

    if (isEmptyQueue(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        P->prev = Q.tail;
        Q.tail->next = P;
        Q.tail = P;
    }
    cout << "Antrean A-" << Q.lastNomor << " (" << namaPelanggan << ") berhasil masuk." << endl;
}

void dequeue(QueuePelanggan &Q, infotypeAntrean &keluar, bool &berhasil) {
    if (isEmptyQueue(Q)) {
        berhasil = false;
        return;
    }
    adrAntrean P = Q.head;
    keluar = P->info;
    if (Q.head == Q.tail) {
        Q.head = NULL;
        Q.tail = NULL;
    } else {
        Q.head = Q.head->next;
        Q.head->prev = NULL;
        P->next = NULL;
    }
    delete P;
    berhasil = true;
}

void printQueue(QueuePelanggan Q) {
    if (isEmptyQueue(Q)) {
        cout << "Antrean pelanggan saat ini kosong." << endl;
        return;
    }
    cout << "=== DAFTAR ANTREAN PELANGGAN (FIFO) ===" << endl;
    adrAntrean P = Q.head;
    while (P != NULL) {
        cout << "A-" << P->info.nomor << " : " << P->info.namaPelanggan << endl;
        P = P->next;
    }
}

void clearQueue(QueuePelanggan &Q) {
    infotypeAntrean dummy;
    bool ok = true;
    while (ok) {
        dequeue(Q, dummy, ok);
    }
}

void createKeranjang(ListKeranjang &LC) {
    LC.first = NULL;
}

void tambahItemKeranjang(ListKeranjang &LC, infotypeItem item) {
    adrKeranjang P = LC.first;
    while (P != NULL) {
        if (P->info.idProduk == item.idProduk) {
            P->info.qty += item.qty;
            return;
        }
        P = P->next;
    }
    adrKeranjang baru = new elmKeranjang;
    baru->info = item;
    baru->next = NULL;
    if (LC.first == NULL) {
        LC.first = baru;
    } else {
        adrKeranjang Q = LC.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = baru;
    }
}

bool hapusItemKeranjang(ListKeranjang &LC, string idProduk, infotypeItem &terhapus) {
    adrKeranjang P = LC.first;
    adrKeranjang Prec = NULL;
    while (P != NULL && P->info.idProduk != idProduk) {
        Prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    terhapus = P->info;
    if (Prec == NULL) {
        LC.first = P->next;
    } else {
        Prec->next = P->next;
    }
    delete P;
    return true;
}

int hitungJumlahItemKeranjang(ListKeranjang LC) {
    int total = 0;
    adrKeranjang P = LC.first;
    while (P != NULL) {
        total += P->info.qty;
        P = P->next;
    }
    return total;
}

int hitungJenisItemKeranjang(ListKeranjang LC) {
    int jenis = 0;
    adrKeranjang P = LC.first;
    while (P != NULL) {
        jenis++;
        P = P->next;
    }
    return jenis;
}

long hitungSubtotalKeranjang(ListKeranjang LC) {
    long subtotal = 0;
    adrKeranjang P = LC.first;
    while (P != NULL) {
        subtotal += (P->info.harga * P->info.qty);
        P = P->next;
    }
    return subtotal;
}

void clearKeranjang(ListKeranjang &LC) {
    while (LC.first != NULL) {
        adrKeranjang P = LC.first;
        LC.first = LC.first->next;
        delete P;
    }
}

void printKeranjang(ListKeranjang LC) {
    if (LC.first == NULL) {
        cout << "Keranjang belanja masih kosong." << endl;
        return;
    }
    long subtotal = hitungSubtotalKeranjang(LC);
    cout << "========================================================" << endl;
    cout << "ID      | NAMA PRODUK          | QTY | HARGA     | TOTAL" << endl;
    cout << "========================================================" << endl;
    adrKeranjang P = LC.first;
    while (P != NULL) {
        long totalItem = P->info.harga * P->info.qty;
        cout << P->info.idProduk << " | "
             << P->info.namaProduk << " | "
             << P->info.qty << " | Rp"
             << P->info.harga << " | Rp"
             << totalItem << endl;
        P = P->next;
    }
    cout << "--------------------------------------------------------" << endl;
    cout << "Subtotal Sementara: Rp" << subtotal << endl;
    cout << "========================================================" << endl;
}

void createStack(StackAksi &S) {
    S.top = NULL;
}

bool isEmptyStack(StackAksi S) {
    return S.top == NULL;
}

void pushStack(StackAksi &S, infotypeAksi aksi) {
    adrStack P = new elmStack;
    P->info = aksi;
    P->next = S.top;
    S.top = P;
}

void popStack(StackAksi &S, infotypeAksi &aksi, bool &berhasil) {
    if (isEmptyStack(S)) {
        berhasil = false;
        return;
    }
    adrStack P = S.top;
    aksi = P->info;
    S.top = S.top->next;
    delete P;
    berhasil = true;
}

void clearStack(StackAksi &S) {
    while (!isEmptyStack(S)) {
        adrStack P = S.top;
        S.top = S.top->next;
        delete P;
    }
}

void undoAksi(ListKeranjang &LC, StackAksi &undoS, StackAksi &redoS) {
    infotypeAksi aksi;
    bool ok = false;
    popStack(undoS, aksi, ok);
    if (!ok) {
        cout << "Tidak ada aksi yang bisa di-Undo (Stack kosong)." << endl;
        return;
    }
    if (aksi.jenisAksi == "TAMBAH") {
        adrKeranjang P = LC.first;
        adrKeranjang Prec = NULL;
        while (P != NULL && P->info.idProduk != aksi.item.idProduk) {
            Prec = P;
            P = P->next;
        }
        if (P != NULL) {
            P->info.qty -= aksi.item.qty;
            if (P->info.qty <= 0) {
                if (Prec == NULL) LC.first = P->next;
                else Prec->next = P->next;
                delete P;
            }
        }
        pushStack(redoS, aksi);
        cout << "Undo berhasil: membatalkan tambah " << aksi.item.namaProduk << endl;
    } else if (aksi.jenisAksi == "HAPUS") {
        tambahItemKeranjang(LC, aksi.item);
        pushStack(redoS, aksi);
        cout << "Undo berhasil: mengembalikan " << aksi.item.namaProduk << " ke keranjang." << endl;
    }
}

void redoAksi(ListKeranjang &LC, StackAksi &undoS, StackAksi &redoS) {
    infotypeAksi aksi;
    bool ok = false;
    popStack(redoS, aksi, ok);
    if (!ok) {
        cout << "Tidak ada aksi yang bisa di-Redo (Stack kosong)." << endl;
        return;
    }
    if (aksi.jenisAksi == "TAMBAH") {
        tambahItemKeranjang(LC, aksi.item);
        pushStack(undoS, aksi);
        cout << "Redo berhasil: menambahkan kembali " << aksi.item.namaProduk << endl;
    } else if (aksi.jenisAksi == "HAPUS") {
        infotypeItem dummy;
        hapusItemKeranjang(LC, aksi.item.idProduk, dummy);
        pushStack(undoS, aksi);
        cout << "Redo berhasil: menghapus kembali " << aksi.item.namaProduk << endl;
    }
}

void createBST(adrBST &root) {
    root = NULL;
}

adrBST alokasiBST(adrProduk P) {
    adrBST B = new elmBST;
    B->keyId = P->info.idProduk;
    B->dataProduk = P;
    B->left = NULL;
    B->right = NULL;
    return B;
}

void insertBST(adrBST &root, adrProduk P) {
    if (root == NULL) {
        root = alokasiBST(P);
    } else if (P->info.idProduk < root->keyId) {
        insertBST(root->left, P);
    } else if (P->info.idProduk > root->keyId) {
        insertBST(root->right, P);
    }
}

adrProduk searchBST(adrBST root, string id) {
    if (root == NULL) {
        return NULL;
    }
    if (id == root->keyId) {
        return root->dataProduk;
    } else if (id < root->keyId) {
        return searchBST(root->left, id);
    } else {
        return searchBST(root->right, id);
    }
}

void inOrderBST(adrBST root) {
    if (root != NULL) {
        inOrderBST(root->left);
        adrProduk P = root->dataProduk;
        cout << P->info.idProduk << " | "
             << P->info.namaProduk << " | "
             << P->info.kategori << " | Rp"
             << P->info.harga << " | Stok: "
             << P->info.stok << endl;
        inOrderBST(root->right);
    }
}

void buildBSTFromList(adrBST &root, ListProduk LP) {
    clearBST(root);
    adrProduk P = LP.first;
    while (P != NULL) {
        insertBST(root, P);
        P = P->next;
    }
}

void clearBST(adrBST &root) {
    if (root != NULL) {
        clearBST(root->left);
        clearBST(root->right);
        delete root;
        root = NULL;
    }
}

adrProduk binarySearchOrderedArray(ListProduk LP, string id) {
    int n = 0;
    adrProduk P = LP.first;
    while (P != NULL) {
        n++;
        P = P->next;
    }
    if (n == 0) return NULL;

    adrProduk *tab = new adrProduk[n];
    int idx = 0;
    P = LP.first;
    while (P != NULL) {
        int j = idx - 1;
        while (j >= 0 && tab[j]->info.idProduk > P->info.idProduk) {
            tab[j + 1] = tab[j];
            j--;
        }
        tab[j + 1] = P;
        idx++;
        P = P->next;
    }

    int kiri = 0;
    int kanan = n - 1;
    adrProduk hasil = NULL;
    while (kiri <= kanan && hasil == NULL) {
        int tengah = (kiri + kanan) / 2;
        if (tab[tengah]->info.idProduk == id) {
            hasil = tab[tengah];
        } else if (id < tab[tengah]->info.idProduk) {
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }

    delete[] tab;
    return hasil;
}

void createListTransaksi(ListTransaksi &LT) {
    LT.first = NULL;
    LT.last = NULL;
    LT.lastNomor = 0;
}

void insertLastTransaksi(ListTransaksi &LT, adrTransaksi T) {
    if (LT.first == NULL) {
        LT.first = T;
        LT.last = T;
    } else {
        LT.last->next = T;
        LT.last = T;
    }
}

void cetakStruk(adrTransaksi T, string folderTransaksi) {
    if (T == NULL) return;

    cout << endl;
    cout << "========================================================" << endl;
    cout << "                 STRUK TECHSTOCK POS                    " << endl;
    cout << "========================================================" << endl;
    cout << "No. Transaksi : " << T->info.idTransaksi << endl;
    cout << "Kasir         : " << T->info.namaKasir << endl;
    cout << "Pelanggan     : " << T->info.namaPelanggan << endl;
    cout << "--------------------------------------------------------" << endl;
    cout << "ID      | NAMA PRODUK          | QTY | HARGA     | TOTAL" << endl;
    cout << "--------------------------------------------------------" << endl;
    adrKeranjang K = T->daftarItem;
    while (K != NULL) {
        long tot = K->info.harga * K->info.qty;
        cout << K->info.idProduk << " | "
             << K->info.namaProduk << " | "
             << K->info.qty << " | Rp"
             << K->info.harga << " | Rp"
             << tot << endl;
        K = K->next;
    }
    cout << "--------------------------------------------------------" << endl;
    cout << "Subtotal      : Rp" << T->info.subtotal << endl;
    cout << "Diskon (5%)   : Rp" << T->info.diskon << endl;
    cout << "DPP           : Rp" << T->info.dpp << endl;
    cout << "PPN (11%)     : Rp" << T->info.ppn << endl;
    cout << "GRAND TOTAL   : Rp" << T->info.grandTotal << endl;
    cout << "Uang Bayar    : Rp" << T->info.uangBayar << endl;
    cout << "Kembalian     : Rp" << T->info.kembalian << endl;
    cout << "========================================================" << endl;
    cout << "   Terima kasih telah berbelanja di TechStock POS!      " << endl;
    cout << "========================================================" << endl;

    string pathStruk = folderTransaksi + "/struk_" + T->info.idTransaksi + ".txt";
    ofstream fileOut(pathStruk.c_str());
    if (fileOut.is_open()) {
        fileOut << "========================================================" << endl;
        fileOut << "                 STRUK TECHSTOCK POS                    " << endl;
        fileOut << "========================================================" << endl;
        fileOut << "No. Transaksi : " << T->info.idTransaksi << endl;
        fileOut << "Kasir         : " << T->info.namaKasir << endl;
        fileOut << "Pelanggan     : " << T->info.namaPelanggan << endl;
        fileOut << "--------------------------------------------------------" << endl;
        K = T->daftarItem;
        while (K != NULL) {
            long tot = K->info.harga * K->info.qty;
            fileOut << K->info.idProduk << " | "
                    << K->info.namaProduk << " | "
                    << K->info.qty << " | Rp"
                    << K->info.harga << " | Rp"
                    << tot << endl;
            K = K->next;
        }
        fileOut << "--------------------------------------------------------" << endl;
        fileOut << "Subtotal      : Rp" << T->info.subtotal << endl;
        fileOut << "Diskon (5%)   : Rp" << T->info.diskon << endl;
        fileOut << "DPP           : Rp" << T->info.dpp << endl;
        fileOut << "PPN (11%)     : Rp" << T->info.ppn << endl;
        fileOut << "GRAND TOTAL   : Rp" << T->info.grandTotal << endl;
        fileOut << "Uang Bayar    : Rp" << T->info.uangBayar << endl;
        fileOut << "Kembalian     : Rp" << T->info.kembalian << endl;
        fileOut << "========================================================" << endl;
        fileOut.close();
        cout << "Struk berhasil disimpan ke " << pathStruk << endl;
    }
}

void simpanRiwayatTransaksi(ListTransaksi LT, string namaFile) {
    ofstream fileOut(namaFile.c_str());
    if (fileOut.is_open()) {
        adrTransaksi T = LT.first;
        while (T != NULL) {
            fileOut << T->info.idTransaksi << " "
                    << T->info.namaKasir << " "
                    << T->info.namaPelanggan << " "
                    << T->info.jumlahItem << " "
                    << T->info.subtotal << " "
                    << T->info.diskon << " "
                    << T->info.dpp << " "
                    << T->info.ppn << " "
                    << T->info.grandTotal << " "
                    << T->info.uangBayar << " "
                    << T->info.kembalian << endl;
            T = T->next;
        }
        fileOut.close();
    }
}

void muatRiwayatTransaksi(ListTransaksi &LT, string namaFile) {
    ifstream fileIn(namaFile.c_str());
    if (!fileIn.is_open()) {
        return;
    }

    infotypeTransaksi d;
    while (fileIn >> d.idTransaksi >> d.namaKasir >> d.namaPelanggan
                  >> d.jumlahItem >> d.subtotal >> d.diskon
                  >> d.dpp >> d.ppn >> d.grandTotal
                  >> d.uangBayar >> d.kembalian) {
        adrTransaksi T = new elmTransaksi;
        T->info = d;
        T->daftarItem = NULL;
        T->next = NULL;
        insertLastTransaksi(LT, T);
        LT.lastNomor++;
    }
    fileIn.close();
}

bool prosesCheckout(
    ListTransaksi &LT,
    ListProduk &LP,
    adrBST rootBST,
    ListKeranjang &LC,
    StackAksi &undoS,
    StackAksi &redoS,
    string namaKasir,
    string namaPelanggan,
    string fileProduk,
    string fileRiwayat
) {
    if (LC.first == NULL) {
        cout << "Checkout gagal: keranjang belanja masih kosong!" << endl;
        return false;
    }

    adrKeranjang cek = LC.first;
    while (cek != NULL) {
        adrProduk P = searchBST(rootBST, cek->info.idProduk);
        if (P == NULL || P->info.stok < cek->info.qty) {
            cout << "Checkout gagal: stok produk " << cek->info.idProduk << " tidak mencukupi!" << endl;
            return false;
        }
        cek = cek->next;
    }

    long subtotal = hitungSubtotalKeranjang(LC);
    int jenisItem = hitungJenisItemKeranjang(LC);
    int totalQty = hitungJumlahItemKeranjang(LC);

    long diskon = 0;
    if (jenisItem >= 3) {
        diskon = subtotal * 5 / 100;
    }
    long dpp = subtotal - diskon;
    long ppn = dpp * 11 / 100;
    long grandTotal = dpp + ppn;

    cout << endl;
    cout << "=== RINGKASAN PEMBAYARAN ===" << endl;
    cout << "Total Jenis Produk : " << jenisItem << endl;
    cout << "Total Qty Item     : " << totalQty << endl;
    cout << "Subtotal           : Rp" << subtotal << endl;
    if (diskon > 0) {
        cout << "Diskon Paket (5%)  : Rp" << diskon << " (Minimal 3 jenis komponen)" << endl;
    } else {
        cout << "Diskon Paket (5%)  : Rp0" << endl;
    }
    cout << "DPP                : Rp" << dpp << endl;
    cout << "PPN (11%)          : Rp" << ppn << endl;
    cout << "GRAND TOTAL        : Rp" << grandTotal << endl;

    long uangBayar;
    cout << "Masukkan Uang Tunai: Rp";
    cin >> uangBayar;

    if (uangBayar < grandTotal) {
        cout << "Pembayaran dibatalkan: uang tunai kurang dari Grand Total!" << endl;
        return false;
    }

    adrKeranjang K = LC.first;
    while (K != NULL) {
        adrProduk P = searchBST(rootBST, K->info.idProduk);
        if (P != NULL) {
            P->info.stok -= K->info.qty;
        }
        K = K->next;
    }
    simpanProduk(LP, fileProduk);

    LT.lastNomor++;
    string kodeNomor = to_string(LT.lastNomor);
    while ((int)kodeNomor.length() < 4) {
        kodeNomor = "0" + kodeNomor;
    }

    adrTransaksi T = new elmTransaksi;
    T->info.idTransaksi = "TRX-" + kodeNomor;
    T->info.namaKasir = namaKasir;
    T->info.namaPelanggan = namaPelanggan;
    T->info.jumlahItem = totalQty;
    T->info.subtotal = subtotal;
    T->info.diskon = diskon;
    T->info.dpp = dpp;
    T->info.ppn = ppn;
    T->info.grandTotal = grandTotal;
    T->info.uangBayar = uangBayar;
    T->info.kembalian = uangBayar - grandTotal;
    T->daftarItem = LC.first;
    T->next = NULL;

    LC.first = NULL;
    clearStack(undoS);
    clearStack(redoS);

    insertLastTransaksi(LT, T);
    simpanRiwayatTransaksi(LT, fileRiwayat);
    cetakStruk(T, "Transaksi");
    return true;
}

void printRiwayatTransaksi(ListTransaksi LT) {
    if (LT.first == NULL) {
        cout << "Belum ada riwayat transaksi." << endl;
        return;
    }
    cout << "======================================================================" << endl;
    cout << "NO. TRX  | KASIR        | PELANGGAN      | QTY | GRAND TOTAL" << endl;
    cout << "======================================================================" << endl;
    adrTransaksi T = LT.first;
    while (T != NULL) {
        cout << T->info.idTransaksi << " | "
             << left << setw(12) << T->info.namaKasir << " | "
             << left << setw(14) << T->info.namaPelanggan << " | "
             << setw(3) << T->info.jumlahItem << " | Rp"
             << T->info.grandTotal << endl;
        T = T->next;
    }
    cout << "======================================================================" << endl;
}

void printDanEksporLaporan(ListTransaksi LT, string namaFile) {
    int jumlahTrx = 0;
    int totalItem = 0;
    long totalSubtotal = 0;
    long totalDiskon = 0;
    long totalPPN = 0;
    long totalOmzet = 0;

    adrTransaksi T = LT.first;
    while (T != NULL) {
        jumlahTrx++;
        totalItem += T->info.jumlahItem;
        totalSubtotal += T->info.subtotal;
        totalDiskon += T->info.diskon;
        totalPPN += T->info.ppn;
        totalOmzet += T->info.grandTotal;
        T = T->next;
    }

    long rataRata = 0;
    if (jumlahTrx > 0) {
        rataRata = totalOmzet / jumlahTrx;
    }

    cout << endl;
    cout << "==========================================" << endl;
    cout << "      LAPORAN PENJUALAN TECHSTOCK POS     " << endl;
    cout << "==========================================" << endl;
    cout << "Jumlah Transaksi     : " << jumlahTrx << endl;
    cout << "Total Item Terjual   : " << totalItem << endl;
    cout << "Total Subtotal       : Rp" << totalSubtotal << endl;
    cout << "Total Diskon Paket   : Rp" << totalDiskon << endl;
    cout << "Total PPN (11%)      : Rp" << totalPPN << endl;
    cout << "Total Omzet          : Rp" << totalOmzet << endl;
    cout << "Rata-rata / Trx      : Rp" << rataRata << endl;
    cout << "==========================================" << endl;

    ofstream fileOut(namaFile.c_str());
    if (fileOut.is_open()) {
        fileOut << "==========================================" << endl;
        fileOut << "      LAPORAN PENJUALAN TECHSTOCK POS     " << endl;
        fileOut << "==========================================" << endl;
        fileOut << "Jumlah Transaksi     : " << jumlahTrx << endl;
        fileOut << "Total Item Terjual   : " << totalItem << endl;
        fileOut << "Total Subtotal       : Rp" << totalSubtotal << endl;
        fileOut << "Total Diskon Paket   : Rp" << totalDiskon << endl;
        fileOut << "Total PPN (11%)      : Rp" << totalPPN << endl;
        fileOut << "Total Omzet          : Rp" << totalOmzet << endl;
        fileOut << "Rata-rata / Trx      : Rp" << rataRata << endl;
        fileOut << "==========================================" << endl;
        fileOut.close();
        cout << "Laporan berhasil diekspor ke " << namaFile << endl;
    }
}

void clearListTransaksi(ListTransaksi &LT) {
    while (LT.first != NULL) {
        adrTransaksi T = LT.first;
        LT.first = LT.first->next;
        adrKeranjang K = T->daftarItem;
        while (K != NULL) {
            adrKeranjang hapusK = K;
            K = K->next;
            delete hapusK;
        }
        delete T;
    }
    LT.last = NULL;
}
