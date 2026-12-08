
#include "sipus.h"
#include <iostream>
#include <iomanip>

// Mengisi rekap peminjaman berdasarkan kategori dan bulan
void isiRekap(const DaftarTransaksi& t, const DaftarBuku& b,
              int rekap[][JML_BULAN]) {

    // Mengosongkan seluruh isi array rekap
    for (int i = 0; i < JML_KATEGORI; i++) {
        for (int j = 0; j < JML_BULAN; j++) {
            rekap[i][j] = 0;
        }
    }

    // Memeriksa setiap transaksi
    for (int i = 0; i < t.n; i++) {

        int bulan = t.data[i].tglPinjam.bulan;
        std::string kode = t.data[i].kodeBuku;

        // Memeriksa apakah bulan valid
        if (bulan < 1 || bulan > JML_BULAN) {
            continue;
        }

        // Mencari kategori buku berdasarkan kode
        for (int j = 0; j < b.n; j++) {

            if (b.data[j].kode == kode) {

                int kategori = b.data[j].kategori;

                // Memeriksa apakah kategori valid
                if (kategori >= 0 && kategori < JML_KATEGORI) {
                    rekap[kategori][bulan - 1]++;
                }

                break;
            }
        }
    }
}

// Menampilkan laporan peminjaman
void tampilRekap(const int rekap[][JML_BULAN],
                 const std::string namaKategori[]) {

    const std::string namaBulan[JML_BULAN] = {
        "Jan", "Feb", "Mar", "Apr",
        "Mei", "Jun", "Jul", "Agu",
        "Sep", "Okt", "Nov", "Des"
    };

    int totalKolom[JML_BULAN] = {0};
    int totalKeseluruhan = 0;
    int kategoriTerpopuler = 0;
    int jumlahTerbanyak = -1;

    std::cout << "\n========== REKAP PEMINJAMAN ==========\n";

    std::cout << std::left << std::setw(20) << "Kategori";

    for (int i = 0; i < JML_BULAN; i++) {
        std::cout << std::right << std::setw(5)
                  << namaBulan[i];
    }

    std::cout << std::setw(7) << "Total" << '\n';

    std::cout << std::string(87, '-') << '\n';

    // Menampilkan data setiap kategori
    for (int i = 0; i < JML_KATEGORI; i++) {

        int totalBaris = 0;

        std::cout << std::left << std::setw(20)
                  << namaKategori[i];

        for (int j = 0; j < JML_BULAN; j++) {

            std::cout << std::right << std::setw(5)
                      << rekap[i][j];

            totalBaris += rekap[i][j];
            totalKolom[j] += rekap[i][j];
        }

        std::cout << std::setw(7) << totalBaris << '\n';

        totalKeseluruhan += totalBaris;

        // Menentukan kategori terpopuler
        if (totalBaris > jumlahTerbanyak) {
            jumlahTerbanyak = totalBaris;
            kategoriTerpopuler = i;
        }
    }

    std::cout << std::string(87, '-') << '\n';

    // Menampilkan total seluruh kategori per bulan
    std::cout << std::left << std::setw(20) << "Total";

    for (int i = 0; i < JML_BULAN; i++) {
        std::cout << std::right << std::setw(5)
                  << totalKolom[i];
    }

    std::cout << std::setw(7) << totalKeseluruhan << '\n';

    std::cout << "\nKategori terpopuler: "
              << namaKategori[kategoriTerpopuler] << '\n';
}
