# Season Meta Hero Tracker (Mobile Legends: Bang Bang)
**Implementasi Struktur Data Multi Linked List (List to List) menggunakan C++**

Repositori ini berisi implementasi Tugas Besar mata kuliah **Struktur Data (CBK2BAB4)** Program Studi S1 Teknologi Informasi. Aplikasi berbasis *Command Line Interface* (CLI) ini digunakan untuk melacak, mengelola, dan menganalisis daftar *Hero Meta* di setiap pergantian *Season* pada gim *Mobile Legends: Bang Bang*.

---

## Arsitektur Struktur Data (Multi Linked List)

Program ini menerapkan **Multi Linked List (List to List)** dengan struktur **Doubly Linked List** (`next` dan `prev`) pada *Parent List* maupun *Child List*:

* **Parent List (`ListSeason` & `elmSeason`):** Menyimpan daftar musim (*Season*). Setiap elemen *parent* memiliki pointer penghubung `firstChild` menuju daftar hero yang menjadi *meta* pada musim tersebut.
  * *Atribut:* `nomorSeason` (`int` - kunci pencarian), `namaTema` (`string`), `tahunRilis` (`int`).
* **Child List (`elmHero`):** Menyimpan daftar *Hero Meta* yang berelasi dengan *Season* induknya (relasi *1-to-N*).
  * *Atribut:* `namaHero` (`string` - kunci pencarian), `role` (`string`), `winRate` (`float`), `banRate` (`float`).

### Struktur File Proyek
* `MLL.h` — Deklarasi tipe data bentukan (`struct`), pointer, dan prototipe seluruh fungsi/prosedur ADT.
* `MLL.cpp` — Implementasi algoritma operasi *Parent List*, *Child List*, *traversal* keseluruhan, fitur *All-Meta*, statistik, serta helper antarmuka.
* `main.cpp` — Program utama yang memuat inisialisasi data awal (**Season 37 – Season 42**, masing-masing 3 hero khas *season* tersebut) dan perulangan menu interaktif (`do-while`).

---

## Cara Menjalankan Program

### 1. Menggunakan Code::Blocks (Disarankan)
1. Unduh atau *clone* repositori ini ke komputer lokal:
   ```bash
   git clone https://github.com/username/nama-repository.git
   ```
2. Buka **Code::Blocks**, pilih **File > New > Project... > Console application (C++)**.
3. Masukkan file `MLL.h`, `MLL.cpp`, dan `main.cpp` ke dalam satu folder proyek yang sama.
4. Tekan **`F9`** (*Build and Run*) untuk mengompilasi dan menjalankan program.

### 2. Menggunakan Terminal / Command Prompt (g++)
1. Buka terminal pada direktori tempat file berada.
2. Jalankan perintah kompilasi berikut:
   ```bash
   g++ main.cpp MLL.cpp -o SeasonMetaTracker
   ```
3. Jalankan hasil kompilasi:
   ```bash
   ./SeasonMetaTracker
   ```

---

## Cara Kerja & Manual Pengguna (User Guide)

Saat program pertama kali dijalankan, sistem otomatis memuat **6 data Season awal (Season 37 hingga Season 42)** di mana setiap *season* memiliki **3 Hero Meta spesifik**. Pengguna dapat berinteraksi melalui menu angka `1` hingga `13` (atau `0` untuk keluar):

### A. Pengelolaan Data Season (Parent List)
* **`1. Tambah Season (Insert Parent)`**
  * Masukkan **Nomor Season** (angka), **Nama Tema Season** (boleh menggunakan spasi), dan **Tahun Rilis**.
  * *Cara Kerja:* Sistem mengecek duplikasi menggunakan `findParent()`. Jika belum ada, node baru dialokasikan (`createParent`) dan disisipkan ke akhir *Parent List* (`insertParent`).
* **`3. Hapus Season (Delete Parent)`**
  * Masukkan **Nomor Season** yang ingin dihapus.
  * *Cara Kerja:* Untuk mencegah *memory leak*, sistem menelusuri dan menghapus seluruh node *Hero* (*child*) pada *season* tersebut terlebih dahulu, kemudian menyambungkan ulang pointer `prev`/`next` pada *Parent List* sebelum membebaskan memori node *Season*.
* **`5. Cari Season (Find Parent)`**
  * Masukkan **Nomor Season** yang dicari untuk menampilkan detail tema dan tahun rilisnya.
* **`7. Tampilkan Daftar Season (Print Parent)`**
  * Menampilkan seluruh daftar *Season* yang tersimpan tanpa rincian hero di dalamnya.

### B. Pengelolaan Data Hero Meta (Child List)
* **`2. Tambah Hero Meta ke Season (Insert Child)`**
  * Masukkan **Nomor Season** tujuan, lalu input **Nama Hero**, **Role**, **Win Rate (%)**, dan **Ban Rate (%)**.
  * *Cara Kerja:* Sistem mencari *Season* tujuan, memvalidasi agar tidak ada nama hero ganda di *season* yang sama, lalu menyisipkan node hero baru ke akhir *Child List* milik *season* tersebut.
* **`4. Hapus Hero dari Season (Delete Child)`**
  * Masukkan **Nomor Season** dan **Nama Hero** yang ingin dihapus (misalnya ketika hero terkena *nerf* dan keluar dari *meta*).
* **`6. Cari Hero di Season (Find Child)`**
  * Masukkan **Nomor Season** dan **Nama Hero** untuk mengecek statistik *role*, *win rate*, dan *ban rate* hero tersebut pada *season* spesifik.
* **`8. Tampilkan Hero per Season (Print Child)`**
  * Masukkan **Nomor Season** untuk melihat seluruh daftar *Hero Meta* yang terhubung pada *season* tersebut.

### C. Traversal & Fitur Analisis Lintas Season
* **`9. Tampilkan Semua Data (Print All)`**
  * Melakukan *nested traversal* dari `L.first` hingga akhir untuk menampilkan seluruh *Season* beserta seluruh daftar *Hero Meta* di bawahnya. Jika suatu *Season* belum memiliki hero, sistem tetap menampilkan info *season* beserta keterangan kosong.
* **`10. Tambah Hero All-Meta (Semua Season)`**
  * Masukkan data satu hero yang konsisten menjadi *meta* di seluruh musim (contoh: `Fanny`).
  * *Cara Kerja:* Sistem melakukan *traversal* ke seluruh *Season* yang terdaftar dan otomatis menyisipkan hero tersebut ke setiap *season* yang belum memilikinya.
* **`11. Hapus Hero All-Meta (Semua Season)`**
  * Masukkan **Nama Hero** untuk menghapus hero tersebut secara serentak dari seluruh *Season* yang ada.
* **`12. Cek Daftar Hero All-Meta`**
  * *Cara Kerja:* Memeriksa setiap hero pada *Season* pertama (`L.first`) dan memverifikasi apakah hero tersebut juga muncul di seluruh *Season* berikutnya (`L.first->next` hingga `L.last`). Hero yang bertahan di semua *season* akan ditampilkan sebagai **Hero All-Meta**.
* **`13. Cek Hero Ban Rate Tertinggi per Season`**
  * Masukkan **Nomor Season** untuk mencari dan menampilkan hero dengan persentase *Ban Rate* paling tinggi pada *season* tersebut.
* **`0. Keluar`**
  * Menghentikan perulangan `do-while` dan menutup aplikasi.

---

## Skenario Pengujian Cepat (Quick Demo Flow)
1. Pilih menu **`9`** untuk melihat struktur data awal (Season 37–42 dengan masing-masing 3 hero).
2. Pilih menu **`12`** untuk mengecek *Hero All-Meta* (hasil awal kosong karena data awal berisi hero spesifik per *season*).
3. Pilih menu **`10`** dan masukkan hero **`Fanny`** (*Assassin*, WR `55.8`, BR `84.5`) untuk menambahkannya ke seluruh *season*.
4. Pilih menu **`12`** kembali untuk memverifikasi bahwa **Fanny** kini terdeteksi sebagai *Hero All-Meta*.
5. Pilih menu **`13`** dan masukkan angka **`42`** untuk melihat hero dengan *ban rate* tertinggi di Season 42 (**Zetian** - `82.3%`).