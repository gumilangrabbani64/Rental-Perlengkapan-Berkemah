#include "cabang.h"
#include "transaksi.h"

#include <iostream>
#include <limits>
#include <string>

namespace {
template <typename T>
bool bacaAngka(const std::string& prompt, T& nilai) {
    std::cout << prompt;
    if (std::cin >> nilai) {
        return true;
    }
    if (std::cin.eof()) {
        return false;
    }
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Input angka tidak valid. Operasi dibatalkan.\n";
    return false;
}

bool bacaToken(const std::string& prompt, std::string& nilai) {
    std::cout << prompt;
    if (std::cin >> nilai) {
        return true;
    }
    return false;
}

bool bacaBaris(const std::string& prompt, std::string& nilai) {
    std::cout << prompt;
    std::getline(std::cin >> std::ws, nilai);
    return static_cast<bool>(std::cin);
}

void menuCabang(ListCabang& list, TreeTransaksi& tree) {
    int pilihan = -1;
    while (pilihan != 0) {
        if (!bacaAngka("\n--- MENU CABANG & PERLENGKAPAN ---\n"
                       "1. Tambah cabang\n2. Hapus cabang kosong\n3. Tambah perlengkapan\n"
                       "4. Hapus perlengkapan\n5. Pindah perlengkapan\n6. Tampilkan cabang\n"
                       "7. Tampilkan semua perlengkapan\n0. Kembali\nPilihan: ", pilihan)) {
            if (std::cin.eof()) pilihan = 0;
            continue;
        }
        if (pilihan == 1) {
            std::string kode, nama, alamat;
            if (bacaToken("Kode cabang: ", kode) && bacaBaris("Nama cabang: ", nama)
                && bacaBaris("Alamat: ", alamat)) {
                std::cout << (tambahCabang(list, kode, nama, alamat)
                    ? "Cabang ditambahkan.\n" : "Gagal: kode duplikat atau data kosong.\n");
            }
        } else if (pilihan == 2) {
            std::string kode;
            if (bacaToken("Kode cabang: ", kode)) {
                std::cout << (hapusCabang(list, kode)
                    ? "Cabang dihapus.\n"
                    : "Gagal: cabang tidak ditemukan atau masih memiliki perlengkapan.\n");
            }
        } else if (pilihan == 3) {
            std::string kodeCabang, kode, nama;
            int stok = 0;
            double tarif = 0.0;
            if (bacaToken("Kode cabang: ", kodeCabang) && bacaToken("Kode barang: ", kode)
                && bacaBaris("Nama barang: ", nama) && bacaAngka("Stok: ", stok)
                && bacaAngka("Tarif per hari: ", tarif)) {
                std::cout << (tambahPerlengkapan(findCabang(list, kodeCabang), kode, nama, stok, tarif)
                    ? "Perlengkapan ditambahkan.\n" : "Gagal menambahkan perlengkapan.\n");
            }
        } else if (pilihan == 4) {
            std::string kodeCabang, kode;
            if (bacaToken("Kode cabang: ", kodeCabang) && bacaToken("Kode barang: ", kode)) {
                if (adaReferensiPerlengkapan(tree.root, kodeCabang, kode)) {
                    std::cout << "Gagal: perlengkapan masih dirujuk riwayat transaksi.\n";
                } else {
                    std::cout << (hapusPerlengkapan(findCabang(list, kodeCabang), kode)
                        ? "Perlengkapan dihapus.\n" : "Data tidak ditemukan.\n");
                }
            }
        } else if (pilihan == 5) {
            std::string kode, asal, tujuan;
            if (bacaToken("Kode barang: ", kode) && bacaToken("Kode cabang asal: ", asal)
                && bacaToken("Kode cabang tujuan: ", tujuan)) {
                if (adaReferensiPerlengkapan(tree.root, asal, kode)) {
                    std::cout << "Gagal: perlengkapan masih dirujuk riwayat transaksi.\n";
                } else {
                    std::cout << (pindahPerlengkapan(list, kode, asal, tujuan)
                        ? "Perlengkapan dipindahkan.\n" : "Gagal memindahkan perlengkapan.\n");
                }
            }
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
        if (!bacaAngka("\n--- MENU TRANSAKSI BST ---\n"
                       "1. Catat penyewaan\n2. Cari kode transaksi\n3. Hapus transaksi\n"
                       "4. Tampilkan inorder\n5. Tampilkan preorder\n6. Tampilkan postorder\n"
                       "7. Statistik dan pendapatan\n8. Laporan rentang kode\n0. Kembali\nPilihan: ", pilihan)) {
            if (std::cin.eof()) pilihan = 0;
            continue;
        }
        if (pilihan == 1) {
            std::string kode, cabang, barang, penyewa;
            int hari = 0;
            if (bacaToken("Kode transaksi: ", kode) && bacaToken("Kode cabang: ", cabang)
                && bacaToken("Kode barang: ", barang) && bacaBaris("Nama penyewa: ", penyewa)
                && bacaAngka("Lama sewa (hari): ", hari)) {
                std::cout << (tambahTransaksi(tree, list, kode, cabang, barang, penyewa, hari)
                    ? "Transaksi berhasil dicatat.\n"
                    : "Gagal: periksa kode unik, cabang, barang, stok, tarif, dan durasi.\n");
            }
        } else if (pilihan == 2) {
            std::string kode;
            if (bacaToken("Kode transaksi: ", kode)) {
                std::cout << (cariKodeTransaksi(tree.root, kode)
                    ? "Transaksi ditemukan.\n" : "Transaksi tidak ditemukan.\n");
            }
        } else if (pilihan == 3) {
            std::string kode;
            if (bacaToken("Kode transaksi: ", kode)) {
                std::cout << (hapusTransaksi(tree, kode)
                    ? "Transaksi dihapus dari BST (stok tidak dikembalikan).\n"
                    : "Transaksi tidak ditemukan.\n");
            }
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
            if (bacaToken("Kode awal: ", awal) && bacaToken("Kode akhir: ", akhir)) {
                if (awal <= akhir) {
                    laporanRentangKode(tree.root, awal, akhir);
                } else {
                    std::cout << "Rentang tidak valid: kode awal lebih besar dari kode akhir.\n";
                }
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
        if (!bacaAngka("\n====================================\n"
                       " RENTAL PERLENGKAPAN BERKEMAH\n"
                       "====================================\n"
                       "1. Kelola cabang dan perlengkapan\n"
                       "2. Kelola transaksi penyewaan\n"
                       "0. Keluar\nPilihan: ", pilihan)) {
            if (std::cin.eof()) pilihan = 0;
            continue;
        }
        if (pilihan == 1) {
            menuCabang(cabang, transaksi);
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
