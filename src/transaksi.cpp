#include "transaksi.h"

#include <iostream>

namespace {
// I.S. Data transaksi valid dan siap disimpan.
// F.S. Menghasilkan node baru tanpa anak.
NodeTransaksi* buatNode(const Transaksi& data) {
    return new NodeTransaksi{data, nullptr, nullptr};
}

// I.S. Root menunjuk BST valid dan kode data belum ada.
// F.S. Data disisipkan sesuai aturan BST; root terbaru dikembalikan.
NodeTransaksi* sisipkan(NodeTransaksi* root, const Transaksi& data) {
    if (root == nullptr) {
        return buatNode(data);
    }
    if (data.kodeTransaksi < root->info.kodeTransaksi) {
        root->left = sisipkan(root->left, data);
    } else if (data.kodeTransaksi > root->info.kodeTransaksi) {
        root->right = sisipkan(root->right, data);
    }
    return root;
}

// I.S. Root BST dan kode transaksi diberikan.
// F.S. Mengembalikan alamat node jika ditemukan, atau nullptr.
NodeTransaksi* cariNode(NodeTransaksi* root, const std::string& kode) {
    NodeTransaksi* current = root;
    while (current != nullptr && current->info.kodeTransaksi != kode) {
        current = kode < current->info.kodeTransaksi ? current->left : current->right;
    }
    return current;
}

// I.S. Root subtree BST tidak nullptr.
// F.S. Mengembalikan node berkode terkecil pada subtree.
NodeTransaksi* nodeMinimum(NodeTransaksi* root) {
    NodeTransaksi* current = root;
    while (current != nullptr && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// I.S. Root subtree BST dan kode target diberikan.
// F.S. Node target dihapus jika ada; root subtree terbaru dikembalikan.
NodeTransaksi* hapusNode(NodeTransaksi* root, const std::string& kode, bool& berhasil) {
    if (root == nullptr) {
        return nullptr;
    }
    if (kode < root->info.kodeTransaksi) {
        root->left = hapusNode(root->left, kode, berhasil);
    } else if (kode > root->info.kodeTransaksi) {
        root->right = hapusNode(root->right, kode, berhasil);
    } else {
        berhasil = true;
        if (root->left == nullptr) {
            NodeTransaksi* pengganti = root->right;
            delete root;
            return pengganti;
        }
        if (root->right == nullptr) {
            NodeTransaksi* pengganti = root->left;
            delete root;
            return pengganti;
        }
        NodeTransaksi* successor = nodeMinimum(root->right);
        root->info = successor->info;
        bool nodePenggantiTerhapus = false;
        root->right = hapusNode(root->right, successor->info.kodeTransaksi, nodePenggantiTerhapus);
        (void)nodePenggantiTerhapus;
    }
    return root;
}

// I.S. Data transaksi terdefinisi.
// F.S. Informasi transaksi dicetak ke layar.
void cetakTransaksi(const Transaksi& data) {
    std::cout << data.kodeTransaksi << " | " << data.kodeBarang << " | " << data.kodeCabang
              << " | " << data.namaPenyewa << " | " << data.lamaHari
              << " hari | Rp" << data.totalBiaya
              << " | " << (data.sudahDikembalikan ? "Dikembalikan" : "Masih disewa") << '\n';
}
}

void createTree(TreeTransaksi& tree) {
    // I.S. Tree transaksi boleh belum terinisialisasi.
    // F.S. Root tree bernilai nullptr.
    tree.root = nullptr;
}

bool adaReferensiPerlengkapan(NodeTransaksi* root, const std::string& kodeCabang, const std::string& kodeBarang) {
    // I.S. Root BST dan identitas perlengkapan diberikan.
    // F.S. Mengembalikan true jika ada transaksi yang masih merujuk cabang dan perlengkapan.
    bool ditemukan = false;
    if (root != nullptr) {
        ditemukan = (root->info.kodeCabang == kodeCabang && root->info.kodeBarang == kodeBarang)
                    || adaReferensiPerlengkapan(root->left, kodeCabang, kodeBarang)
                    || adaReferensiPerlengkapan(root->right, kodeCabang, kodeBarang);
    }
    return ditemukan;
}

bool hapusPerlengkapanAman(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeCabang, const std::string& kodeBarang) {
    // I.S. Data cabang, perlengkapan, dan BST transaksi terdefinisi.
    // F.S. Perlengkapan dihapus hanya jika tidak memiliki referensi transaksi.
    bool berhasil = false;
    if (!adaReferensiPerlengkapan(tree.root, kodeCabang, kodeBarang)) {
        berhasil = hapusPerlengkapan(findCabang(cabang, kodeCabang), kodeBarang);
    }
    return berhasil;
}

bool pindahPerlengkapanAman(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeBarang,
                            const std::string& asal, const std::string& tujuan) {
    // I.S. Data cabang, perlengkapan, dan BST transaksi terdefinisi.
    // F.S. Perlengkapan dipindahkan hanya jika tidak memiliki referensi transaksi.
    bool berhasil = false;
    if (!adaReferensiPerlengkapan(tree.root, asal, kodeBarang)) {
        berhasil = pindahPerlengkapan(cabang, kodeBarang, asal, tujuan);
    }
    return berhasil;
}

bool cariKodeTransaksi(NodeTransaksi* root, const std::string& kode) {
    // I.S. Root BST dan kode transaksi diberikan.
    // F.S. Mengembalikan true jika kode ditemukan.
    bool ditemukan = false;
    NodeTransaksi* current = root;
    while (current != nullptr && !ditemukan) {
        if (kode == current->info.kodeTransaksi) {
            ditemukan = true;
        } else if (kode < current->info.kodeTransaksi) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return ditemukan;
}

bool tambahTransaksi(TreeTransaksi& tree, ListCabang& cabang, const std::string& kodeTransaksi,
                     const std::string& kodeCabang, const std::string& kodeBarang,
                     const std::string& namaPenyewa, int lamaHari) {
    // I.S. Data transaksi, cabang, dan perlengkapan diberikan.
    // F.S. Transaksi tercatat pada BST dan stok berkurang jika semua validasi terpenuhi.
    Cabang* lokasi = findCabang(cabang, kodeCabang);
    Perlengkapan* barang = findPerlengkapan(lokasi, kodeBarang);
    bool valid = !kodeTransaksi.empty() && !namaPenyewa.empty() && lamaHari > 0
                 && !cariKodeTransaksi(tree.root, kodeTransaksi)
                 && barang != nullptr && barang->stok > 0
                 && barang->tarifPerHari >= 0.0 && barang->tarifPerHari <= 1.7976931348623157e308
                 && (barang->tarifPerHari == 0.0
                     || static_cast<double>(lamaHari) <= 1.7976931348623157e308 / barang->tarifPerHari);
    if (valid) {
        Transaksi data{kodeTransaksi, kodeBarang, kodeCabang, namaPenyewa, lamaHari,
                       barang->tarifPerHari * lamaHari, false};
        tree.root = sisipkan(tree.root, data);
        barang->stok -= 1;
        barang->tersedia = barang->stok > 0;
    }
    return valid;
}

bool kembalikanTransaksi(TreeTransaksi& tree, ListCabang& cabang, const std::string& kode) {
    // I.S. Transaksi aktif dan perlengkapan asal masih tercatat pada cabang.
    // F.S. Satu unit stok dikembalikan tepat satu kali dan transaksi ditandai selesai.
    NodeTransaksi* node = cariNode(tree.root, kode);
    bool berhasil = false;
    if (node != nullptr && !node->info.sudahDikembalikan) {
        Cabang* lokasi = findCabang(cabang, node->info.kodeCabang);
        Perlengkapan* barang = findPerlengkapan(lokasi, node->info.kodeBarang);
        if (barang != nullptr && barang->stok < 2147483647) {
            barang->stok += 1;
            barang->tersedia = true;
            node->info.sudahDikembalikan = true;
            berhasil = true;
        }
    }
    return berhasil;
}

bool hapusTransaksiAman(TreeTransaksi& tree, const std::string& kode) {
    // I.S. Kode transaksi diberikan.
    // F.S. Catatan hanya boleh dihapus setelah barang dikembalikan.
    NodeTransaksi* node = cariNode(tree.root, kode);
    bool berhasil = node != nullptr && node->info.sudahDikembalikan;
    if (berhasil) {
        berhasil = hapusTransaksi(tree, kode);
    }
    return berhasil;
}

bool hapusTransaksi(TreeTransaksi& tree, const std::string& kode) {
    // I.S. Tree transaksi terdefinisi.
    // F.S. Node transaksi dihapus dari BST jika ditemukan.
    bool berhasil = false;
    tree.root = hapusNode(tree.root, kode, berhasil);
    return berhasil;
}

void tampilkanInOrder(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Data transaksi ditampilkan secara inorder.
    if (root != nullptr) {
        tampilkanInOrder(root->left);
        cetakTransaksi(root->info);
        tampilkanInOrder(root->right);
    }
}

void tampilkanPreOrder(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Data transaksi ditampilkan secara preorder.
    if (root != nullptr) {
        cetakTransaksi(root->info);
        tampilkanPreOrder(root->left);
        tampilkanPreOrder(root->right);
    }
}

void tampilkanPostOrder(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Data transaksi ditampilkan secara postorder.
    if (root != nullptr) {
        tampilkanPostOrder(root->left);
        tampilkanPostOrder(root->right);
        cetakTransaksi(root->info);
    }
}

int jumlahTransaksi(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Mengembalikan jumlah seluruh node transaksi.
    int jumlah = 0;
    if (root != nullptr) {
        jumlah = 1 + jumlahTransaksi(root->left) + jumlahTransaksi(root->right);
    }
    return jumlah;
}

int tinggiTree(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Mengembalikan tinggi tree dengan tinggi tree kosong = 0.
    int tinggi = 0;
    if (root != nullptr) {
        int tinggiKiri = tinggiTree(root->left);
        int tinggiKanan = tinggiTree(root->right);
        tinggi = 1 + (tinggiKiri > tinggiKanan ? tinggiKiri : tinggiKanan);
    }
    return tinggi;
}

double totalPendapatan(NodeTransaksi* root) {
    // I.S. Root BST diberikan.
    // F.S. Mengembalikan jumlah biaya seluruh transaksi yang tersimpan.
    double total = 0.0;
    if (root != nullptr) {
        total = root->info.totalBiaya + totalPendapatan(root->left) + totalPendapatan(root->right);
    }
    return total;
}

void laporanRentangKode(NodeTransaksi* root, const std::string& awal, const std::string& akhir) {
    // I.S. Root BST dan batas rentang kode diberikan.
    // F.S. Transaksi dengan kode dalam rentang inklusif ditampilkan.
    if (root != nullptr) {
        if (root->info.kodeTransaksi > awal) {
            laporanRentangKode(root->left, awal, akhir);
        }
        if (root->info.kodeTransaksi >= awal && root->info.kodeTransaksi <= akhir) {
            cetakTransaksi(root->info);
        }
        if (root->info.kodeTransaksi < akhir) {
            laporanRentangKode(root->right, awal, akhir);
        }
    }
}

void hapusSemuaTransaksi(NodeTransaksi*& root) {
    // I.S. Root BST mungkin berisi node.
    // F.S. Seluruh node dibebaskan dan root menjadi nullptr.
    if (root != nullptr) {
        hapusSemuaTransaksi(root->left);
        hapusSemuaTransaksi(root->right);
        delete root;
        root = nullptr;
    }
}
