# Rental Perlengkapan Berkemah Antar-Cabang

Aplikasi konsol Tugas Besar mata kuliah **Struktur Data**, dibuat menggunakan C++17.

## Identitas proyek
- Topik: Rental Perlengkapan Berkemah Antar-Cabang (Topik 1 – Kelompok Kopdes)
- Kelas: CAK2EAB4-BS1IF-49-REG09
- Anggota:
  - Fadhlurrahman Azra — 103012400127
  - Gumilang Abdillah Rabbani — 103012400267

## Kesesuaian struktur data dan ADT
- **MLL-00 (1-N):** parent berupa doubly linked list Cabang dengan `first`, `last`, `next`, dan `prev`. Setiap Cabang memiliki child berupa singly linked list Perlengkapan dengan `first` dan `next`.
- **BST:** setiap node transaksi memiliki maksimal dua anak (`left` dan `right`) dan diurutkan berdasarkan `kodeTransaksi`.
- ADT parent dan child dipisah dari program utama melalui `include/` dan `src/`.
- Penyisipan parent menggunakan insert last, sedangkan penyisipan child menggunakan insert first.
- ADT dasar list tidak menambah atau menghapus pointer standar dari model yang digunakan.
- Tidak menggunakan variabel global, `break`, atau `return` di dalam perulangan.
- Subprogram dilengkapi komentar Initial State (I.S.) dan Final State (F.S.).
- Implementasi aplikasi menggunakan header untuk I/O dan string; validasi numerik dilakukan tanpa header matematika tambahan.

## Fitur
### Cabang dan perlengkapan
- Menambah, menampilkan, dan menghapus cabang kosong.
- Menambah, menampilkan, menghapus, dan memindahkan perlengkapan antar-cabang.
- Kode perlengkapan unik dalam satu cabang; kode yang sama boleh ada di cabang berbeda.
- Menolak stok negatif, tarif negatif, nilai tarif bukan angka, serta tarif di luar rentang finite double.
- Melindungi data perlengkapan dari penghapusan/pemindahan selama masih direferensikan transaksi.

### Transaksi penyewaan
- Mencatat transaksi dengan kode unik.
- Memvalidasi cabang, perlengkapan, stok, nama penyewa, durasi positif, dan tarif.
- Mengurangi stok setelah penyewaan berhasil.
- Mengembalikan stok tepat satu kali saat transaksi dikembalikan.
- Menolak pengembalian ganda dan penghapusan transaksi yang belum dikembalikan melalui menu aplikasi.
- Mendukung pencarian, penghapusan BST, traversal inorder/preorder/postorder, jumlah node, tinggi tree, total biaya transaksi tercatat, dan laporan rentang kode inklusif.

## Build dan menjalankan
Pastikan compiler GCC/MinGW atau Clang dengan dukungan C++17 tersedia.

Linux/macOS:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude src/main.cpp src/cabang.cpp src/transaksi.cpp -o rental
./rental
```

Windows PowerShell (MinGW g++):
```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude src/main.cpp src/cabang.cpp src/transaksi.cpp -o rental.exe
.\rental.exe
```

## Pengujian
Kompilasi dan jalankan smoke test:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/smoke_test.cpp src/cabang.cpp src/transaksi.cpp -o smoke_test
./smoke_test
```

GitHub Actions memeriksa:
1. Build aplikasi dengan warning sebagai error.
2. Build dan jalankan smoke test ADT, transaksi, validasi tarif, pengembalian, serta penghapusan BST.
3. Build dan jalankan smoke test dengan AddressSanitizer dan UndefinedBehaviorSanitizer.
4. Jalankan skenario menu end-to-end dari fixture input.
5. Memastikan aplikasi keluar normal.

## Batasan yang diketahui
- Data disimpan di memori dan akan kosong saat aplikasi ditutup. Penyimpanan permanen tidak ditambahkan karena bukan requirement pada instruksi umum yang diberikan.
- Fitur database, autentikasi, pembayaran, dan antarmuka grafis tidak termasuk cakupan implementasi struktur data ini.
- Operasi penghapusan BST tingkat rendah tersedia untuk mempelajari ADT; menu aplikasi menggunakan penghapusan aman setelah pengembalian.
- BST menggunakan struktur BST biasa sesuai materi, bukan AVL/Red-Black Tree. Karena itu, tinggi dapat memburuk menjadi linear jika urutan input sudah terurut.
