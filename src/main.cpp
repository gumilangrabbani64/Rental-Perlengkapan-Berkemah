#include "cabang.h"
#include "transaksi.h"

#include <iostream>
#include <limits>
#include <string>

namespace {
void bersihkanInput() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void menuCabang(ListCabang& list) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n--- MENU CABANG & PERLENGKAPAN ---\n"
                  << "1. Tambah cabang\n2. Hapus cabang kosong\n3. Tambah perlengkapan\n"
                  << "4. Hapus perlengkapan\n5. Pindah perlengkapan\n6. Tampilkan cabang\n"
                  << "7. Tampilkan semua perlengkapan\n0. Kembali\nPilihan: ";
        if (!(std::cin >> pilihan)) {
            std::cin.clear();
            bersihkanInput();
            pilihan = -1;
        } else if (pilihan == 1) {
            std::string kode, nama, alamat;
            std::cout << "Kode cabang: "; std::cin >> kode;
            bersihkanInput();
            std::cout << "Nama cabang: "; std::getline(std::cin, nama);
            std::cout << "Alamat: "; std::getline(std::cin, alamat);
            std::cout << (tambahCabang(list, kode, nama, alamat) ? "Cabang ditambahkan.\n" : "Gagal: kode duplikat atau data kosong.\n");
        } else if (pilihan == 2) {
            std::string kode;
            std::cout << "Kode cabang: "; std::cin >> kode;
            std::cout << (hapusCabang(list, kode) ? "Cabang dihapus.\n" : "Gagal: cabang tidak ditemukan atau masih memiliki perlengkapan.\n");
        } else if (pilihan == 3) {
            std::string kodeCabang, kode, nama;
            int stok;
            double tarif;
            std::cout << "Kode cabang: "; std::cin >> kodeCabang;
            Cabang* cabang = findCabang(list, kodeCabang);
            std::cout << "Kode barang: "; std::cin >> kode;
            bersihkanInput();
            std::cout << "Nama barang: "; std::getline(std::cin, nama);
            std::cout << "Stok: "; std::cin >> stok;
            std::cout << "Tarif per hari: "; std::cin >> tarif;
            std::cout << (tambahPerlengkapan(cabang, kode, nama, stok, tarif) ? "Perlengkapan ditambahkan.\n" : "Gagal menambahkan perlengkapan.\n");
        } else if (pilihan == 4) {
            std::string kodeCabang, kode;
            std::cout << "Kode cabang: "; std::cin >> kodeCabang;
            std::cout << "Kode barang: "; std::cin >> kode;
            std::cout << (hapusPerlengkapan(findCabang(list, kodeCabang), kode) ? "Perlengkapan dihapus.\n" : "Data tidak ditemukan.\n");
        } else if (pilihan == 5) {
            std::string kode, asal, tujuan;
            std::cout << "Kode barang: "; std::cin >> kode;
            std::cout << "Kode cabang asal: "; std::cin >> asal;
            std::cout << "Kode cabang tujuan: "; std::cin >> tujuan;
            std::cout << (pindahPerlengkapan(list, kode, asal, tujuan) ? "Perlengkapan dipindahkan.\n" : "Gagal memindahkan perlengkapan.\n");
        } else if (pilihan == 6) {
            tampilkanCabang(list);
        } else if (pilihan == 7) {
            tampilkanSemuaPerlengkapan(list);
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak valid.\n";
        }
    }
}

void menuTransaksi(TreeTransaksi& tree, ListCabang& list) {
    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n--- MENU TRANSAKSI BST ---\n"
                  << "1. Catat penyewaan\n2. Cari kode transaksi\n3. Hapus transaksi\n"
                  << "4. Tampilkan inorder\n5. Tampilkan preorder\n6. Tampilkan postorder\n"
                  << "7. Statistik dan pendapatan\n8. Laporan rentang kode\n0. Kembali\nPilihan: ";
        if (!(std::cin >> pilihan)) {
            std::cin.clear();
            bersihkanInput();
            pilihan = -1;
        } else if (pilihan == 1) {
            std::string kode, cabang, barang, penyewa;
            int hari;
            std::cout << "Kode transaksi: "; std::cin >> kode;
            std::cout << "Kode cabang: "; std::cin >> cabang;
            std::cout << "Kode barang: "; std::cin >> barang;
            bersihkanInput();
            std::cout << "Nama penyewa: "; std::getline(std::cin, penyewa);
            std::cout << "Lama sewa (hari): "; std::cin >> hari;
            std::cout << (tambahTransaksi(tree, list, kode, cabang, barang, penyewa, hari) ? "Transaksi berhasil dicatat.\n" : "Gagal: periksa kode unik, cabang, barang, stok, dan durasi.\n");
        } else if (pilihan == 2) {
            std::string kode;
            std::cout << "Kode transaksi: "; std::cin >> kode;
            std::cout << (cariKodeTransaksi(tree.root, kode) ? "Transaksi ditemukan.\n" : "Transaksi tidak ditemukan.\n");
        } else if (pilihan == 3) {
            std::string kode;
            std::cout << "Kode transaksi: "; std::cin >> kode;
            std::cout << (hapusTransaksi(tree, kode) ? "Transaksi dihapus dari BST.\n" : "Transaksi tidak ditemukan.\n");
        } else if (pilihan == 4) {
            tampilkanInOrder(tree.root);
        } else if (pilihan == 5) {
            tampilkanPreOrder(tree.root);
        } else if (pilihan == 6) {
            tampilkanPostOrder(tree.root);
        } else if (pilihan == 7) {
            std::cout << "Jumlah transaksi: " << jumlahTransaksi(tree.root)
                      << "\nTinggi BST: " << tinggiTree(tree.root)
                      << "\nTotal pendapatan tercatat: Rp" << totalPendapatan(tree.root) << '\n';
        } else if (pilihan == 8) {
            std::string awal, akhir;
            std::cout << "Kode awal: "; std::cin >> awal;
            std::cout << "Kode akhir: "; std::cin >> akhir;
            if (awal <= akhir) {
                laporanRentangKode(tree.root, awal, akhir);
            } else {
                std::cout << "Rentang tidak valid: kode awal lebih besar dari kode akhir.\n";
            }
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak valid.\n";
        }
    }
}
}

int main() {
    ListCabang cabang;
    TreeTransaksi transaksi;
    createListCabang(cabang);
    createTree(transaksi);

    int pilihan = -1;
    while (pilihan != 0) {
        std::cout << "\n====================================\n"
                  << " RENTAL PERLENGKAPAN BERKEMAH\n"
                  << "====================================\n"
                  << "1. Kelola cabang dan perlengkapan\n"
                  << "2. Kelola transaksi penyewaan\n"
                  << "0. Keluar\nPilihan: ";
        if (!(std::cin >> pilihan)) {
            std::cin.clear();
            bersihkanInput();
            pilihan = -1;
        } else if (pilihan == 1) {
            menuCabang(cabang);
        } else if (pilihan == 2) {
            menuTransaksi(transaksi, cabang);
        } else if (pilihan != 0) {
            std::cout << "Pilihan tidak valid.\n";
        }
    }

    hapusSemuaTransaksi(transaksi.root);
    hapusSemuaData(cabang);
    std::cout << "Program selesai.\n";
    return 0;
}
