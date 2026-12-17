# Aplikasi Pengelolaan Data Kerja Pegawai

Tugas Besar Struktur Data (Kasus No. 14: Data Kerja Pegawai) menggunakan Multi Linked List Model ke-2 dengan bahasa C++ dan Abstract Data Type (ADT).

## Deskripsi

Aplikasi berbasis console untuk mencatat data pegawai dan shift kerja beserta hubungan banyak-ke-banyak (N-to-M) di antara keduanya. Data shift disimpan satu kali pada list child dan dirujuk oleh banyak pegawai melalui pointer, sehingga tidak ada duplikasi data.

## Fitur

1. Tambah data pegawai
2. Tambah data shift kerja
3. Tugaskan pegawai ke shift kerja (tambah relasi)
4. Lepas penugasan pegawai dari shift (hapus relasi)
5. Hapus data pegawai
6. Hapus data shift kerja
7. Tampilkan semua pegawai beserta shift kerjanya
8. Tampilkan daftar pegawai pada shift tertentu
9. Tampilkan daftar shift milik pegawai tertentu
10. Tampilkan rekapitulasi beban shift (terpadat dan tersedikit)

## Struktur Data

| List | Jenis | Metode insert |
|---|---|---|
| Parent (pegawai) | Double linked list | Insert last |
| Relasi (penugasan) | Single linked list | Insert after |
| Child (shift) | Single linked list | Insert first |

Setiap elemen parent memiliki pointer `firstRelasi` menuju list relasi miliknya. Elemen relasi hanya menyimpan pointer `toShift` ke elemen pada list child, bukan salinan data shift.

## Struktur Berkas

- `mll.h` : deklarasi tipe data, struktur elemen, dan prototipe prosedur/fungsi
- `mll.cpp` : realisasi primitif ADT dan prosedur/fungsi utama
- `main.cpp` : program utama, menu console, dan fungsi bantu input

## Cara Menjalankan

Dengan g++ di terminal:

```
g++ main.cpp mll.cpp -o program
./program
```

Dengan Code::Blocks: buat project Console Application (C++), lalu tambahkan `mll.h`, `mll.cpp`, dan `main.cpp` ke project dan jalankan.

## Anggota Kelompok 4 (IT-08-01)

- Roshan Annas Suhail (108092500047)
- Gyvira Roudlotul Jannah (108092500039)
- Dion Yunanda Adrystyawan Putra (108092500058)

Dosen pengampu: Yohanes Setiawan, S.Si., M.Kom. [YOH]
Program Studi Teknologi Informasi, Universitas Telkom Surabaya, 2026.
