#include "mll.h"
#include <cctype>
#include <cstdlib>

// Membaca satu baris penuh dari console. Nama dan jabatan yang berisi spasi
// terbaca utuh dan tidak ada sisa newline di buffer.
string bacaBaris(const string &label) {
    string baris;
    cout << label;
    if (!getline(cin, baris)) {
        return "";
    }
    size_t awal = baris.find_first_not_of(" \t\r");
    if (awal == string::npos) {
        return "";
    }
    size_t akhir = baris.find_last_not_of(" \t\r");
    return baris.substr(awal, akhir - awal + 1);
}

// Memeriksa apakah teks hanya berisi angka (menu dibaca sebagai teks lebih dulu)
bool hanyaAngka(const string &teks) {
    if (teks.empty() || teks.size() > 3) {
        return false;
    }
    for (size_t i = 0; i < teks.size(); i++) {
        if (!isdigit((unsigned char)teks[i])) {
            return false;
        }
    }
    return true;
}

// Membebaskan seluruh memori: relasi tiap pegawai, pegawai, lalu shift
void bersihkanList(ListParent &LP, ListChild &LC) {
    while (LP.first != NULL) {
        adrParent P = LP.first;
        while (P->firstRelasi != NULL) {
            deleteRelasi(P, P->firstRelasi);
        }
        deleteParent(LP, P);
    }
    while (LC.first != NULL) {
        deleteChild(LC, LC.first);
    }
}

void tampilMenu() {
    cout << "\n====================================================" << endl;
    cout << "       APLIKASI PENGELOLAAN DATA KERJA PEGAWAI" << endl;
    cout << "         (Multi Linked List - Model ke-2)" << endl;
    cout << "====================================================" << endl;
    cout << "1.  Tambah Data Pegawai (Parent)" << endl;
    cout << "2.  Tambah Data Shift Kerja (Child)" << endl;
    cout << "3.  Tugaskan Pegawai ke Shift Kerja (Tambah Relasi)" << endl;
    cout << "4.  Lepas Penugasan Pegawai dari Shift (Hapus Relasi)" << endl;
    cout << "5.  Hapus Data Pegawai" << endl;
    cout << "6.  Hapus Data Shift Kerja" << endl;
    cout << "7.  Tampilkan Semua Pegawai Beserta Shift Kerjanya" << endl;
    cout << "8.  Tampilkan Daftar Pegawai pada Shift Tertentu" << endl;
    cout << "9.  Tampilkan Daftar Shift Milik Pegawai Tertentu" << endl;
    cout << "10. Tampilkan Rekapitulasi Beban Shift (Terpadat & Tersedikit)" << endl;
    cout << "0.  Keluar" << endl;
    cout << "====================================================" << endl;
}

int main() {
    ListParent LP;
    ListChild LC;
    createListParent(LP);
    createListChild(LC);

    int pilihan = -1;
    do {
        tampilMenu();
        string masukan = bacaBaris("Pilih menu [0-10]: ");
        if (cin.eof()) {
            pilihan = 0;
            continue;
        }
        if (!hanyaAngka(masukan)) {
            cout << "[Peringatan] Pilihan tidak valid. Masukkan angka 0 sampai 10." << endl;
            pilihan = -1;
            continue;
        }
        pilihan = atoi(masukan.c_str());

        if (pilihan == 1) {
            infotypeParent dataPegawai;
            cout << "\n--- Tambah Data Pegawai ---" << endl;
            dataPegawai.idPegawai = bacaBaris("ID Pegawai : ");
            dataPegawai.nama      = bacaBaris("Nama       : ");
            dataPegawai.jabatan   = bacaBaris("Jabatan    : ");
            tambahPegawai(LP, dataPegawai);

        } else if (pilihan == 2) {
            infotypeChild dataShift;
            cout << "\n--- Tambah Data Shift Kerja ---" << endl;
            dataShift.kodeShift  = bacaBaris("Kode Shift  : ");
            dataShift.namaShift  = bacaBaris("Nama Shift  : ");
            dataShift.jamMulai   = bacaBaris("Jam Mulai   : ");
            dataShift.jamSelesai = bacaBaris("Jam Selesai : ");
            tambahShift(LC, dataShift);

        } else if (pilihan == 3) {
            cout << "\n--- Tugaskan Pegawai ke Shift Kerja ---" << endl;
            string idPegawai = bacaBaris("ID Pegawai : ");
            string kodeShift = bacaBaris("Kode Shift : ");
            hubungkanPegawaiShift(LP, LC, idPegawai, kodeShift);

        } else if (pilihan == 4) {
            cout << "\n--- Lepas Penugasan Pegawai dari Shift ---" << endl;
            string idPegawai = bacaBaris("ID Pegawai : ");
            string kodeShift = bacaBaris("Kode Shift : ");
            lepasPenugasan(LP, idPegawai, kodeShift);

        } else if (pilihan == 5) {
            cout << "\n--- Hapus Data Pegawai ---" << endl;
            string idPegawai = bacaBaris("ID Pegawai yang dihapus : ");
            hapusDataPegawai(LP, idPegawai);

        } else if (pilihan == 6) {
            cout << "\n--- Hapus Data Shift Kerja ---" << endl;
            string kodeShift = bacaBaris("Kode Shift yang dihapus : ");
            hapusDataShift(LP, LC, kodeShift);

        } else if (pilihan == 7) {
            tampilSemuaPegawaiBesertaShift(LP);

        } else if (pilihan == 8) {
            cout << "\n--- Cari Pegawai pada Shift Tertentu ---" << endl;
            string kodeShift = bacaBaris("Kode Shift : ");
            tampilPegawaiPadaShift(LP, LC, kodeShift);

        } else if (pilihan == 9) {
            cout << "\n--- Cari Shift Milik Pegawai Tertentu ---" << endl;
            string idPegawai = bacaBaris("ID Pegawai : ");
            tampilShiftMilikPegawai(LP, idPegawai);

        } else if (pilihan == 10) {
            tampilRekapBebanKerja(LP);

        } else if (pilihan == 0) {
            cout << "\nTerima kasih telah menggunakan aplikasi Data Kerja Pegawai." << endl;

        } else {
            cout << "[Peringatan] Pilihan tidak valid. Masukkan angka 0 sampai 10." << endl;
        }
    } while (pilihan != 0);

    bersihkanList(LP, LC);
    return 0;
}
