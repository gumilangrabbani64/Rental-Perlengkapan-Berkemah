#include "cabang.h"
#include "transaksi.h"

#include <cassert>
#include <iostream>

int main() {
    ListCabang cabang;
    TreeTransaksi transaksi;
    createListCabang(cabang);
    createTree(transaksi);

    assert(tambahCabang(cabang, "CB01", "Cabang Utama", "Bandung"));
    assert(tambahCabang(cabang, "CB02", "Cabang Kedua", "Jakarta"));
    assert(!tambahCabang(cabang, "CB01", "Duplikat", "Alamat"));
    assert(tambahPerlengkapan(findCabang(cabang, "CB01"), "BRG01", "Tenda", 2, 50000.0));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB01"), "BRG01", "Tenda lain", 1, 10000.0));

    assert(tambahTransaksi(transaksi, cabang, "TR002", "CB01", "BRG01", "Alya", 2));
    assert(tambahTransaksi(transaksi, cabang, "TR001", "CB01", "BRG01", "Bima", 1));
    assert(!tambahTransaksi(transaksi, cabang, "TR001", "CB01", "BRG01", "Citra", 1));
    assert(!tambahTransaksi(transaksi, cabang, "TR003", "CB01", "BRG01", "Doni", 1));

    Perlengkapan* barang = findPerlengkapan(findCabang(cabang, "CB01"), "BRG01");
    assert(barang != nullptr && barang->stok == 0 && !barang->tersedia);
    assert(cariKodeTransaksi(transaksi.root, "TR001"));
    assert(!cariKodeTransaksi(transaksi.root, "TR999"));
    assert(jumlahTransaksi(transaksi.root) == 2);
    assert(tinggiTree(transaksi.root) == 2);
    assert(totalPendapatan(transaksi.root) == 150000.0);

    assert(hapusTransaksi(transaksi, "TR002"));
    assert(!hapusTransaksi(transaksi, "TR002"));
    assert(jumlahTransaksi(transaksi.root) == 1);

    assert(pindahPerlengkapan(cabang, "BRG01", "CB01", "CB02"));
    assert(findPerlengkapan(findCabang(cabang, "CB01"), "BRG01") == nullptr);
    assert(findPerlengkapan(findCabang(cabang, "CB02"), "BRG01") != nullptr);
    assert(!hapusCabang(cabang, "CB02"));

    hapusSemuaTransaksi(transaksi.root);
    hapusSemuaData(cabang);
    assert(transaksi.root == nullptr);
    assert(cabang.first == nullptr && cabang.last == nullptr);

    std::cout << "Semua smoke test berhasil.\n";
    return 0;
}
