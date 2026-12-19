# Rental Perlengkapan Berkemah Antar-Cabang

Aplikasi konsol Tugas Besar mata kuliah **Struktur Data**, dibuat menggunakan C++17.

## Identitas proyek
- Topik: Rental Perlengkapan Berkemah Antar-Cabang (Topik 1 – Kelompok Kopdes)
- Kelas: CAK2EAB4-BS1IF-49-REG09
- Anggota:
  - Fadhlurrahman Azra — 103012400127
  - Gumilang Abdillah Rabbani — 103012400267

## Struktur data
- **MLL-00 (relasi 1-N):** parent berupa doubly linked list cabang (first, last, next, prev); setiap cabang memiliki child berupa singly linked list perlengkapan (first, next).
- **BST:** node transaksi diurutkan berdasarkan kodeTransaksi; mendukung penyisipan, pencarian, penghapusan, traversal, statistik, dan laporan rentang.

## Fitur
### Cabang dan perlengkapan
- Menambah dan menampilkan cabang.
- Menambah, mencari, menampilkan, menghapus, dan memindahkan perlengkapan antar-cabang.
- Validasi kode kosong/duplikat, stok negatif, serta tarif negatif atau bukan angka hingga.
- Kode perlengkapan unik dalam satu cabang; kode yang sama masih dapat digunakan pada cabang berbeda.
- Cabang hanya dapat dihapus jika child list-nya kosong.

### Transaksi penyewaan
- Mencatat transaksi dengan kode unik.
- Memvalidasi cabang, perlengkapan, stok, nama penyewa, durasi positif, dan tarif yang valid.
- Mengurangi stok satu unit setelah transaksi berhasil.
- Mencatat status pengembalian; stok bertambah tepat satu kali saat pengembalian sah.
- Mencegah penghapusan transaksi yang barangnya belum dikembalikan.
- Melindungi perlengkapan dari penghapusan/pemindahan ketika masih direferensikan oleh transaksi yang tersimpan.
- Mendukung pencarian, penghapusan node BST, traversal inorder/preorder/postorder, jumlah node, tinggi tree, total pendapatan tercatat, dan laporan rentang kode inklusif.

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
Jalankan smoke test secara manual:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -Iinclude tests/smoke_test.cpp src/cabang.cpp src/transaksi.cpp -o smoke_test
./smoke_test
```

GitHub Actions menjalankan:
1. Build aplikasi dengan peringatan compiler sebagai error.
2. Build dan menjalankan smoke test untuk operasi MLL-00 dan BST, validasi input data, penghapusan node dengan dua anak, serta proteksi referensi transaksi.
3. Build dan menjalankan smoke test dengan AddressSanitizer dan UndefinedBehaviorSanitizer.
4. Memastikan aplikasi dapat keluar dengan input menu normal.

## Batasan yang diketahui
- Data hanya disimpan di memori; menutup aplikasi akan menghapus seluruh data. Gunakan ekspor/penyimpanan file hanya jika fitur tersebut diminta dalam spesifikasi tugas.
- Data hanya disimpan di memori dan akan kosong saat aplikasi ditutup.
- Pengembalian barang harus dilakukan melalui menu pengembalian; operasi ini menolak pengembalian ganda.
- Catatan transaksi hanya dapat dihapus melalui menu aman setelah barang dikembalikan. Fungsi hapus BST tingkat rendah tetap tersedia untuk operasi struktur data.
- Perlindungan referensi perlengkapan berlaku pada operasi aman yang digunakan aplikasi. Fungsi ADT dasar hapusPerlengkapan dan pindahPerlengkapan tetap merupakan operasi list tingkat rendah dan tidak menerima konteks BST.
- Belum tersedia database, autentikasi, pembayaran, atau penyimpanan persisten; aplikasi ditujukan sebagai implementasi pembelajaran struktur data.
