#include "mll.h"

// ============================================================
// PROSEDUR DAN FUNGSI DASAR (PRIMITIF ADT)
// ============================================================

void createListParent(ListParent &LP) {
    LP.first = NULL;
    LP.last = NULL;
}

void createListChild(ListChild &LC) {
    LC.first = NULL;
}

adrParent alokasiParent(infotypeParent data) {
    adrParent P = new elmParent;
    P->info = data;
    P->next = NULL;
    P->prev = NULL;
    P->firstRelasi = NULL;
    return P;
}

adrChild alokasiChild(infotypeChild data) {
    adrChild C = new elmChild;
    C->info = data;
    C->next = NULL;
    return C;
}

adrRelasi alokasiRelasi(adrChild S) {
    adrRelasi R = new elmRelasi;
    R->toShift = S;
    R->next = NULL;
    return R;
}

void insertLastParent(ListParent &LP, adrParent P) {
    if (P == NULL) {
        return;
    }
    if (LP.first == NULL) {
        LP.first = P;
        LP.last = P;
    } else {
        P->prev = LP.last;
        LP.last->next = P;
        LP.last = P;
    }
}

void insertFirstChild(ListChild &LC, adrChild C) {
    if (C == NULL) {
        return;
    }
    C->next = LC.first;
    LC.first = C;
}

void insertAfterRelasi(adrParent &P, adrRelasi prec, adrRelasi R) {
    if (P == NULL || R == NULL) {
        return;
    }
    if (P->firstRelasi == NULL) {
        R->next = NULL;
        P->firstRelasi = R;
    } else if (prec == NULL) {
        R->next = P->firstRelasi;
        P->firstRelasi = R;
    } else {
        R->next = prec->next;
        prec->next = R;
    }
}

void deleteParent(ListParent &LP, adrParent P) {
    if (LP.first == NULL || P == NULL) {
        return;
    }
    if (LP.first == P && LP.last == P) {
        LP.first = NULL;
        LP.last = NULL;
    } else if (LP.first == P) {
        LP.first = P->next;
        LP.first->prev = NULL;
    } else if (LP.last == P) {
        LP.last = P->prev;
        LP.last->next = NULL;
    } else {
        P->prev->next = P->next;
        P->next->prev = P->prev;
    }
    P->next = NULL;
    P->prev = NULL;
    delete P;
}

void deleteChild(ListChild &LC, adrChild C) {
    if (LC.first == NULL || C == NULL) {
        return;
    }
    if (LC.first == C) {
        LC.first = C->next;
    } else {
        adrChild prec = LC.first;
        while (prec != NULL && prec->next != C) {
            prec = prec->next;
        }
        if (prec != NULL) {
            prec->next = C->next;
        }
    }
    C->next = NULL;
    delete C;
}

void deleteRelasi(adrParent &P, adrRelasi R) {
    if (P == NULL || P->firstRelasi == NULL || R == NULL) {
        return;
    }
    if (P->firstRelasi == R) {
        P->firstRelasi = R->next;
    } else {
        adrRelasi prec = P->firstRelasi;
        while (prec != NULL && prec->next != R) {
            prec = prec->next;
        }
        if (prec != NULL) {
            prec->next = R->next;
        }
    }
    R->next = NULL;
    R->toShift = NULL;
    delete R;
}

adrParent findParent(ListParent LP, string idPegawai) {
    adrParent P = LP.first;
    while (P != NULL) {
        if (P->info.idPegawai == idPegawai) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

adrChild findChild(ListChild LC, string kodeShift) {
    adrChild C = LC.first;
    while (C != NULL) {
        if (C->info.kodeShift == kodeShift) {
            return C;
        }
        C = C->next;
    }
    return NULL;
}

adrRelasi findRelasi(adrParent P, string kodeShift) {
    if (P == NULL) {
        return NULL;
    }
    adrRelasi R = P->firstRelasi;
    while (R != NULL) {
        if (R->toShift != NULL && R->toShift->info.kodeShift == kodeShift) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

// ============================================================
// PROSEDUR DAN FUNGSI UTAMA APLIKASI
// ============================================================

void tambahPegawai(ListParent &LP, infotypeParent data) {
    if (findParent(LP, data.idPegawai) != NULL) {
        cout << "[Gagal] ID Pegawai '" << data.idPegawai << "' sudah terdaftar." << endl;
        return;
    }
    adrParent P = alokasiParent(data);
    insertLastParent(LP, P);
    cout << "[Berhasil] Pegawai '" << data.nama << "' (" << data.idPegawai << ") berhasil ditambahkan." << endl;
}

void tambahShift(ListChild &LC, infotypeChild data) {
    if (findChild(LC, data.kodeShift) != NULL) {
        cout << "[Gagal] Kode Shift '" << data.kodeShift << "' sudah terdaftar." << endl;
        return;
    }
    adrChild C = alokasiChild(data);
    insertFirstChild(LC, C);
    cout << "[Berhasil] Shift '" << data.namaShift << "' (" << data.kodeShift << ") berhasil ditambahkan." << endl;
}

void hubungkanPegawaiShift(ListParent &LP, ListChild LC, string idPegawai, string kodeShift) {
    adrParent P = findParent(LP, idPegawai);
    if (P == NULL) {
        cout << "[Gagal] Pegawai dengan ID '" << idPegawai << "' tidak ditemukan." << endl;
        return;
    }

    adrChild C = findChild(LC, kodeShift);
    if (C == NULL) {
        cout << "[Gagal] Shift dengan kode '" << kodeShift << "' tidak ditemukan." << endl;
        return;
    }

    if (findRelasi(P, kodeShift) != NULL) {
        cout << "[Gagal] Pegawai '" << P->info.nama << "' sudah terdaftar pada shift '" << kodeShift << "'." << endl;
        return;
    }

    adrRelasi R = alokasiRelasi(C);
    adrRelasi prec = P->firstRelasi;
    if (prec != NULL) {
        while (prec->next != NULL) {
            prec = prec->next;
        }
    }
    insertAfterRelasi(P, prec, R);
    cout << "[Berhasil] Pegawai '" << P->info.nama << "' ditugaskan ke shift '" << C->info.namaShift << "' (" << kodeShift << ")." << endl;
}

void lepasPenugasan(ListParent &LP, string idPegawai, string kodeShift) {
    adrParent P = findParent(LP, idPegawai);
    if (P == NULL) {
        cout << "[Gagal] Pegawai dengan ID '" << idPegawai << "' tidak ditemukan." << endl;
        return;
    }

    adrRelasi R = findRelasi(P, kodeShift);
    if (R == NULL) {
        cout << "[Gagal] Pegawai '" << P->info.nama << "' tidak memiliki penugasan pada shift '" << kodeShift << "'." << endl;
        return;
    }

    deleteRelasi(P, R);
    cout << "[Berhasil] Penugasan shift '" << kodeShift << "' berhasil dilepas dari pegawai '" << P->info.nama << "'." << endl;
}

void hapusDataPegawai(ListParent &LP, string idPegawai) {
    adrParent P = findParent(LP, idPegawai);
    if (P == NULL) {
        cout << "[Gagal] Pegawai dengan ID '" << idPegawai << "' tidak ditemukan." << endl;
        return;
    }

    string namaHapus = P->info.nama;
    while (P->firstRelasi != NULL) {
        deleteRelasi(P, P->firstRelasi);
    }
    deleteParent(LP, P);
    cout << "[Berhasil] Data pegawai '" << namaHapus << "' (" << idPegawai << ") beserta seluruh relasinya telah dihapus." << endl;
}

void hapusDataShift(ListParent &LP, ListChild &LC, string kodeShift) {
    adrChild C = findChild(LC, kodeShift);
    if (C == NULL) {
        cout << "[Gagal] Shift dengan kode '" << kodeShift << "' tidak ditemukan." << endl;
        return;
    }

    string namaShiftHapus = C->info.namaShift;
    int jumlahRelasi = 0;
    for (adrParent P = LP.first; P != NULL; P = P->next) {
        adrRelasi R = findRelasi(P, kodeShift);
        if (R != NULL) {
            deleteRelasi(P, R);
            jumlahRelasi++;
        }
    }
    deleteChild(LC, C);
    cout << "[Berhasil] Data shift '" << namaShiftHapus << "' (" << kodeShift << ") dihapus, "
         << jumlahRelasi << " penugasan pegawai ikut dibersihkan." << endl;
}

void tampilSemuaPegawaiBesertaShift(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Belum ada data pegawai yang tersimpan." << endl;
        return;
    }

    cout << "\n=== DAFTAR SEMUA PEGAWAI BESERTA SHIFT KERJA ===" << endl;
    adrParent P = LP.first;
    int no = 1;
    while (P != NULL) {
        cout << no << ". [" << P->info.idPegawai << "] " << P->info.nama
             << " | Jabatan: " << P->info.jabatan << endl;

        adrRelasi R = P->firstRelasi;
        if (R == NULL) {
            cout << "   -> Jadwal Shift: (Belum ada shift)" << endl;
        } else {
            cout << "   -> Jadwal Shift:" << endl;
            while (R != NULL) {
                if (R->toShift != NULL) {
                    cout << "      - [" << R->toShift->info.kodeShift << "] "
                         << R->toShift->info.namaShift << " ("
                         << R->toShift->info.jamMulai << " - "
                         << R->toShift->info.jamSelesai << ")" << endl;
                }
                R = R->next;
            }
        }
        P = P->next;
        no++;
    }
}

void tampilPegawaiPadaShift(ListParent LP, ListChild LC, string kodeShift) {
    adrChild C = findChild(LC, kodeShift);
    if (C == NULL) {
        cout << "[Gagal] Shift dengan kode '" << kodeShift << "' tidak ditemukan." << endl;
        return;
    }

    cout << "\n=== DAFTAR PEGAWAI PADA SHIFT [" << C->info.kodeShift << "] "
         << C->info.namaShift << " (" << C->info.jamMulai << " - "
         << C->info.jamSelesai << ") ===" << endl;

    adrParent P = LP.first;
    int jumlah = 0;
    while (P != NULL) {
        if (findRelasi(P, kodeShift) != NULL) {
            jumlah++;
            cout << jumlah << ". [" << P->info.idPegawai << "] " << P->info.nama
                 << " (" << P->info.jabatan << ")" << endl;
        }
        P = P->next;
    }

    if (jumlah == 0) {
        cout << "Belum ada pegawai yang ditugaskan pada shift ini." << endl;
    }
}

void tampilShiftMilikPegawai(ListParent LP, string idPegawai) {
    adrParent P = findParent(LP, idPegawai);
    if (P == NULL) {
        cout << "[Gagal] Pegawai dengan ID '" << idPegawai << "' tidak ditemukan." << endl;
        return;
    }

    cout << "\n=== DAFTAR SHIFT MILIK PEGAWAI [" << P->info.idPegawai << "] "
         << P->info.nama << " (" << P->info.jabatan << ") ===" << endl;

    adrRelasi R = P->firstRelasi;
    if (R == NULL) {
        cout << "Pegawai ini belum memiliki jadwal shift." << endl;
        return;
    }

    int no = 1;
    while (R != NULL) {
        if (R->toShift != NULL) {
            cout << no << ". [" << R->toShift->info.kodeShift << "] "
                 << R->toShift->info.namaShift << " ("
                 << R->toShift->info.jamMulai << " - "
                 << R->toShift->info.jamSelesai << ")" << endl;
            no++;
        }
        R = R->next;
    }
}

int hitungShiftPegawai(adrParent P) {
    int jumlah = 0;
    if (P != NULL) {
        adrRelasi R = P->firstRelasi;
        while (R != NULL) {
            jumlah++;
            R = R->next;
        }
    }
    return jumlah;
}

void tampilRekapBebanKerja(ListParent LP) {
    if (LP.first == NULL) {
        cout << "Belum ada data pegawai untuk direkap." << endl;
        return;
    }

    adrParent P = LP.first;
    int maxShift = hitungShiftPegawai(P);
    int minShift = maxShift;

    cout << "\n=== REKAPITULASI BEBAN SHIFT KERJA PEGAWAI ===" << endl;
    while (P != NULL) {
        int jml = hitungShiftPegawai(P);
        cout << "- [" << P->info.idPegawai << "] " << P->info.nama
             << " (" << P->info.jabatan << ") : " << jml << " shift" << endl;

        if (jml > maxShift) {
            maxShift = jml;
        }
        if (jml < minShift) {
            minShift = jml;
        }
        P = P->next;
    }

    cout << "\nBeban Shift Terpadat (" << maxShift << " shift):" << endl;
    P = LP.first;
    while (P != NULL) {
        if (hitungShiftPegawai(P) == maxShift) {
            cout << "  * [" << P->info.idPegawai << "] " << P->info.nama << endl;
        }
        P = P->next;
    }

    cout << "\nBeban Shift Tersedikit (" << minShift << " shift):" << endl;
    P = LP.first;
    while (P != NULL) {
        if (hitungShiftPegawai(P) == minShift) {
            cout << "  * [" << P->info.idPegawai << "] " << P->info.nama << endl;
        }
        P = P->next;
    }
}
