#include "cabang.h"
#include "transaksi.h"

#include <cassert>
#include <iostream>

int main() {
    // Nilai non-finite dibentuk saat runtime tanpa library matematika tambahan.
    volatile double nol = 0.0;
    const double takHingga = 1.0 / nol;
    const double bukanAngka = nol / nol;
    ListCabang cabang;
    TreeTransaksi transaksi;
    createListCabang(cabang);
    createTree(transaksi);

    assert(jumlahTransaksi(transaksi.root) == 0);
    assert(tinggiTree(transaksi.root) == 0);
    assert(totalPendapatan(transaksi.root) == 0.0);

    assert(tambahCabang(cabang, "CB01", "Cabang Utama", "Bandung"));
    assert(tambahCabang(cabang, "CB02", "Cabang Kedua", "Jakarta"));
    assert(!tambahCabang(cabang, "CB01", "Duplikat", "Alamat"));
    assert(!tambahCabang(cabang, "", "Tanpa Kode", "Alamat"));

    assert(tambahPerlengkapan(findCabang(cabang, "CB01"), "BRG01", "Tenda", 3, 50000.0));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB01"), "BRG01", "Tenda lain", 1, 10000.0));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB01"), "BRG02", "Stok negatif", -1, 10000.0));
    assert(!tambahPerlengkapan(nullptr, "BRG03", "Cabang tidak ada", 1, 10000.0));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB02"), "BRG04", "Tarif tak hingga", 1, takHingga));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB02"), "BRG05", "Tarif NaN", 1, bukanAngka));
    assert(!tambahPerlengkapan(findCabang(cabang, "CB02"), "BRG06", "Tarif negatif", 1, -1.0));

    assert(tambahTransaksi(transaksi, cabang, "TR002", "CB01", "BRG01", "Alya", 2));
    assert(tambahTransaksi(transaksi, cabang, "TR001", "CB01", "BRG01", "Bima", 1));
    assert(tambahTransaksi(transaksi, cabang, "TR003", "CB01", "BRG01", "Citra", 3));
    assert(!tambahTransaksi(transaksi, cabang, "TR001", "CB01", "BRG01", "Duplikat", 1));
    assert(!tambahTransaksi(transaksi, cabang, "TR004", "CB01", "BRG01", "Durasi nol", 0));
    assert(!tambahTransaksi(transaksi, cabang, "TR005", "CB01", "BRG01", "Stok habis", 1));

    Perlengkapan* barang = findPerlengkapan(findCabang(cabang, "CB01"), "BRG01");
    assert(barang != nullptr && barang->stok == 0 && !barang->tersedia);
    assert(cariKodeTransaksi(transaksi.root, "TR001"));
    assert(adaReferensiPerlengkapan(transaksi.root, "CB01", "BRG01"));
    assert(!adaReferensiPerlengkapan(transaksi.root, "CB02", "BRG01"));
    assert(!cariKodeTransaksi(transaksi.root, "TR999"));
    assert(jumlahTransaksi(transaksi.root) == 3);
    assert(tinggiTree(transaksi.root) == 2);
    assert(totalPendapatan(transaksi.root) == 300000.0);

    // TR002 adalah root dengan dua anak; penghapusan menguji successor inorder.
    assert(!hapusTransaksiAman(transaksi, "TR002"));
    assert(kembalikanTransaksi(transaksi, cabang, "TR002"));
    assert(!kembalikanTransaksi(transaksi, cabang, "TR002"));
    assert(!hapusTransaksiAman(transaksi, "TR001"));
    assert(hapusTransaksiAman(transaksi, "TR002"));
    assert(!hapusTransaksi(transaksi, "TR002"));
    assert(jumlahTransaksi(transaksi.root) == 2);
    assert(barang->stok == 1 && barang->tersedia);
    assert(cariKodeTransaksi(transaksi.root, "TR001"));
    assert(cariKodeTransaksi(transaksi.root, "TR003"));

    assert(adaReferensiPerlengkapan(transaksi.root, "CB01", "BRG01"));
    // Operasi bisnis aman harus menolak mutasi yang merusak referensi historis.
    assert(!pindahPerlengkapanAman(transaksi, cabang, "BRG01", "CB01", "CB02"));
    assert(!hapusPerlengkapanAman(transaksi, cabang, "CB01", "BRG01"));
    assert(findPerlengkapan(findCabang(cabang, "CB01"), "BRG01") != nullptr);
    hapusSemuaTransaksi(transaksi.root);
    assert(!adaReferensiPerlengkapan(transaksi.root, "CB01", "BRG01"));
    assert(pindahPerlengkapanAman(transaksi, cabang, "BRG01", "CB01", "CB02"));
    assert(findPerlengkapan(findCabang(cabang, "CB01"), "BRG01") == nullptr);
    assert(findPerlengkapan(findCabang(cabang, "CB02"), "BRG01") != nullptr);
    assert(!hapusCabang(cabang, "CB02"));
    assert(hapusPerlengkapanAman(transaksi, cabang, "CB02", "BRG01"));
    assert(hapusCabang(cabang, "CB02"));

    hapusSemuaData(cabang);
    assert(transaksi.root == nullptr);
    assert(cabang.first == nullptr && cabang.last == nullptr);

    std::cout << "Semua smoke test berhasil.\n";
    return 0;
}
