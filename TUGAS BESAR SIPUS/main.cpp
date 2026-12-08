
#include "sipus.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <stdexcept>

// Nama kategori buku
const std::string NAMA_KATEGORI[JML_KATEGORI] = {
    "Pemrograman",
    "Basis Data",
    "Jaringan",
    "Matematika",
    "Umum"
};

// Membaca angka dengan validasi
int bacaAngka(const std::string& pesan, int minimum, int maksimum) {
    std::string masukan;
    int angka;

    while (true) {
        std::cout << pesan;
        std::getline(std::cin, masukan);

        try {
            std::size_t posisi;
            angka = std::stoi(masukan, &posisi);

            if (posisi != masukan.length()) {
                throw std::invalid_argument("Input bukan angka");
            }

            if (angka < minimum || angka > maksimum) {
                std::cout << "Masukkan angka "
                          << minimum << " sampai "
                          << maksimum << ".\n";
                continue;
            }

            return angka;

        } catch (const std::exception&) {
            std::cout << "Input tidak valid. Masukkan angka.\n";
        }
    }
}

// Membaca teks
std::string bacaTeks(const std::string& pesan) {
    std::string teks;

    do {
        std::cout << pesan;
        std::getline(std::cin, teks);

        if (teks.empty()) {
            std::cout << "Input tidak boleh kosong.\n";
        }

    } while (teks.empty());

    return teks;
}

// Menginisialisasi daftar anggota
void inisialisasiAnggota(DaftarAnggota& a, int kapasitasAwal) {
    if (kapasitasAwal <= 0) {
        kapasitasAwal = 4;
    }

    a.data = new Anggota[kapasitasAwal];
    a.n = 0;
    a.kapasitas = kapasitasAwal;
}

// Menginisialisasi daftar transaksi
void inisialisasiTransaksi(DaftarTransaksi& t, int kapasitasAwal) {
    if (kapasitasAwal <= 0) {
        kapasitasAwal = 4;
    }

    t.data = new Transaksi[kapasitasAwal];
    t.n = 0;
    t.kapasitas = kapasitasAwal;
}

// Menambahkan anggota
bool tambahAnggota(DaftarAnggota& a, const Anggota& anggotaBaru) {
    // Memeriksa ID anggota agar tidak ganda
    for (int i = 0; i < a.n; i++) {
        if (a.data[i].id == anggotaBaru.id) {
            return false;
        }
    }

    // Memperbesar kapasitas jika penuh
    if (a.n == a.kapasitas) {
        int kapasitasBaru = a.kapasitas * 2;
        Anggota* dataBaru = new Anggota[kapasitasBaru];

        for (int i = 0; i < a.n; i++) {
            dataBaru[i] = a.data[i];
        }

        delete[] a.data;
        a.data = dataBaru;
        a.kapasitas = kapasitasBaru;
    }

    a.data[a.n] = anggotaBaru;
    a.n++;

    return true;
}

// Menampilkan seluruh buku
void tampilBuku(const DaftarBuku& b) {
    if (b.n == 0) {
        std::cout << "Belum ada data buku.\n";
        return;
    }

    std::cout << "\n================ DAFTAR BUKU ================\n";

    for (int i = 0; i < b.n; i++) {
        std::cout << "\nKode       : " << b.data[i].kode;
        std::cout << "\nJudul      : " << b.data[i].judul;
        std::cout << "\nPenulis    : " << b.data[i].penulis;

        if (b.data[i].kategori >= 0 &&
            b.data[i].kategori < JML_KATEGORI) {
            std::cout << "\nKategori   : "
                      << NAMA_KATEGORI[b.data[i].kategori];
        }

        std::cout << "\nTahun      : " << b.data[i].tahun;
        std::cout << "\nStok       : " << b.data[i].stok;
        std::cout << "\nDipinjam   : " << b.data[i].sedangDipinjam;
        std::cout << "\nTotal pinjam: " << b.data[i].totalDipinjam;
        std::cout << "\n----------------------------------------------\n";
    }
}

// Menampilkan seluruh anggota
void tampilAnggota(const DaftarAnggota& a) {
    if (a.n == 0) {
        std::cout << "Belum ada data anggota.\n";
        return;
    }

    std::cout << "\n=============== DAFTAR ANGGOTA ===============\n";

    for (int i = 0; i < a.n; i++) {
        std::cout << "\nID Anggota : " << a.data[i].id;
        std::cout << "\nNama       : " << a.data[i].nama;
        std::cout << "\nProdi      : " << a.data[i].prodi;
        std::cout << "\nSedang pinjam: " << a.data[i].sedangPinjam;
        std::cout << "\n----------------------------------------------\n";
    }
}

// Menu pengelolaan buku
void menuBuku(DaftarBuku& b) {
    int pilihan;

    do {
        std::cout << "\n========== KELOLA BUKU ==========\n";
        std::cout << "1. Tambah buku\n";
        std::cout << "2. Hapus buku\n";
        std::cout << "3. Urutkan buku berdasarkan kode\n";
        std::cout << "4. Tampilkan buku\n";
        std::cout << "0. Kembali\n";

        pilihan = bacaAngka("Pilihan: ", 0, 4);

        switch (pilihan) {
            case 1: {
                Buku bukuBaru{};

                bukuBaru.kode = bacaTeks("Kode buku (BK-xxx): ");
                bukuBaru.judul = bacaTeks("Judul buku: ");
                bukuBaru.penulis = bacaTeks("Nama penulis: ");
                bukuBaru.kategori = bacaAngka(
                    "Kategori (0 Pemrograman, 1 Basis Data, "
                    "2 Jaringan, 3 Matematika, 4 Umum): ", 0, 4);
                bukuBaru.tahun = bacaAngka("Tahun terbit: ", 1, 9999);
                bukuBaru.stok = bacaAngka("Jumlah stok: ", 1, 100000);
                bukuBaru.totalDipinjam = 0;
                bukuBaru.sedangDipinjam = 0;

                if (tambahBuku(b, bukuBaru)) {
                    std::cout << "Buku berhasil ditambahkan.\n";
                } else {
                    std::cout << "Buku gagal ditambahkan.\n";
                }
                break;
            }

            case 2: {
                std::string kode = bacaTeks("Masukkan kode buku: ");

                if (hapusBuku(b, kode)) {
                    std::cout << "Buku berhasil dihapus.\n";
                } else {
                    std::cout << "Buku tidak ditemukan atau masih dipinjam.\n";
                }
                break;
            }

            case 3:
                urutkanKode(b);
                std::cout << "Buku berhasil diurutkan berdasarkan kode.\n";
                break;

            case 4:
                tampilBuku(b);
                break;

            case 0:
                break;
        }

    } while (pilihan != 0);
}

// Menu pengelolaan anggota
void menuAnggota(DaftarAnggota& a) {
    int pilihan;

    do {
        std::cout << "\n========== KELOLA ANGGOTA ==========\n";
        std::cout << "1. Tambah anggota\n";
        std::cout << "2. Tampilkan anggota\n";
        std::cout << "0. Kembali\n";

        pilihan = bacaAngka("Pilihan: ", 0, 2);

        switch (pilihan) {
            case 1: {
                Anggota anggotaBaru{};

                anggotaBaru.id = bacaTeks("ID anggota (AG-xxx): ");
                anggotaBaru.nama = bacaTeks("Nama anggota: ");
                anggotaBaru.prodi = bacaTeks("Program studi: ");
                anggotaBaru.sedangPinjam = 0;

                if (tambahAnggota(a, anggotaBaru)) {
                    std::cout << "Anggota berhasil ditambahkan.\n";
                } else {
                    std::cout << "ID anggota sudah digunakan.\n";
                }
                break;
            }

            case 2:
                tampilAnggota(a);
                break;

            case 0:
                break;
        }

    } while (pilihan != 0);
}

// Memproses peminjaman buku
void menuPinjam(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a) {
    std::cout << "\n========== PEMINJAMAN BUKU ==========\n";

    std::string id = bacaTeks("ID anggota: ");
    std::string kode = bacaTeks("Kode buku: ");

    Tanggal tanggal{};
    tanggal.hari = bacaAngka("Tanggal peminjaman (hari): ", 1, 31);
    tanggal.bulan = bacaAngka("Bulan peminjaman: ", 1, 12);
    tanggal.tahun = bacaAngka("Tahun peminjaman: ", 1, 9999);

    if (pinjamBuku(t, b, a, id, kode, tanggal)) {
        std::cout << "Peminjaman berhasil.\n";
        std::cout << "Nomor transaksi: "
                  << t.data[t.n - 1].nomor << '\n';
    } else {
        std::cout << "Peminjaman gagal. Periksa ID anggota, "
                  << "kode buku, stok, dan batas peminjaman.\n";
    }
}

// Memproses pengembalian buku
void menuKembali(DaftarTransaksi& t, DaftarBuku& b,
                 DaftarAnggota& a) {
    std::cout << "\n========== PENGEMBALIAN BUKU ==========\n";

    int nomor = bacaAngka("Nomor transaksi: ", 1, 1000000000);

    Tanggal tanggal{};
    tanggal.hari = bacaAngka("Tanggal pengembalian (hari): ", 1, 31);
    tanggal.bulan = bacaAngka("Bulan pengembalian: ", 1, 12);
    tanggal.tahun = bacaAngka("Tahun pengembalian: ", 1, 9999);

    if (kembalikanBuku(t, b, a, nomor, tanggal)) {
        std::cout << "Buku berhasil dikembalikan.\n";

        for (int i = 0; i < t.n; i++) {
            if (t.data[i].nomor == nomor) {
                std::cout << "Denda: Rp"
                          << t.data[i].denda << '\n';
                break;
            }
        }
    } else {
        std::cout << "Pengembalian gagal. Periksa nomor transaksi.\n";
    }
}

// Menu pencarian buku
void menuCariBuku(DaftarBuku& b) {
    int pilihan;

    std::cout << "\n========== PENCARIAN BUKU ==========\n";
    std::cout << "1. Cari berdasarkan kode\n";
    std::cout << "2. Cari berdasarkan judul\n";

    pilihan = bacaAngka("Pilihan: ", 1, 2);

    if (pilihan == 1) {
        urutkanKode(b);

        std::string kode = bacaTeks("Masukkan kode buku: ");

        int posisi = binarySearchKode(b.data, 0, b.n - 1, kode);

        if (posisi != -1) {
            std::cout << "Buku ditemukan.\n";
            std::cout << "Kode  : " << b.data[posisi].kode << '\n';
            std::cout << "Judul : " << b.data[posisi].judul << '\n';
            std::cout << "Stok  : " << b.data[posisi].stok << '\n';
        } else {
            std::cout << "Buku tidak ditemukan.\n";
        }

    } else {
        std::string kata = bacaTeks("Masukkan kata pada judul: ");
        cariJudul(b, kata);
    }
}

// Menampilkan laporan peminjaman
void menuLaporan(const DaftarTransaksi& t, const DaftarBuku& b) {
    int rekap[JML_KATEGORI][JML_BULAN] = {};

    isiRekap(t, b, rekap);
    tampilRekap(rekap, NAMA_KATEGORI);

    std::cout << "\nTotal seluruh denda: Rp"
              << totalDendaRekursif(t.data, t.n) << '\n';
}

// Program utama
int main() {
    DaftarBuku buku{};
    DaftarAnggota anggota{};
    DaftarTransaksi transaksi{};

    // Inisialisasi ketiga daftar dengan kapasitas awal 4
    inisialisasi(buku, 4);
    inisialisasiAnggota(anggota, 4);
    inisialisasiTransaksi(transaksi, 4);

    int pilihan;

    do {
        std::cout << "\n========================================\n";
        std::cout << "       SiPus: Perpustakaan Mini\n";
        std::cout << "========================================\n";
        std::cout << "1. Kelola Buku\n";
        std::cout << "2. Kelola Anggota\n";
        std::cout << "3. Daftar Buku\n";
        std::cout << "4. Pinjam Buku\n";
        std::cout << "5. Kembalikan Buku\n";
        std::cout << "6. Cari Buku\n";
        std::cout << "7. Laporan Bulanan\n";
        std::cout << "0. Keluar\n";
        std::cout << "========================================\n";

        pilihan = bacaAngka("Pilihan: ", 0, 7);

        switch (pilihan) {
            case 1:
                menuBuku(buku);
                break;

            case 2:
                menuAnggota(anggota);
                break;

            case 3:
                tampilBuku(buku);
                break;

            case 4:
                menuPinjam(transaksi, buku, anggota);
                break;

            case 5:
                menuKembali(transaksi, buku, anggota);
                break;

            case 6:
                menuCariBuku(buku);
                break;

            case 7:
                menuLaporan(transaksi, buku);
                break;

            case 0:
                std::cout << "Terima kasih telah menggunakan SiPus.\n";
                break;
        }

    } while (pilihan != 0);

    // Membebaskan seluruh memori dinamis
    bebaskan(buku);
    delete[] anggota.data;
    delete[] transaksi.data;

    anggota.data = nullptr;
    transaksi.data = nullptr;

    return 0;
}
