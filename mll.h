#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// Tipe Data Informasi Parent (Pegawai)
struct Pegawai {
    string idPegawai;
    string nama;
    string jabatan;
};
typedef Pegawai infotypeParent;

// Tipe Data Informasi Child (Shift Kerja)
struct Shift {
    string kodeShift;
    string namaShift;
    string jamMulai;
    string jamSelesai;
};
typedef Shift infotypeChild;

// Definisi Pointer Elemen
typedef struct elmParent *adrParent;
typedef struct elmRelasi *adrRelasi;
typedef struct elmChild  *adrChild;

// Struktur Elemen Relasi (Single Linked List lokal pada Parent)
struct elmRelasi {
    adrChild toShift;
    adrRelasi next;
};

// Struktur Elemen Parent (Double Linked List)
struct elmParent {
    infotypeParent info;
    adrParent next;
    adrParent prev;
    adrRelasi firstRelasi;
};

// Struktur Elemen Child (Single Linked List)
struct elmChild {
    infotypeChild info;
    adrChild next;
};

// Struktur List Utama
struct ListParent {
    adrParent first;
    adrParent last;
};

struct ListChild {
    adrChild first;
};

// Prosedur dan Fungsi Dasar (Primitif ADT)
void createListParent(ListParent &LP);
void createListChild(ListChild &LC);
adrParent alokasiParent(infotypeParent data);
adrChild alokasiChild(infotypeChild data);
adrRelasi alokasiRelasi(adrChild S);

void insertLastParent(ListParent &LP, adrParent P);
void insertFirstChild(ListChild &LC, adrChild C);
void insertAfterRelasi(adrParent &P, adrRelasi prec, adrRelasi R);

void deleteParent(ListParent &LP, adrParent P);
void deleteChild(ListChild &LC, adrChild C);
void deleteRelasi(adrParent &P, adrRelasi R);

adrParent findParent(ListParent LP, string idPegawai);
adrChild findChild(ListChild LC, string kodeShift);
adrRelasi findRelasi(adrParent P, string kodeShift);

// Prosedur dan Fungsi Utama Aplikasi
void tambahPegawai(ListParent &LP, infotypeParent data);
void tambahShift(ListChild &LC, infotypeChild data);
void hubungkanPegawaiShift(ListParent &LP, ListChild LC, string idPegawai, string kodeShift);
void lepasPenugasan(ListParent &LP, string idPegawai, string kodeShift);
void hapusDataPegawai(ListParent &LP, string idPegawai);
void hapusDataShift(ListParent &LP, ListChild &LC, string kodeShift);
void tampilSemuaPegawaiBesertaShift(ListParent LP);
void tampilPegawaiPadaShift(ListParent LP, ListChild LC, string kodeShift);
void tampilShiftMilikPegawai(ListParent LP, string idPegawai);
int hitungShiftPegawai(adrParent P);
void tampilRekapBebanKerja(ListParent LP);

#endif
