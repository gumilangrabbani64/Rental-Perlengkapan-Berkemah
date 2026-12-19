#include "cabang.h"

#include <iostream>
#include <iomanip>
#include <cmath>

void createListCabang(ListCabang& list) {
    // I.S. List cabang boleh belum terinisialisasi.
    // F.S. List cabang kosong.
    list.first = nullptr;
    list.last = nullptr;
}

Cabang* findCabang(ListCabang& list, const std::string& kodeCabang) {
    // I.S. List cabang terdefinisi.
    // F.S. Mengembalikan alamat cabang dengan kode yang dicari, atau nullptr.
    Cabang* current = list.first;
    while (current != nullptr && current->kodeCabang != kodeCabang) {
        current = current->next;
    }
    return current;
}

Perlengkapan* findPerlengkapan(Cabang* cabang, const std::string& kodeBarang) {
    // I.S. Cabang boleh nullptr.
    // F.S. Mengembalikan alamat perlengkapan jika ditemukan, atau nullptr.
    Perlengkapan* current = cabang == nullptr ? nullptr : cabang->first;
    while (current != nullptr && current->kodeBarang != kodeBarang) {
        current = current->next;
    }
    return current;
}

bool tambahCabang(ListCabang& list, const std::string& kode, const std::string& nama, const std::string& alamat) {
    // I.S. List cabang terdefinisi dan data cabang diberikan.
    // F.S. Cabang baru ditambahkan di akhir jika kode belum digunakan.
    bool berhasil = false;
    if (!kode.empty() && !nama.empty() && findCabang(list, kode) == nullptr) {
        Cabang* baru = new Cabang{kode, nama, alamat, nullptr, nullptr, list.last};
        if (list.last == nullptr) {
            list.first = baru;
        } else {
            list.last->next = baru;
        }
        list.last = baru;
        berhasil = true;
    }
    return berhasil;
}

bool hapusCabang(ListCabang& list, const std::string& kode) {
    // I.S. List cabang terdefinisi.
    // F.S. Cabang dihapus jika ditemukan dan tidak memiliki perlengkapan.
    Cabang* target = findCabang(list, kode);
    bool berhasil = target != nullptr && target->first == nullptr;
    if (berhasil) {
        if (target->prev != nullptr) {
            target->prev->next = target->next;
        } else {
            list.first = target->next;
        }
        if (target->next != nullptr) {
            target->next->prev = target->prev;
        } else {
            list.last = target->prev;
        }
        delete target;
    }
    return berhasil;
}

bool tambahPerlengkapan(Cabang* cabang, const std::string& kode, const std::string& nama, int stok, double tarif) {
    // I.S. Cabang terdefinisi dan data perlengkapan diberikan.
    // F.S. Perlengkapan baru disisipkan di awal list child jika data valid dan kode unik pada cabang.
    bool berhasil = false;
    if (cabang != nullptr && !kode.empty() && !nama.empty() && stok >= 0 && std::isfinite(tarif) && tarif >= 0.0
        && findPerlengkapan(cabang, kode) == nullptr) {
        Perlengkapan* baru = new Perlengkapan{kode, nama, stok, tarif, stok > 0, cabang->first};
        cabang->first = baru;
        berhasil = true;
    }
    return berhasil;
}

bool hapusPerlengkapan(Cabang* cabang, const std::string& kode) {
    // I.S. Cabang terdefinisi.
    // F.S. Perlengkapan dihapus jika ditemukan.
    Perlengkapan* previous = nullptr;
    Perlengkapan* current = cabang == nullptr ? nullptr : cabang->first;
    while (current != nullptr && current->kodeBarang != kode) {
        previous = current;
        current = current->next;
    }
    bool berhasil = current != nullptr;
    if (berhasil) {
        if (previous == nullptr) {
            cabang->first = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
    }
    return berhasil;
}

bool pindahPerlengkapan(ListCabang& list, const std::string& kodeBarang, const std::string& asal, const std::string& tujuan) {
    // I.S. Kode cabang asal dan tujuan diberikan.
    // F.S. Perlengkapan berpindah ke child list cabang tujuan jika kode valid dan tidak duplikat.
    Cabang* cabangAsal = findCabang(list, asal);
    Cabang* cabangTujuan = findCabang(list, tujuan);
    Perlengkapan* target = findPerlengkapan(cabangAsal, kodeBarang);
    bool berhasil = cabangAsal != nullptr && cabangTujuan != nullptr && target != nullptr
                    && cabangAsal != cabangTujuan && findPerlengkapan(cabangTujuan, kodeBarang) == nullptr;
    if (berhasil) {
        Perlengkapan* previous = nullptr;
        Perlengkapan* current = cabangAsal->first;
        while (current != nullptr && current != target) {
            previous = current;
            current = current->next;
        }
        if (previous == nullptr) {
            cabangAsal->first = target->next;
        } else {
            previous->next = target->next;
        }
        target->next = cabangTujuan->first;
        cabangTujuan->first = target;
    }
    return berhasil;
}

void tampilkanCabang(ListCabang& list) {
    // I.S. List cabang terdefinisi.
    // F.S. Seluruh cabang ditampilkan dari awal sampai akhir.
    Cabang* current = list.first;
    if (current == nullptr) {
        std::cout << "Belum ada data cabang.\n";
    }
    while (current != nullptr) {
        std::cout << current->kodeCabang << " | " << current->nama << " | " << current->alamat << '\n';
        current = current->next;
    }
}

void tampilkanSemuaPerlengkapan(ListCabang& list) {
    // I.S. List cabang terdefinisi.
    // F.S. Setiap cabang dan perlengkapannya ditampilkan.
    Cabang* cabang = list.first;
    if (cabang == nullptr) {
        std::cout << "Belum ada data cabang.\n";
    }
    while (cabang != nullptr) {
        std::cout << "\nCabang: " << cabang->nama << " (" << cabang->kodeCabang << ")\n";
        Perlengkapan* barang = cabang->first;
        if (barang == nullptr) {
            std::cout << "  Belum ada perlengkapan.\n";
        }
        while (barang != nullptr) {
            std::cout << "  " << barang->kodeBarang << " | " << barang->nama
                      << " | stok: " << barang->stok << " | tarif/hari: Rp"
                      << std::fixed << std::setprecision(2) << barang->tarifPerHari
                      << " | " << (barang->tersedia ? "Tersedia" : "Habis") << '\n';
            barang = barang->next;
        }
        cabang = cabang->next;
    }
}

void hapusSemuaData(ListCabang& list) {
    // I.S. List cabang mungkin berisi data.
    // F.S. Seluruh child dan parent dibebaskan, list menjadi kosong.
    Cabang* cabang = list.first;
    while (cabang != nullptr) {
        Perlengkapan* barang = cabang->first;
        while (barang != nullptr) {
            Perlengkapan* nextBarang = barang->next;
            delete barang;
            barang = nextBarang;
        }
        Cabang* nextCabang = cabang->next;
        delete cabang;
        cabang = nextCabang;
    }
    list.first = nullptr;
    list.last = nullptr;
}
