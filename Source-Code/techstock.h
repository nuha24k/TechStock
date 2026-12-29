#ifndef TECHSTOCK_H
#define TECHSTOCK_H

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

typedef struct elmAkun *adrAkun;
typedef struct elmKategori *adrKategori;
typedef struct elmBundling *adrBundling;
typedef struct elmProduk *adrProduk;
typedef struct elmAntrean *adrAntrean;
typedef struct elmKeranjang *adrKeranjang;
typedef struct elmStack *adrStack;
typedef struct elmBST *adrBST;
typedef struct elmTransaksi *adrTransaksi;

struct infotypeAkun {
    string username;
    string password;
    string role;
    string nama;
};

struct elmAkun {
    infotypeAkun info;
    adrAkun next;
};

struct ListAkun {
    adrAkun first;
};

struct elmKategori {
    string namaKategori;
    adrKategori next;
};

struct ListKategori {
    adrKategori first;
};

struct elmBundling {
    adrProduk produkRekomendasi;
    adrBundling next;
};

struct infotypeProduk {
    string idProduk;
    string namaProduk;
    string kategori;
    long harga;
    int stok;
};

struct elmProduk {
    infotypeProduk info;
    adrKategori parentKat;
    adrBundling firstBundling;
    adrProduk next;
    adrProduk prev;
};

struct ListProduk {
    adrProduk first;
    adrProduk last;
};

struct infotypeAntrean {
    int nomor;
    string namaPelanggan;
};

struct elmAntrean {
    infotypeAntrean info;
    adrAntrean next;
    adrAntrean prev;
};

struct QueuePelanggan {
    adrAntrean head;
    adrAntrean tail;
    int lastNomor;
};

struct infotypeItem {
    string idProduk;
    string namaProduk;
    long harga;
    int qty;
};

struct elmKeranjang {
    infotypeItem info;
    adrKeranjang next;
};

struct ListKeranjang {
    adrKeranjang first;
};

struct infotypeAksi {
    string jenisAksi;
    infotypeItem item;
};

struct elmStack {
    infotypeAksi info;
    adrStack next;
};

struct StackAksi {
    adrStack top;
};

struct elmBST {
    string keyId;
    adrProduk dataProduk;
    adrBST left;
    adrBST right;
};

struct infotypeTransaksi {
    string idTransaksi;
    string namaKasir;
    string namaPelanggan;
    int jumlahItem;
    long subtotal;
    long diskon;
    long dpp;
    long ppn;
    long grandTotal;
    long uangBayar;
    long kembalian;
};

struct elmTransaksi {
    infotypeTransaksi info;
    adrKeranjang daftarItem;
    adrTransaksi next;
};

struct ListTransaksi {
    adrTransaksi first;
    adrTransaksi last;
    int lastNomor;
};

void createListAkun(ListAkun &LA);
adrAkun alokasiAkun(string user, string pass, string role, string nama);
void insertLastAkun(ListAkun &LA, adrAkun P);
adrAkun cariAkun(ListAkun LA, string user, string pass);
adrAkun cariUsername(ListAkun LA, string user);
void printAkun(ListAkun LA);
void simpanAkun(ListAkun LA, string namaFile);
void muatAkun(ListAkun &LA, string namaFile);
void clearListAkun(ListAkun &LA);

void createListKategori(ListKategori &LK);
adrKategori alokasiKategori(string namaKat);
adrKategori cariKategori(ListKategori LK, string namaKat);
adrKategori tambahAtauAmbilKategori(ListKategori &LK, string namaKat);
void printKategori(ListKategori LK);
void clearListKategori(ListKategori &LK);

void createListProduk(ListProduk &LP);
adrProduk alokasiProduk(infotypeProduk data, adrKategori kat);
void dealokasiProduk(adrProduk &P);
bool isEmptyProduk(ListProduk LP);
void insertLastProduk(ListProduk &LP, adrProduk P);
void deleteLastProduk(ListProduk &LP, adrProduk &P);
adrProduk cariProduk(ListProduk LP, string id);
void printProdukMaju(ListProduk LP);
void printProdukMundur(ListProduk LP);
void printProdukByKategori(ListProduk LP, string namaKat);
void simpanProduk(ListProduk LP, string namaFile);
void muatProduk(ListProduk &LP, ListKategori &LK, string namaFile);
void clearListProduk(ListProduk &LP);

void tambahBundling(adrProduk asal, adrProduk target);
void printBundling(adrProduk P);
void simpanBundling(ListProduk LP, string namaFile);
void muatBundling(ListProduk LP, string namaFile);

void createQueue(QueuePelanggan &Q);
bool isEmptyQueue(QueuePelanggan Q);
void enqueue(QueuePelanggan &Q, string namaPelanggan);
void dequeue(QueuePelanggan &Q, infotypeAntrean &keluar, bool &berhasil);
void printQueue(QueuePelanggan Q);
void clearQueue(QueuePelanggan &Q);

void createKeranjang(ListKeranjang &LC);
void tambahItemKeranjang(ListKeranjang &LC, infotypeItem item);
bool hapusItemKeranjang(ListKeranjang &LC, string idProduk, infotypeItem &terhapus);
int hitungJumlahItemKeranjang(ListKeranjang LC);
int hitungJenisItemKeranjang(ListKeranjang LC);
long hitungSubtotalKeranjang(ListKeranjang LC);
void clearKeranjang(ListKeranjang &LC);
void printKeranjang(ListKeranjang LC);

void createStack(StackAksi &S);
bool isEmptyStack(StackAksi S);
void pushStack(StackAksi &S, infotypeAksi aksi);
void popStack(StackAksi &S, infotypeAksi &aksi, bool &berhasil);
void clearStack(StackAksi &S);
void undoAksi(ListKeranjang &LC, StackAksi &undoS, StackAksi &redoS);
void redoAksi(ListKeranjang &LC, StackAksi &undoS, StackAksi &redoS);

void createBST(adrBST &root);
adrBST alokasiBST(adrProduk P);
void insertBST(adrBST &root, adrProduk P);
adrProduk searchBST(adrBST root, string id);
void inOrderBST(adrBST root);
void buildBSTFromList(adrBST &root, ListProduk LP);
void clearBST(adrBST &root);

adrProduk binarySearchOrderedArray(ListProduk LP, string id);

void createListTransaksi(ListTransaksi &LT);
void insertLastTransaksi(ListTransaksi &LT, adrTransaksi T);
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
);
void cetakStruk(adrTransaksi T, string folderTransaksi);
void simpanRiwayatTransaksi(ListTransaksi LT, string namaFile);
void muatRiwayatTransaksi(ListTransaksi &LT, string namaFile);
void printRiwayatTransaksi(ListTransaksi LT);
void printDanEksporLaporan(ListTransaksi LT, string namaFile);
void clearListTransaksi(ListTransaksi &LT);

#endif
