#ifndef CABANG_H
#define CABANG_H

#include <string>

struct Perlengkapan {
    std::string kodeBarang;
    std::string nama;
    int stok;
    double tarifPerHari;
    bool tersedia;
    Perlengkapan* next;
};

struct Cabang {
    std::string kodeCabang;
    std::string nama;
    std::string alamat;
    Perlengkapan* first;
    Cabang* next;
    Cabang* prev;
};

struct ListCabang {
    Cabang* first;
    Cabang* last;
};

void createListCabang(ListCabang& list);
Cabang* findCabang(ListCabang& list, const std::string& kodeCabang);
Perlengkapan* findPerlengkapan(Cabang* cabang, const std::string& kodeBarang);
bool tambahCabang(ListCabang& list, const std::string& kode, const std::string& nama, const std::string& alamat);
bool hapusCabang(ListCabang& list, const std::string& kode);
bool tambahPerlengkapan(Cabang* cabang, const std::string& kode, const std::string& nama, int stok, double tarif);
bool hapusPerlengkapan(Cabang* cabang, const std::string& kode);
bool pindahPerlengkapan(ListCabang& list, const std::string& kodeBarang, const std::string& asal, const std::string& tujuan);
void tampilkanCabang(ListCabang& list);
void tampilkanSemuaPerlengkapan(ListCabang& list);
void hapusSemuaData(ListCabang& list);

#endif
