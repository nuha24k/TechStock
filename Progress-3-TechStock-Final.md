# Dokumentasi Akhir (100% Selesai) — TechStock POS

**Mata Kuliah:** Struktur Data (`CDK2AAB4`)  
**Dosen Pengampu:** Bapak Rakhmad Maulidi, S.Kom., M.Kom  
**Kelompok 2 (S1IF-13):**
1. Yudwitama Ahlan Putra H.B (`109082530016`)
2. Sofwan Nuha Al Faruq (`109082500032`)
3. Rachma Agustina Yassin (`109082500046`)
4. Zhafif Iqbal Kurniawan (`109082500051`)

## 1. Flowchart Checkpoint Proyek TechStock POS (100% Selesai)

Seluruh *checkpoint* dari **Tahap Awal**, **Progress 1**, **Progress 2**, hingga **Progress 3 / Final (100%)** kini telah selesai diimplementasikan dan ditandai dengan warna terang:

```mermaid
flowchart TD
    MULAI(["MULAI PROYEK TECHSTOCK POS"])
    EVAL["TAHAP AWAL · SELESAI<br/>Evaluasi Proposal & Pemisahan ADT (.h, .cpp, main.cpp)"]
    P1["PROGRESS 1 · 45% · SELESAI<br/>• SLL Login & Role ADMIN/KASIR (Akun/akun.txt)<br/>• DLL Katalog Produk Maju/Mundur (Produk/produk.txt)<br/>• Sequential Search & Tambah User oleh Admin"]
    P2["PROGRESS 2 · 90% · SELESAI<br/>• MLL 1-to-N (Kategori → Produk) & Filter Nomor<br/>• MLL M-to-N (Bundling 2 Arah + Produk/bundling.txt)<br/>• Queue Antrean Pelanggan (FIFO)<br/>• Keranjang & Dual-Stack Undo/Redo (LIFO)<br/>• BST Search, Inorder Traversal & Binary Search Ordered Array"]
    P3_CK["PROGRESS 3 · 100% · SELESAI<br/>• Checkout Tunai (Diskon Paket 5%, PPN 11%, Potong Stok)<br/>• Cetak Struk Layar & File Transaksi/struk_TRX-XXXX.txt<br/>• Riwayat Transaksi (SLL) & Transaksi/riwayat.txt<br/>• Laporan Penjualan & Ekspor laporan_penjualan.txt<br/>• Restock Produk Admin & Dealokasi Memori Penuh"]
    FINISH(["SELESAI 100% · SIAP DEMO UAS"])

    MULAI --> EVAL --> P1 --> P2 --> P3_CK --> FINISH

    classDef selesai fill:#E0F7FA,stroke:#00838F,stroke-width:2.5px,color:#00251A;
    classDef badge fill:#0F766E,stroke:#0F766E,stroke-width:3px,color:#FFFFFF;

    class MULAI,FINISH badge;
    class EVAL,P1,P2,P3_CK selesai;
```

## 2. Daftar Penyempurnaan & Fitur Akhir (Progress 3 — 100%)

1. **Perbaikan Filter Kategori (Menu 4):** Input sudah diperbaiki menjadi pemilihan berbasis **nomor urut kategori** (`Pilih Nomor Kategori:`) dan tidak lagi memunculkan dua prompt sekaligus.
2. **Kompatibilitas / Bundling 2 Arah + Persistensi (`Produk/bundling.txt`):** Saat Admin menghubungkan dua produk (Menu 8 $\rightarrow$ 2), relasi ditambahkan **dua arah** (`A -> B` dan `B -> A`) dan langsung disimpan permanen ke `Produk/bundling.txt`.
3. **Restock Produk Existing (Admin — Menu 6):** Admin dapat menambah stok barang yang sudah ada berdasarkan pencarian cepat BST (`searchBST`) dan langsung memperbarui `Produk/produk.txt`.
4. **Checkout Pembayaran Tunai & Potong Stok Otomatis (Kasir — Menu 6 $\rightarrow$ 6):**
   - Validasi keranjang tidak kosong dan validasi ulang stok produk.
   - Perhitungan otomatis **Subtotal**, **Diskon Paket Rakit PC 5%** (jika keranjang berisi minimal 3 jenis komponen berbeda), **DPP**, **PPN 11%**, **Grand Total**, dan **Kembalian**.
   - Pengurangan stok otomatis di katalog dan pembaruan `Produk/produk.txt`.
   - Pemindahan kepemilikan node keranjang (`LC.first`) langsung ke simpul **Singly Linked List `ListTransaksi`** (`T->daftarItem`), lalu pengosongan `undoStack` dan `redoStack`.
5. **Cetak Struk & Persistensi Riwayat (`Transaksi/`):**
   - Struk dicetak ke layar CLI dan diekspor ke `Transaksi/struk_TRX-XXXX.txt`.
   - Ringkasan seluruh transaksi disimpan ke `Transaksi/riwayat.txt` agar tidak hilang saat aplikasi ditutup.
6. **Laporan Penjualan & Ekspor `.txt` (Admin — Menu 9):**
   - Menampilkan tabel riwayat transaksi (`printRiwayatTransaksi`) serta ringkasan **Jumlah Transaksi, Total Item Terjual, Subtotal, Diskon, PPN, Omzet, dan Rata-rata per Transaksi**, sekaligus mengekspornya ke `Transaksi/laporan_penjualan.txt`.
7. **Pembersihan Memori Penuh (Zero Leak Guardrail):** Saat keluar aplikasi (`0. Keluar Aplikasi`), seluruh struktur data dinamis dibebaskan (`clearKeranjang`, `clearStack`, `clearQueue`, `clearListTransaksi`, `clearBST`, `clearListProduk`, `clearListKategori`, dan `clearListAkun`).

## 3. Cara Kompilasi & Menjalankan (Windows 11 PowerShell)

```powershell
cd TechStock-Final
g++ Source-Code\techstock.cpp Source-Code\main.cpp -o App\TechStock-Final.exe
cd App
.\TechStock-Final.exe
```

## 4. Pembagian Tugas Presentasi Akhir (4 Orang)

* **Ahlan (`main.cpp` & `techstock.h`):** Alur penuh aplikasi, pembagian *role* `ADMIN` vs `KASIR`, arsitektur ADT, serta pembersihan memori penuh saat keluar.
* **Sofwan (MLL 1-to-N & M-to-N):** Relasi kategori induk (`ListKategori`), filter berdasarkan nomor kategori, serta kompatibilitas *bundling* 2 arah dan file `bundling.txt`.
* **Rachma (Queue, Keranjang, Dual-Stack & Checkout):** Antrean FIFO (`enqueue`/`dequeue`), keranjang + *Undo/Redo* LIFO, serta alur *Checkout* (diskon 5%, PPN 11%, potong stok, dan cetak struk `.txt`).
* **Zhafif (BST, Binary Search, Riwayat & Laporan):** Perbandingan `searchBST` vs `binarySearchOrderedArray`, `inOrderBST`, serta `ListTransaksi` dan ekspor `laporan_penjualan.txt`.
