<p align="center">
  <img src="Assets/logo.png" alt="TechStock logo" width="150">
</p>

<h1 align="center">TechStock</h1>

<p align="center">
  <b>A command line point of sale (cashier) app for a computer parts store, written in C++.</b><br>
  Each store task, such as browsing products, serving the customer line, or undoing a cart mistake,
  runs on a classic data structure built by hand with pointers.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/language-C%2B%2B-00599C?logo=cplusplus&logoColor=white" alt="Language: C++">
  <img src="https://img.shields.io/badge/interface-CLI-3B4252" alt="Interface: CLI">
  <img src="https://img.shields.io/badge/compiler-g%2B%2B%20(MinGW)-5B8DEF" alt="Compiler: g++ (MinGW)">
  <img src="https://img.shields.io/badge/OS-Windows%2010%20%2F%2011-0078D6?logo=windows&logoColor=white" alt="OS: Windows 10 / 11">
  <img src="https://img.shields.io/badge/course-Struktur%20Data%20CDK2AAB4-C8102E" alt="Course: Struktur Data CDK2AAB4">
  <img src="https://img.shields.io/badge/status-completed%20(100%25)-2E8B57" alt="Status: completed (100%)">
</p>

<p align="center">
  <a href="#about-the-project">About</a> ·
  <a href="#features">Features</a> ·
  <a href="#data-structures-inside">Data structures</a> ·
  <a href="#how-it-works">How it works</a> ·
  <a href="#getting-started">Getting started</a> ·
  <a href="#using-the-app">Usage</a> ·
  <a href="#data-files">Data files</a> ·
  <a href="#project-structure">Project structure</a> ·
  <a href="#team">Team</a>
</p>

---

## About the Project

TechStock is the final project for the **Data Structures (Struktur Data, CDK2AAB4)** course at **Telkom University**. It simulates the cashier counter of a small store that sells computer parts such as processors, motherboards, RAM, and SSDs.

The app runs in a terminal window. There are no buttons or windows to click: you type a menu number, press Enter, and the app answers in text. For a course project this keeps the focus where it belongs, on how the data is stored and moved around behind each menu.

Two kinds of users can log in:

| Role | What they do |
|---|---|
| **ADMIN** | Manages the store: adds products, restocks, links compatible parts, reads the sales report, and creates new user accounts. |
| **KASIR** (cashier) | Serves customers: manages the customer line, fills the shopping cart, undoes mistakes, takes cash payment, and prints the receipt. |

> [!NOTE]
> The app's menus and messages are written in Indonesian (for example `Lihat Katalog Produk` means "View Product Catalog"). This README explains every menu in English.

## Features

### For everyone who logs in

- View the product catalog from oldest to newest entry, or from newest to oldest.
- Find a product by its ID (for example `PRD-001`) using a Binary Search Tree or a binary search on a sorted array, and compare the two.
- List all products sorted by ID.
- Filter products by category (Processor, Motherboard, Memory, and so on) by picking the category number.
- See "goes well with" suggestions for a product, such as a motherboard that fits a processor.

### Admin menu

- Add a new product. The product is saved to file and added to the search tree right away.
- Restock an existing product by entering how many units arrived.
- Delete the last product in the catalog.
- Add a new category, or link two products as compatible. Links work both ways and are saved to file.
- Read the transaction history and the sales report, then export the report to a `.txt` file.
- View all user accounts and create new ADMIN or KASIR accounts.

### Cashier menu

- Give a customer a queue number and call the next customer in line (first come, first served).
- Add items to the cart. The app checks stock and shows compatible products after each item.
- Remove items from the cart.
- **Undo** the last cart action and **Redo** it again if needed.
- Check out with cash. The app works out the discount, tax, total, and change, lowers the stock, and prints a receipt on screen and to a `.txt` file.
- View the transaction history.

### Behind the scenes

- Accounts, products, compatibility links, and transaction history are saved to text files, so data stays after the app closes.
- When you choose **Keluar Aplikasi** (Exit), the app frees every piece of memory it allocated before closing.

## Data Structures Inside

The whole point of TechStock is to show that each store problem has a data structure that fits it. Here is every structure used, where it lives in the code, and a simple way to picture it.

| Data structure | Used for | Why this structure | Picture it as |
|---|---|---|---|
| **Singly Linked List** | User accounts (`ListAkun`), categories (`ListKategori`), shopping cart (`ListKeranjang`), transaction history (`ListTransaksi`) | Grows one item at a time and is read from front to back. No fixed size needed. | A chain of paper clips |
| **Doubly Linked List** | Product catalog (`ListProduk`, with `first`, `last`, `next`, `prev`) | Lets the catalog be shown forward and backward, and removes the last product instantly through `last`. | A train you can walk through in either direction |
| **Multi Linked List, 1-to-N** | Each product's `parentKat` pointer points to its category | Many products share one category, and the category name is stored only once. | Products sitting on a labeled shelf |
| **Multi Linked List, M-to-N** | Each product keeps its own list `firstBundling` of compatible products | One product can match many others, and each of those can match many more. Links are added in both directions. | A "fits with" sticker on each box |
| **Queue** (linked, `head` and `tail`) | Customer line (`QueuePelanggan`) | First In, First Out: whoever came first is served first. Joining and leaving the line are both instant. | The line at a supermarket checkout |
| **Stack** (two of them) | `undoStack` and `redoStack` for cart actions | Last In, First Out: the most recent action is the first one to undo. | A pile of plates: you take from the top |
| **Binary Search Tree** | Product index by ID (`elmBST`) | Each step goes left (smaller ID) or right (bigger ID), so most searches skip large parts of the catalog. Reading it in order gives a sorted list for free. | A higher-or-lower guessing game |
| **Sorted array + binary search** | `binarySearchOrderedArray` | Shows the classic binary search, which needs direct access to the middle item. The array is built, searched, then freed. | Opening a dictionary in the middle |
| **Sequential search** | Looking up accounts, products by ID in the list, and categories | The simplest search: check items one by one from the start. Works on any linked list. | Reading a list from top to bottom |

### How fast is each operation?

"n" is the number of items. `O(1)` means the time stays the same no matter how many items there are. `O(n)` means the time grows with the number of items. `O(log n)` grows very slowly, because the search space is cut in half at each step.

| Operation in TechStock | Structure | Time |
|---|---|---|
| Add a product to the end of the catalog | Doubly Linked List (`insertLastProduk`) | `O(1)` |
| Delete the last product | Doubly Linked List (`deleteLastProduk`) | `O(1)` |
| Find a product by ID, one by one | Sequential search (`cariProduk`) | `O(n)` |
| Find a product by ID with the tree | BST (`searchBST`) | `O(log n)` on average, `O(n)` in the worst case |
| Find a product by ID in a sorted array | Binary search | `O(log n)` for the search itself* |
| Join or leave the customer line | Queue (`enqueue`, `dequeue`) | `O(1)` |
| Save or undo an action | Stack (`pushStack`, `popStack`) | `O(1)` |
| Filter products by category | Multi Linked List, 1-to-N | `O(n)` |
| Add an item to the cart | Singly Linked List | `O(n)` (checks if the item is already in the cart) |

\*The sorted array is rebuilt with insertion sort before each search, which costs extra time. That is why the app uses the BST for everyday lookups such as adding items to the cart and restocking, while the array version is kept as a side-by-side comparison.

### Good habits followed in the code

- **Separate files for each job (ADT).** `techstock.h` only declares the data types and function names, `techstock.cpp` holds the actual logic, and `main.cpp` only handles the menus.
- **Unlink first, free later.** Delete functions detach an element from the list and hand it back. Memory is released in a separate step, so no element is lost by accident.
- **Special cases handled.** Empty lists and lists with a single element (where `first == last`) get their own branches, so the app never follows a pointer that is already `NULL`.
- **No stack underflow.** The app checks that a stack is not empty before taking anything from it. If there is nothing to undo, it tells you so.
- **Full cleanup on exit.** `clearKeranjang`, `clearStack`, `clearQueue`, `clearListTransaksi`, `clearBST`, `clearListProduk`, `clearListKategori`, and `clearListAkun` run before the program ends.

## How It Works

### Overall flow

```mermaid
flowchart TD
    A(["Start app"]) --> B["Load accounts, products, compatibility links, and history from text files"]
    B --> C["Build the Binary Search Tree from the product list"]
    C --> D{"Main screen"}
    D -- "1. Login" --> E{"Check username and password"}
    E -- "Wrong" --> D
    E -- "ADMIN" --> F["Admin menu: products, restock, categories, links, reports, users"]
    E -- "KASIR" --> G["Cashier menu: queue, cart, undo/redo, checkout, history"]
    F -- "0. Logout" --> D
    G -- "0. Logout" --> D
    D -- "0. Exit" --> H["Free all memory"]
    H --> I(["App closes"])
```

### A typical customer, step by step

```mermaid
flowchart LR
    Q1["Customer takes a number (enqueue)"] --> Q2["Cashier calls the next customer (dequeue)"]
    Q2 --> C1["Add items to the cart"]
    C1 --> C2{"Mistake?"}
    C2 -- "Yes" --> U["Undo / Redo with the two stacks"]
    U --> C1
    C2 -- "No" --> P["Checkout and pay cash"]
    P --> R["Stock goes down, receipt is printed and saved"]
```

1. The customer gets a queue number such as `A-1`. Their name goes to the back of the line.
2. The cashier calls the next customer. The person at the front leaves the line and becomes the active customer. If nobody is in line, the sale is recorded as a walk-in (`Walk_In`).
3. The cashier types a product ID and a quantity. The app finds the product with the BST, checks that there is enough stock, adds it to the cart, and shows compatible products.
4. Every add or remove is saved on the undo stack. Undo moves the action to the redo stack and reverses it in the cart. Doing a new action clears the redo stack.
5. At checkout, the app checks stock again, calculates the price, asks for cash, and lowers the stock in the catalog and in `produk.txt`.
6. The cart items move into a new transaction record (no copying). Both stacks are cleared, and the receipt is printed and saved as `Transaksi/struk_TRX-XXXX.txt`.

### How the price is calculated

| Step | Rule |
|---|---|
| Subtotal | Price × quantity for every item in the cart |
| Package discount | **5% off the subtotal** if the cart holds **at least 3 different products** (a reward for building a full PC) |
| DPP (tax base) | Subtotal minus discount |
| PPN (VAT) | **11% of the DPP**, following Indonesian sales tax |
| Grand total | DPP + PPN |
| Change | Cash paid minus grand total. If the cash is less than the grand total, the payment is cancelled. |

Example with the included sample data: 1 × Intel Core i5, 1 × ASUS B760M, and 2 × Kingston 16GB RAM, paid with Rp9,000,000.

```text
========================================================
                 STRUK TECHSTOCK POS
========================================================
No. Transaksi : TRX-0001
Kasir         : Sofwan_Kasir
Pelanggan     : Walk_In
--------------------------------------------------------
PRD-001 | Intel_Core_i5 | 1 | Rp3250000 | Rp3250000
PRD-002 | ASUS_B760M | 1 | Rp2450000 | Rp2450000
PRD-003 | RAM_Kingston_16GB | 2 | Rp950000 | Rp1900000
--------------------------------------------------------
Subtotal      : Rp7600000
Diskon (5%)   : Rp380000
DPP           : Rp7220000
PPN (11%)     : Rp794200
GRAND TOTAL   : Rp8014200
Uang Bayar    : Rp9000000
Kembalian     : Rp985800
========================================================
   Terima kasih telah berbelanja di TechStock POS!
========================================================
```

## Getting Started

### What you need

- A C++ compiler. On Windows, **g++ from MinGW-w64** (for example through [MSYS2](https://www.msys2.org/)) works well.
- A terminal such as PowerShell or Command Prompt.
- Git, if you want to clone the repository. You can also download it as a ZIP from GitHub.

To check that g++ is installed, run:

```powershell
g++ --version
```

### Option 1: Run the ready-made app (Windows)

The `App` folder already contains a compiled `TechStock.exe`.

```powershell
git clone https://github.com/nuha24k/TechStock.git
cd TechStock\App
.\TechStock.exe
```

### Option 2: Build it yourself

```powershell
git clone https://github.com/nuha24k/TechStock.git
cd TechStock
g++ Source-Code\techstock.cpp Source-Code\main.cpp -o App\TechStock.exe
cd App
.\TechStock.exe
```

The code only uses the standard C++ library, so it should also build on Linux or macOS with `g++ Source-Code/techstock.cpp Source-Code/main.cpp -o App/TechStock` and run with `cd App && ./TechStock`. The team developed and tested it on Windows 11 only.

> [!IMPORTANT]
> Always start the app from **inside the `App` folder**. The app looks for `Akun/`, `Produk/`, and `Transaksi/` next to where it is started. If you start it from somewhere else, it will not find any accounts or products.

> [!TIP]
> The app saves receipts and history into `App/Transaksi/`. If that folder is missing, create it first with `mkdir Transaksi` (inside `App`), otherwise receipts cannot be saved.

## Using the App

### Demo accounts

These accounts come with the project in `App/Akun/akun.txt`:

| Username | Password | Role | Name shown |
|---|---|---|---|
| `admin` | `admin123` | ADMIN | Ahlan_Admin |
| `kasir1` | `kasir123` | KASIR | Sofwan_Kasir |
| `kasir2` | `kasir123` | KASIR | Rachma_Kasir |
| `kasir3` | `kasir123` | KASIR | Zhafif_Kasir |

### First screen

```text
==========================================
          APLIKASI TECHSTOCK POS
             VERSI FINAL 100%
==========================================
1. Login Pengguna
0. Keluar Aplikasi
------------------------------------------
Pilih menu:
```

Type `1`, press Enter, then type the username and password.

### Menu reference

Menus 1 to 4 are the same for both roles. The rest depends on who logs in.

| No. | Menu text in the app | What it does | Role |
|---|---|---|---|
| 1 | Lihat Katalog Produk (Maju) | Show the catalog, oldest to newest | All |
| 2 | Lihat Katalog Produk (Mundur) | Show the catalog, newest to oldest | All |
| 3 | Cari Produk Cepat (BST / Binary Search) | Search by ID with the BST or the sorted array, or list all products sorted by ID | All |
| 4 | Filter Produk per Kategori (MLL 1-N) | Pick a category number and see its products | All |
| 5 | [Admin] Tambah Produk Baru | Add a new product | ADMIN |
| 6 | [Admin] Restock Produk Existing | Add stock to an existing product | ADMIN |
| 7 | [Admin] Hapus Produk Terakhir | Delete the last product in the catalog | ADMIN |
| 8 | [Admin] Kelola Kategori & Bundling (MLL) | Add a category, or link two compatible products | ADMIN |
| 9 | [Admin] Riwayat & Laporan Penjualan | Show history, or show and export the sales report | ADMIN |
| 10 | [Admin] Lihat Daftar User | List all user accounts | ADMIN |
| 11 | [Admin] Tambah User Baru | Create a new ADMIN or KASIR account | ADMIN |
| 5 | [Kasir] Antrean Pelanggan (Queue FIFO) | Take a number, call the next customer, or view the line | KASIR |
| 6 | [Kasir] Keranjang, Undo/Redo & Checkout | Open the cart menu (see below) | KASIR |
| 7 | [Kasir] Lihat Riwayat Transaksi | Show the transaction history | KASIR |
| 0 | Logout | Go back to the first screen | All |

Inside the cashier's cart menu (menu 6):

| No. | Menu text in the app | What it does |
|---|---|---|
| 1 | Tambah Item ke Keranjang | Add an item by product ID and quantity |
| 2 | Hapus Item dari Keranjang | Remove an item by product ID |
| 3 | Undo Aksi Terakhir (Stack) | Cancel the last add or remove |
| 4 | Redo Aksi (Stack) | Bring back the action you just undid |
| 5 | Lihat Keranjang | Show the cart |
| 6 | Checkout, Bayar Tunai & Cetak Struk (.txt) | Pay with cash and print the receipt |
| 0 | Kembali ke Menu Utama | Back to the main menu |

### Quick demo for a cashier

1. Log in as `kasir1` / `kasir123`.
2. Choose `5`, then `1`, and enter a customer name such as `Budi`. Repeat for a few customers.
3. Choose `5`, then `2` to call the first customer in line.
4. Choose `6` to open the cart. Add `PRD-001`, `PRD-002`, and `PRD-003`.
5. Try `3` (Undo) and `4` (Redo) to watch the stacks at work.
6. Choose `6` to check out. Three different products means the 5% discount applies.
7. Open `App/Transaksi/` to find the saved receipt.

### Typing rules

- Names cannot contain spaces. Use an underscore instead, for example `Intel_Core_i5` or `Budi_Santoso`.
- Menus expect a number. Typing letters where a number is expected can confuse the menu, so restart the app if that happens.
- Product IDs and usernames must be unique. The app refuses duplicates.

## Data Files

All data is plain text, one record per line, with values separated by spaces. You can open these files in any text editor.

| File | What it stores | Line format |
|---|---|---|
| `App/Akun/akun.txt` | User accounts | `username password ROLE Display_Name` |
| `App/Produk/produk.txt` | Product catalog | `ID Name Category Price Stock` |
| `App/Produk/bundling.txt` | Compatible product pairs | `ID_A ID_B` (each direction is its own line) |
| `App/Transaksi/riwayat.txt` | Summary of every transaction | `TRX-ID cashier customer qty subtotal discount dpp ppn grandTotal paid change` |
| `App/Transaksi/struk_TRX-XXXX.txt` | One receipt per transaction | Same layout as the on-screen receipt |
| `App/Transaksi/laporan_penjualan.txt` | Latest exported sales report | Totals for transactions, items sold, discount, tax, revenue, and average per transaction |

Sample products included with the project:

| ID | Name | Category | Price (Rp) | Stock |
|---|---|---|---|---|
| PRD-001 | Intel_Core_i5 | Processor | 3,250,000 | 10 |
| PRD-002 | ASUS_B760M | Motherboard | 2,450,000 | 6 |
| PRD-003 | RAM_Kingston_16GB | Memory | 950,000 | 20 |
| PRD-004 | SSD_Samsung_1TB | Storage | 1,450,000 | 5 |
| PRD-005 | DeepCool_AK400 | Cooler | 380,000 | 12 |

## Project Structure

```text
TechStock/
├── App/                          # Run the app from here
│   ├── Akun/
│   │   └── akun.txt              # User accounts
│   ├── Produk/
│   │   ├── produk.txt            # Product catalog
│   │   └── bundling.txt          # Compatible product pairs
│   ├── Transaksi/                # Receipts, history, and sales report are saved here
│   └── TechStock.exe             # Compiled app (Windows)
├── Assets/
│   └── logo.png                  # TechStock logo
├── Source-Code/
│   ├── techstock.h               # Data types and function declarations (ADT)
│   ├── techstock.cpp             # Logic for every data structure and feature
│   └── main.cpp                  # Menus and program flow
├── Progress-3-TechStock-Final.md # Final progress report (Indonesian)
└── README.md
```

## Development Journey

TechStock was built in stages, each one checked by the lecturer before moving on.

```mermaid
flowchart LR
    S["Start: proposal review and ADT file split"] --> P1["Progress 1 (45%)"]
    P1 --> P2["Progress 2 (90%)"]
    P2 --> P3["Progress 3 (100%)"]
```

| Stage | What was added |
|---|---|
| **Start** | Reviewed the proposal against the course slides and the lecturer's feedback. Narrowed the design to structures taught in class, and split the code into `.h`, `.cpp`, and `main.cpp`. |
| **Progress 1 (45%)** | Login with ADMIN and KASIR roles (Singly Linked List, `akun.txt`), product catalog shown forward and backward (Doubly Linked List, `produk.txt`), sequential search, and adding users as admin. |
| **Progress 2 (90%)** | Categories (Multi Linked List 1-to-N), compatible product suggestions (Multi Linked List M-to-N), customer queue (FIFO), shopping cart with undo and redo (two stacks), and fast search with the BST and binary search on a sorted array. |
| **Progress 3 (100%)** | Category filter by number, two-way compatibility links saved to `bundling.txt`, restocking, cash checkout with discount and tax, receipts saved as `.txt`, transaction history, sales report export, and full memory cleanup on exit. |

## Known Limitations

TechStock is a learning project, so some parts are kept simple on purpose:

- Passwords are stored as plain text in `akun.txt`. Use the demo accounts only.
- Text input is one word at a time, so names need underscores instead of spaces.
- The admin can only delete the **last** product in the catalog.
- The customer queue lives in memory and is empty again each time the app starts.
- A new category with no products is not saved. Categories are rebuilt from `produk.txt` when the app starts.
- After a restart, the history keeps each transaction's totals but not its item list. The full item list is still in that transaction's receipt file.
- Cash is the only payment method.

## Team

**Group 2, class S1IF-13, Telkom University**

| Name | Student ID | Class | Main responsibility |
|---|---|---|---|
| Yudwitama Ahlan Putra H.B | 109082530016 | S1IF-13-01 | App flow in `main.cpp`, ADT design in `techstock.h`, ADMIN and KASIR roles, memory cleanup |
| Sofwan Nuha Al Faruq | 109082500032 | S1IF-13-02 | Multi Linked List: categories, category filter, two-way compatibility links, `bundling.txt` |
| Rachma Agustina Yassin | 109082500046 | S1IF-13-03 | Customer queue, shopping cart, undo and redo stacks, checkout and receipts |
| Zhafif Iqbal Kurniawan | 109082500051 | S1IF-13-04 | BST and binary search, sorted listing, transaction history, sales report |

**Lecturer:** Bapak Rakhmad Maulidi, S.Kom., M.Kom.

## Acknowledgements

Thanks to our lecturer for the feedback on the proposal and each progress review, which shaped the data structures used in this project. The concepts follow the Data Structures (CDK2AAB4) course slides 01 to 07: arrays and singly linked lists, doubly linked lists, stacks, queues, multi linked lists, and trees.

## License

This project was made for coursework at Telkom University. No open source license has been added, so all rights stay with the authors. Please ask the team before reusing the code.
