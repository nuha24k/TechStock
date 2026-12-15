# Dokumentasi & Bedah Kode Progress 2 (90%) — TechStock POS

**Mata Kuliah:** Struktur Data (`CDK2AAB4`)  
**Dosen Pengampu:** Bapak Rakhmad Maulidi, S.Kom., M.Kom  
**Kelompok 2 (S1IF-13):**
1. Yudwitama Ahlan Putra H.B (`109082530016`)
2. Sofwan Nuha Al Faruq (`109082500032`)
3. Rachma Agustina Yassin (`109082500046`)
4. Zhafif Iqbal Kurniawan (`109082500051`)

## 1. Flowchart Checkpoint Proyek TechStock POS (Status Progress 2 — 90%)

Diagram *flowchart* berikut memetakan perkembangan **TechStock POS** melanjutkan fondasi dari **Progress 1**:
* **Kotak Warna Terang (Aktif / Selesai):** **Tahap Awal**, **Progress 1 (45%)**, dan **Progress 2 (90%)** yang kini telah selesai diimplementasikan (Multi-Linked List 1-to-N & M-to-N, Queue Antrean FIFO, Keranjang & Dual-Stack Undo/Redo LIFO, serta BST & Binary Search Ordered Array).
* **Kotak Warna Gelap (Belum Dikerjakan):** **Progress 3 / Tahap Akhir (100%)** yang mencakup *Checkout* pembayaran tunai, cetak struk `.txt`, laporan penjualan harian, dan pengujian *boundary*.

```mermaid
flowchart TD
    MULAI(["MULAI PROYEK TECHSTOCK POS"])
    EVAL["TAHAP AWAL · SELESAI<br/>Evaluasi Proposal & Pemisahan ADT"]
    P1["PROGRESS 1 · 45% · SELESAI<br/>• SLL Login & Role ADMIN/KASIR (Akun/akun.txt)<br/>• DLL Katalog Produk Maju/Mundur (Produk/produk.txt)<br/>• Sequential Search & Tambah User oleh Admin"]
    P2_MLL["PROGRESS 2 · 90% · AKTIF<br/>1. Multi-Linked List (MLL)<br/>• 1-to-N: Kategori Induk → Produk<br/>• M-to-N: Relasi Rekomendasi Bundling"]
    P2_Q["2. Queue Pelanggan (FIFO)<br/>• Ambil Antrean (enqueue di Tail)<br/>• Panggil Pelanggan (dequeue di Head)"]
    P2_S["3. Keranjang & Dual-Stack (LIFO)<br/>• SLL Keranjang Belanja Aktif<br/>• Undo & Redo Aksi Input Kasir (push/pop)"]
    P2_BST["4. Pencarian Cepat & Terurut<br/>• Binary Search Tree (searchBST & inOrderBST)<br/>• Binary Search pada Ordered Array (O(log N))"]
    P3["PROGRESS 3 · 100% · BELUM DIKERJAKAN<br/>• Checkout tunai (diskon 5%, PPN 11%, potong stok)<br/>• Cetak struk transaksi (.txt)<br/>• Riwayat & laporan penjualan harian<br/>• Uji akhir & bebas memory leak"]
    FINISH(["SIAP DEMO UAS 100%"])

    MULAI --> EVAL --> P1 --> P2_MLL --> P2_Q --> P2_S --> P2_BST -.-> P3 --> FINISH

    classDef terangAktif fill:#E0F7FA,stroke:#00838F,stroke-width:2.5px,color:#00251A;
    classDef mulai fill:#0F766E,stroke:#0F766E,stroke-width:3px,color:#FFFFFF;
    classDef gelapBelum fill:#1E293B,stroke:#475569,stroke-width:2px,color:#CBD5E1;

    class MULAI mulai;
    class EVAL,P1,P2_MLL,P2_Q,P2_S,P2_BST terangAktif;
    class P3,FINISH gelapBelum;
```

## 2. Pembagian Tugas Presentasi Kelompok (4 Orang) untuk Progress 2

Agar penyampaian materi saat presentasi atau video demo tetap terstruktur dan adil:
* **Anggota 1 (Ahlan):** Menjelaskan pembaruan `techstock.h` dan alur integrasi menu di `main.cpp` (pemisahan menu khusus `ADMIN` dan menu transaksi `KASIR`).
* **Anggota 2 (Sofwan):** Menjelaskan **Multi-Linked List (MLL)** relasi *1-to-N* (`ListKategori` ke `elmProduk->parentKat` untuk filter kategori) dan relasi *M-to-N* (`elmBundling` pada `firstBundling` untuk rekomendasi paket komponen — **Slide 06**).
* **Anggota 3 (Rachma):** Menjelaskan **Queue Pelanggan (FIFO)** (`enqueue` di `tail`, `dequeue` di `head` — **Slide 05**) dan **Keranjang + Dual-Stack Undo/Redo (LIFO)** (`pushStack`, `popStack`, `undoAksi`, `redoAksi` — **Slide 04**).
* **Anggota 4 (Zhafif):** Menjelaskan **Binary Search Tree (BST)** (`insertBST`, `searchBST`, `inOrderBST` untuk tampilan terurut ID otomatis — **Slide 07**) serta perbandingan langsungnya dengan **Binary Search pada Ordered Array** (`binarySearchOrderedArray` — **Slide 02**).

## 3. Penjelasan Konsep Struktur Data Baru di Progress 2 & Analogi Awam

### A. Multi-Linked List (MLL) — Relasi 1-to-N & M-to-N (**Slide 06**)
* **Implementasi di Kode:**
  * **1-to-N (Kategori ke Produk):** `ListKategori` menyimpan simpul kategori (`Processor`, `Motherboard`, `Memory`, `Storage`). Setiap simpul `elmProduk` memiliki pointer `parentKat` yang menunjuk langsung ke simpul kategori induknya, sehingga fitur *Filter Produk per Kategori* berjalan rapi tanpa duplikasi nama kategori.
  * **M-to-N (Rekomendasi Bundling):** Setiap `elmProduk` memiliki sub-list `firstBundling` berisi simpul `elmBundling` yang menunjuk ke produk pasangan yang kompatibel (misal `PRD-001` Intel Core i5 terhubung ke `PRD-002` ASUS B760M). Saat kasir memasukkan barang ke keranjang, sistem otomatis menampilkan rekomendasi pasangannya.
* **Analogi Awam:** Relasi *1-to-N* ibarat rak toko yang mengelompokkan barang ke rak induknya (Rak Processor, Rak RAM), sedangkan relasi *M-to-N* ibarat catatan stiker rekomendasi di kotak prosesor yang bertuliskan "cocok dipasangkan dengan Motherboard B760M".

### B. Queue Pelanggan FIFO (**Slide 05**)
* **Implementasi di Kode:** `QueuePelanggan` direpresentasikan menggunakan Doubly Linked List dengan pointer `head` (depan) dan `tail` (belakang). Pelanggan baru masuk dari belakang melalui `enqueue()` dalam waktu **$O(1)$**, dan kasir memanggil pelanggan paling depan melalui `dequeue()` dalam waktu **$O(1)$**.
* **Analogi Awam:** Ibarat antrean kasir supermarket fisik: orang yang datang paling awal berdiri di posisi `head` dan dilayani lebih dulu, sedangkan yang baru datang otomatis mengambil nomor antrean dan berdiri di belakang `tail`.

### C. Keranjang Belanja (`ListKeranjang`) & Dual-Stack Undo/Redo (**Slide 04**)
* **Implementasi di Kode:** Setiap kali kasir menambah atau menghapus item di `ListKeranjang`, sistem mencatat riwayat aksi tersebut ke `undoStack` lewat `pushStack()` ($O(1)$) dan mengosongkan `redoStack`. Jika kasir salah input, `undoAksi()` mengambil aksi teratas (`popStack`) dari `undoStack`, membalikkan efeknya di keranjang, lalu memindahkannya ke `redoStack`.
* **Analogi Awam:** Ibarat tumpukan piring di meja dapur (*Last-In First-Out*): aksi yang paling terakhir ditaruh di paling atas tumpukan `undoStack` adalah aksi pertama yang diambil dan dibatalkan ketika tombol *Undo* ditekan.

### D. Binary Search Tree (BST) & Binary Search pada Ordered Array (**Slide 07 & Slide 02**)
* **Implementasi di Kode:**
  * **BST (`elmBST`):** Setiap node memiliki key `idProduk` serta cabang `left` (ID lebih kecil) dan `right` (ID lebih besar). Fungsi `searchBST()` menelusuri pohon secara rekursif ($O(\log N)$ rata-rata), dan `inOrderBST()` mencetak seluruh produk terurut dari ID terkecil ke terbesar secara otomatis.
  * **Binary Search Ordered Array (`binarySearchOrderedArray`):** Mengonversi sementara pointer produk ke array dinamis terurut (`adrProduk *tab`), lalu membelah ruang pencarian menjadi dua bagian lewat indeks tengah `(kiri + kanan) / 2` dalam **$O(\log N)$**, kemudian membebaskan kembali memori array sementara dengan `delete[] tab`.
* **Analogi Awam:** Mencari ID produk di BST atau *Ordered Array* ibarat mencari kata di kamus cetak: kita langsung membuka halaman tengah, lalu membuang separuh bagian yang tidak sesuai alih-alih membaca halaman satu per satu dari awal (*Sequential Search*).
