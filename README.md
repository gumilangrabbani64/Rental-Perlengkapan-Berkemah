# Rental Perlengkapan Berkemah Antar-Cabang

Aplikasi konsol Tugas Besar mata kuliah **Struktur Data**, dibuat dengan C++17.

## Identitas proyek
- Topik: Rental Perlengkapan Berkemah Antar-Cabang (Topik 1 – Kelompok Kopdes)
- Kelas: CAK2EAB4-BS1IF-49-REG09
- Anggota:
  - Fadhlurrahman Azra — 103012400127
  - Gumilang Abdillah Rabbani — 103012400267

## Struktur data
- **MLL-00 (relasi 1-N):** parent berupa doubly linked list cabang (first, last, next, prev); setiap cabang memiliki child berupa singly linked list perlengkapan (first, next).
- **BST:** node transaksi diurutkan berdasarkan kodeTransaksi; operasi pencarian, penyisipan, penghapusan, dan traversal menggunakan struktur pohon.

## Fitur
### Cabang dan perlengkapan
- Menambah, mencari, menampilkan, dan menghapus cabang.
- Menambah, mencari, menampilkan, dan menghapus perlengkapan pada cabang.
- Memindahkan perlengkapan antar-cabang.
- Validasi kode duplikat pada cabang yang sama, data kosong, stok negatif, dan tarif negatif.
- Menampilkan relasi cabang beserta perlengkapan dan stoknya.

### Transaksi penyewaan
- Mencatat transaksi dengan kode unik.
- Validasi cabang, barang, stok, nama penyewa, dan durasi sewa.
- Mengurangi stok setelah transaksi berhasil.
- Pencarian BST dan penghapusan node BST.
- Traversal inorder, preorder, dan postorder.
- Statistik jumlah node, tinggi BST, total pendapatan tercatat, serta laporan rentang kode inklusif.

## Build dan menjalankan
Pastikan compiler C++17 tersedia (GCC/MinGW atau Clang).

Linux/macOS:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/cabang.cpp src/transaksi.cpp -o rental
./rental
```

Windows PowerShell (MinGW g++):
```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/main.cpp src/cabang.cpp src/transaksi.cpp -o rental.exe
.\rental.exe
```

## Pengujian otomatis
Workflow GitHub Actions pada .github/workflows/cpp-ci.yml:
1. Mengompilasi aplikasi dengan C++17 dan peringatan ketat (-Werror).
2. Mengompilasi smoke test.
3. Menjalankan smoke test untuk validasi operasi dasar MLL-00, transaksi BST, validasi fungsi, dan penghapusan node dengan dua anak.

## Batasan versi saat ini
- Data disimpan di memori; data akan kembali kosong setelah aplikasi ditutup.
- Menghapus transaksi menghapus catatan dari BST dan **tidak mengembalikan stok**. Penghapusan catatan tidak dianggap sebagai proses pengembalian barang.
- Kode perlengkapan dicek unik pada masing-masing cabang, bukan secara global.
- Program ini merupakan implementasi tugas struktur data, belum merupakan sistem produksi dengan autentikasi, penyimpanan database, atau pencatatan pembayaran nyata.
