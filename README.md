# SiPus - Sistem Informasi Perpustakaan

## Deskripsi Proyek

SiPus (Sistem Informasi Perpustakaan) merupakan aplikasi berbasis bahasa pemrograman C++ yang dirancang untuk membantu pengelolaan data perpustakaan. Aplikasi ini menyediakan fitur pengelolaan buku, anggota, transaksi peminjaman dan pengembalian, serta laporan peminjaman buku.

Proyek ini dikembangkan sebagai bagian dari pembelajaran mata kuliah pemrograman dengan menerapkan konsep struktur data dan algoritma.

## Fitur Utama

1. **Pengelolaan Buku**
   - Menambahkan data buku.
   - Menghapus data buku.
   - Menampilkan daftar buku.
   - Mengurutkan buku berdasarkan kode.

2. **Pengelolaan Anggota**
   - Menambahkan data anggota.
   - Menampilkan daftar anggota.

3. **Transaksi Perpustakaan**
   - Melakukan peminjaman buku.
   - Melakukan pengembalian buku.
   - Menghitung denda keterlambatan.

4. **Pencarian Buku**
   - Mencari buku berdasarkan kode.
   - Mencari buku berdasarkan judul.

5. **Laporan**
   - Menampilkan rekapitulasi peminjaman berdasarkan kategori dan bulan.
   - Menghitung total denda menggunakan rekursi.

## Teknologi yang Digunakan

- Bahasa Pemrograman: C++
- Standar Bahasa: C++17
- Compiler: GCC / G++

## Struktur File

```text
SiPus-Perpustakaan/
├── sipus.h
├── buku.cpp
├── anggota_transaksi.cpp
├── laporan.cpp
├── main.cpp
└── README.md
```

## Cara Menjalankan Program

1. Pastikan compiler C++ sudah terpasang.
2. Buka folder proyek melalui Visual Studio Code atau terminal.
3. Kompilasi program menggunakan perintah:

```bash
g++ -std=c++17 -Wall main.cpp buku.cpp anggota_transaksi.cpp laporan.cpp -o sipus
```

4. Jalankan program:

**Windows:**
```bash
sipus.exe
```

**Linux / macOS:**
```bash
./sipus
```

## Pengembang

Proyek ini dikembangkan sebagai proyek pembelajaran dalam bidang Teknologi Informasi.
