# Skenario Pengujian Manual

Pengujian dilakukan setelah program berhasil dikompilasi dengan C++17.

## Cabang dan perlengkapan
1. Tambahkan dua cabang dengan kode berbeda; keduanya harus tersimpan.
2. Tambahkan cabang dengan kode yang sama; sistem harus menolak.
3. Tambahkan perlengkapan pada cabang; data harus tampil.
4. Tambahkan kode perlengkapan duplikat pada cabang yang sama; sistem harus menolak.
5. Tambahkan stok negatif, tarif negatif, NaN, dan tak hingga; semua harus ditolak.
6. Pindahkan perlengkapan ke cabang lain yang belum memiliki kode tersebut; data harus berpindah.
7. Hapus cabang yang masih memiliki perlengkapan; sistem harus menolak.
8. Hapus perlengkapan yang tidak direferensikan transaksi; data harus hilang.

## Transaksi BST
1. Catat transaksi dengan kode unik, cabang/barang valid, stok tersedia, dan durasi positif.
2. Catat transaksi dengan kode duplikat, durasi tidak positif, atau stok habis; sistem harus menolak.
3. Pastikan stok berkurang satu setelah transaksi berhasil.
4. Kembalikan transaksi aktif; stok harus bertambah satu.
5. Kembalikan transaksi yang sama lagi; sistem harus menolak tanpa mengubah stok.
6. Penghapusan transaksi aktif harus ditolak melalui menu aman.
7. Penghapusan transaksi setelah pengembalian harus berhasil.
8. Cari transaksi berdasarkan kode; hasil ditemukan/tidak ditemukan harus sesuai.
9. Tampilkan inorder; kode transaksi harus terurut menaik.
10. Uji preorder dan postorder; seluruh transaksi harus tampil.
11. Hapus node BST dengan nol, satu, dan dua anak.
12. Uji statistik jumlah node, tinggi, total biaya, dan laporan rentang kode inklusif.

## Alur menu otomatis
CI menjalankan fixture `tests/menu_smoke.in` untuk menguji tambah cabang, tambah perlengkapan, penyewaan, pengembalian, penghapusan catatan transaksi selesai, dan keluar aplikasi.

## Batasan
Data masih disimpan di memori dan belum memiliki penyimpanan permanen.
