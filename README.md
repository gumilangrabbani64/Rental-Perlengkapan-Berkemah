# Rental Perlengkapan Berkemah Antar-Cabang

Proyek Tugas Besar mata kuliah **Struktur Data** menggunakan C++.

## Identitas
- Topik: Rental Perlengkapan Berkemah Antar-Cabang (Topik 1 – Kelompok Kopdes)
- Kelas: CAK2EAB4-BS1IF-49-REG09
- Anggota:
  - Fadhlurrahman Azra — 103012400127
  - Gumilang Abdillah Rabbani — 103012400267

## Struktur Data
- **Multi Linked List 1-N (MLL-00):** list cabang sebagai parent (DLL), setiap cabang memiliki list perlengkapan sebagai child (SLL).
- **Binary Search Tree (BST):** menyimpan transaksi berdasarkan kode transaksi.

## Fitur yang direncanakan
- CRUD cabang dan perlengkapan.
- Menampilkan relasi cabang–perlengkapan.
- Memindahkan perlengkapan antar-cabang.
- Memantau ketersediaan stok.
- Mencatat penyewaan dan menghitung total biaya.
- Mencari, menghapus, dan menampilkan transaksi melalui traversal BST.
- Laporan transaksi berdasarkan rentang kode dan total pendapatan.

## Build dan menjalankan
Pastikan compiler C++17 tersedia (GCC/MinGW atau Clang).

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/cabang.cpp src/transaksi.cpp -o rental
./rental
```

Di Windows PowerShell, jalankan `./rental.exe` setelah proses kompilasi.

## Catatan
Repositori ini menjadi tempat pengembangan kode. Detail implementasi dan hasil pengujian akan diperbarui seiring pengerjaan program.