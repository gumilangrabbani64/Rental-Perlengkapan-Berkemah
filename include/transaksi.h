#ifndef TRANSAKSI_H
#define TRANSAKSI_H

#include "cabang.h"
#include <string>

struct Transaksi {
    std::string kodeTransaksi;
    std::string kodeBarang;
    std::string kodeCabang;
    std::string namaPenyewa;
    int lamaHari;
    double totalBiaya;
    bool sudahDikembalikan;
};

struct NodeTransaksi {
    Transaksi info;
    NodeTransaksi* left;
    NodeTransaksi* right;
};

struct TreeTransaksi {
    NodeTransaksi* root;
};

void createTree(TreeTransaksi& tree);
bool cariKodeTransaksi(NodeTransaksi* root, const std::string& kode);
bool adaReferensiPerlengkapan(NodeTransaksi* root, const std::string& kodeCabang, const std::string& kodeBarang);
bool hapusPerlengkapanAman(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeCabang, const std::string& kodeBarang);
bool pindahPerlengkapanAman(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeBarang, const std::string& asal, const std::string& tujuan);
bool tambahTransaksi(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeTransaksi,
                     const std::string& kodeCabang, const std::string& kodeBarang,
                     const std::string& namaPenyewa, int lamaHari);
bool kembalikanTransaksi(TreeTransaksi& tree, ListCabang& cabang, const std::string& kode);
bool hapusTransaksiAman(TreeTransaksi& tree, const std::string& kode);
bool hapusTransaksi(TreeTransaksi& tree, const std::string& kode);
void tampilkanInOrder(NodeTransaksi* root);
void tampilkanPreOrder(NodeTransaksi* root);
void tampilkanPostOrder(NodeTransaksi* root);
int jumlahTransaksi(NodeTransaksi* root);
int tinggiTree(NodeTransaksi* root);
double totalPendapatan(NodeTransaksi* root);
void laporanRentangKode(NodeTransaksi* root, const std::string& awal, const std::string& akhir);
void hapusSemuaTransaksi(NodeTransaksi*& root);

#endif
