# Skenario Pengujian Manual

Pengujian dilakukan setelah program berhasil dikompilasi dengan C++17.

## Cabang dan perlengkapan
1. Tambahkan dua cabang dengan kode berbeda; keduanya harus tersimpan.
2. Tambahkan cabang dengan kode yang sama; sistem harus menolak.
3. Tambahkan perlengkapan pada cabang; data tampil pada daftar perlengkapan.
4. Tambahkan perlengkapan dengan kode sama pada cabang yang sama; sistem harus menolak.
5. Pindahkan perlengkapan ke cabang lain yang belum memiliki kode tersebut; data harus berpindah.
6. Hapus cabang yang masih memiliki perlengkapan; sistem harus menolak.
7. Hapus perlengkapan yang ada; data harus hilang.

## Transaksi BST
1. Catat transaksi dengan kode unik, cabang/barang valid, stok tersedia, dan durasi positif.
2. Catat transaksi dengan kode duplikat atau stok habis; sistem harus menolak.
3. Pastikan stok berkurang satu setelah transaksi berhasil.
4. Kembalikan transaksi aktif; stok harus bertambah satu.
5. Coba mengembalikan transaksi yang sama lagi; sistem harus menolak tanpa mengubah stok.
6. Penghapusan transaksi aktif harus ditolak; penghapusan setelah pengembalian harus berhasil.
4. Cari transaksi berdasarkan kode; hasil ditemukan/tidak ditemukan harus sesuai.
5. Tampilkan inorder; kode transaksi harus terurut menaik.
6. Uji preorder dan postorder; seluruh transaksi harus tampil.
7. Hapus transaksi untuk menguji BST dengan 0, 1, dan 2 anak.
8. Uji statistik jumlah node, tinggi, dan pendapatan.
9. Uji laporan rentang kode inklusif.

## Batasan
Data masih disimpan di memori dan belum memiliki penyimpanan permanen. Penghapusan catatan melalui menu aplikasi hanya diperbolehkan setelah pengembalian berhasil.