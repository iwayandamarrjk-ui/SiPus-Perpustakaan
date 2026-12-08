
#include "sipus.h"
#include <iostream>
#include <string>

int jumlahTes = 0;
int tesBerhasil = 0;

// ======================================
// FUNGSI PENGUJIAN
// ======================================

void jalankanTes(const std::string& nama, bool hasil) {
    jumlahTes++;

    if (hasil) {
        tesBerhasil++;
        std::cout << "[BERHASIL] " << nama << '\n';
    } else {
        std::cout << "[GAGAL]    " << nama << '\n';
    }
}

// Membuat data buku untuk pengujian
Buku buatBuku(std::string kode, std::string judul,
              int kategori, int stok) {
    Buku b;

    b.kode = kode;
    b.judul = judul;
    b.penulis = "Penulis Uji";
    b.kategori = kategori;
    b.tahun = 2025;
    b.stok = stok;
    b.totalDipinjam = 0;
    b.sedangDipinjam = 0;

    return b;
}

// Membuat data anggota untuk pengujian
Anggota buatAnggota(std::string id, std::string nama) {
    Anggota a;

    a.id = id;
    a.nama = nama;
    a.prodi = "Teknologi Informasi";
    a.sedangPinjam = 0;

    return a;
}

// ======================================
// PROGRAM PENGUJIAN
// ======================================

int main() {
    std::cout << "====================================\n";
    std::cout << "       PENGUJIAN OTOMATIS SiPus\n";
    std::cout << "====================================\n\n";

    DaftarBuku buku;
    DaftarAnggota anggota;
    DaftarTransaksi transaksi;

    inisialisasi(buku, 4);
    inisialisasiAnggota(anggota, 4);
    inisialisasiTransaksi(transaksi, 4);

    // ==================================
    // TES 1-3: VALIDASI BUKU
    // ==================================

    jalankanTes(
        "Format kode buku BK-001 valid",
        kodeBukuValid("BK-001")
    );

    jalankanTes(
        "Format kode buku salah ditolak",
        !kodeBukuValid("BUKU-01")
    );

    Buku bukuValidUji = buatBuku("BK-001", "HTML", 0, 3);

    jalankanTes(
        "Data buku valid diterima",
        bukuValid(bukuValidUji)
    );

    // ==================================
    // TES 4-9: TAMBAH DAN CARI BUKU
    // ==================================

    jalankanTes(
        "Inisialisasi kapasitas awal buku",
        buku.n == 0 && buku.kapasitas == 4
    );

    jalankanTes(
        "Menambahkan buku berhasil",
        tambahBuku(buku, bukuValidUji)
    );

    jalankanTes(
        "Kode buku duplikat ditolak",
        !tambahBuku(buku, bukuValidUji)
    );

    Buku bukuTidakValid = buatBuku("SALAH", "Buku Salah", 0, 2);

    jalankanTes(
        "Buku dengan kode tidak valid ditolak",
        !tambahBuku(buku, bukuTidakValid)
    );

    tambahBuku(buku, buatBuku("BK-003", "Jaringan", 2, 3));
    tambahBuku(buku, buatBuku("BK-002", "Basis Data", 1, 3));
    tambahBuku(buku, buatBuku("BK-004", "Matematika", 3, 3));

    jalankanTes(
        "Kapasitas bertambah ketika array penuh",
        buku.n == 4 && buku.kapasitas == 4
    );

    tambahBuku(buku, buatBuku("BK-005", "Algoritma", 0, 3));

    jalankanTes(
        "Array buku berhasil diperbesar",
        buku.n == 5 && buku.kapasitas == 8
    );

    jalankanTes(
        "Pencarian buku berdasarkan kode berhasil",
        cariKode(buku, "BK-003") != nullptr
    );

    // ==================================
    // TES 10-14: EDIT DAN PENGURUTAN
    // ==================================

    Buku dataEdit = buatBuku("BK-999", "HTML Lanjutan", 0, 5);

    Buku* bukuSebelumEdit = cariKode(buku, "BK-001");

    if (bukuSebelumEdit != nullptr) {
        bukuSebelumEdit->totalDipinjam = 5;
    }

    jalankanTes(
        "Edit buku berhasil dan kode tetap",
        ubahBuku(buku, "BK-001", dataEdit) &&
        cariKode(buku, "BK-001") != nullptr &&
        cariKode(buku, "BK-001")->totalDipinjam == 5
    );

    urutkanKode(buku);

    jalankanTes(
        "Pengurutan berdasarkan kode berhasil",
        buku.data[0].kode == "BK-001" &&
        buku.data[buku.n - 1].kode == "BK-005"
    );

    jalankanTes(
        "Recursive binary search menemukan buku",
        binarySearchKode(buku.data, 0, buku.n - 1, "BK-003") >= 0
    );

    jalankanTes(
        "Binary search mengembalikan -1 jika tidak ditemukan",
        binarySearchKode(buku.data, 0, buku.n - 1, "BK-999") == -1
    );

    urutkanJudul(buku);

    jalankanTes(
        "Pengurutan berdasarkan judul berhasil",
        buku.data[0].judul == "Algoritma"
    );

    urutkanTotalDipinjam(buku);

    jalankanTes(
        "Pengurutan berdasarkan jumlah peminjaman berhasil",
        buku.data[0].totalDipinjam >= buku.data[1].totalDipinjam
    );

    // ==================================
    // TES 15-18: ANGGOTA
    // ==================================

    jalankanTes(
        "Format ID anggota AG-001 valid",
        idAnggotaValid("AG-001")
    );

    jalankanTes(
        "Format ID anggota salah ditolak",
        !idAnggotaValid("ANGGOTA")
    );

    Anggota anggotaUji = buatAnggota("AG-001", "Damar");

    jalankanTes(
        "Menambahkan anggota berhasil",
        tambahAnggota(anggota, anggotaUji)
    );

    jalankanTes(
        "ID anggota duplikat ditolak",
        !tambahAnggota(anggota, anggotaUji)
    );

    // ==================================
    // TES 19-25: TRANSAKSI
    // ==================================

    jalankanTes(
        "Tanggal kabisat 29 Februari 2024 valid",
        tanggalValid({29, 2, 2024})
    );

    jalankanTes(
        "Tanggal 29 Februari 2025 tidak valid",
        !tanggalValid({29, 2, 2025})
    );

    jalankanTes(
        "Selisih tanggal 1 Januari ke 9 Januari adalah 8 hari",
        selisihHari({1, 1, 2026}, {9, 1, 2026}) == 8
    );

    jalankanTes(
        "Peminjaman buku berhasil",
        pinjamBuku(
            transaksi, buku, anggota,
            "AG-001", "BK-001", {1, 1, 2026}
        )
    );

    jalankanTes(
        "Snapshot judul dan kategori tersimpan",
        transaksi.n == 1 &&
        transaksi.data[0].judulBuku == "HTML Lanjutan" &&
        transaksi.data[0].kategoriBuku == 0
    );

    jalankanTes(
        "Stok dan jumlah pinjaman diperbarui",
        cariKode(buku, "BK-001")->stok == 4 &&
        cariKode(buku, "BK-001")->sedangDipinjam == 1 &&
        anggota.data[0].sedangPinjam == 1
    );

    jalankanTes(
        "Tanggal pengembalian sebelum peminjaman ditolak",
        !kembalikanBuku(
            transaksi, buku, anggota, 1, {31, 12, 2025}
        )
    );

    jalankanTes(
        "Tanggal pengembalian tidak valid ditolak",
        !kembalikanBuku(
            transaksi, buku, anggota, 1, {32, 1, 2026}
        )
    );

    // ==================================
    // TES 26-28: PENGEMBALIAN DAN LAPORAN
    // ==================================

    jalankanTes(
        "Pengembalian buku berhasil",
        kembalikanBuku(
            transaksi, buku, anggota, 1, {9, 1, 2026}
        )
    );

    jalankanTes(
        "Denda keterlambatan dihitung Rp1.000",
        transaksi.data[0].denda == 1000
    );

    jalankanTes(
        "Pengembalian transaksi yang sama ditolak",
        !kembalikanBuku(
            transaksi, buku, anggota, 1, {10, 1, 2026}
        )
    );

    jalankanTes(
        "Total denda rekursif benar",
        totalDendaRekursif(transaksi.data, transaksi.n) == 1000
    );

    // Menghapus buku untuk memastikan laporan
    // tetap menggunakan snapshot kategori transaksi.
    bool bukuTerhapus = hapusBuku(buku, "BK-001");

    int rekap[JML_KATEGORI][JML_BULAN] = {};

    isiRekap(transaksi, buku, rekap);

    jalankanTes(
        "Laporan tetap mencatat buku yang sudah dihapus",
        bukuTerhapus && rekap[0][0] == 1
    );

    // ==================================
    // HASIL AKHIR
    // ==================================

    std::cout << "\n====================================\n";
    std::cout << "             HASIL TES\n";
    std::cout << "====================================\n";

    std::cout << "Total pengujian : " << jumlahTes << '\n';
    std::cout << "Berhasil        : " << tesBerhasil << '\n';
    std::cout << "Gagal           : " << jumlahTes - tesBerhasil << '\n';

    if (tesBerhasil == jumlahTes) {
        std::cout << "\nSEMUA PENGUJIAN BERHASIL!\n";
    } else {
        std::cout << "\nMASIH ADA PENGUJIAN YANG GAGAL.\n";
    }


    // Pengujian batas maksimal 3 peminjaman
DaftarBuku bukuBatas;
DaftarAnggota anggotaBatas;
DaftarTransaksi transaksiBatas;

inisialisasi(bukuBatas, KAPASITAS_AWAL);
inisialisasiAnggota(anggotaBatas, KAPASITAS_AWAL);
inisialisasiTransaksi(transaksiBatas, KAPASITAS_AWAL);

Buku bukuUjiBatas = {
    "BK-101", "Buku Pengujian", "Penulis", 0,
    2025, 4, 0, 0
};

Anggota anggotaUjiBatas = {
    "AG-101", "Penguji", "TI", 0
};

Tanggal tanggalUjiBatas = {1, 1, 2026};

tambahBuku(bukuBatas, bukuUjiBatas);
tambahAnggota(anggotaBatas, anggotaUjiBatas);

bool pinjam1 = pinjamBuku(
    transaksiBatas, bukuBatas, anggotaBatas,
    "AG-101", "BK-101", tanggalUjiBatas
);

bool pinjam2 = pinjamBuku(
    transaksiBatas, bukuBatas, anggotaBatas,
    "AG-101", "BK-101", tanggalUjiBatas
);

bool pinjam3 = pinjamBuku(
    transaksiBatas, bukuBatas, anggotaBatas,
    "AG-101", "BK-101", tanggalUjiBatas
);

bool pinjam4 = pinjamBuku(
    transaksiBatas, bukuBatas, anggotaBatas,
    "AG-101", "BK-101", tanggalUjiBatas
);

jalankanTes(
    "Maksimal 3 peminjaman per anggota",
    pinjam1 && pinjam2 && pinjam3 && !pinjam4,
    jumlahTes, tesBerhasil
);

bebaskan(bukuBatas);
bebaskanAnggota(anggotaBatas);
bebaskanTransaksi(transaksiBatas);

    


    
    // Membebaskan seluruh memori
    bebaskan(buku);
    bebaskanAnggota(anggota);
    bebaskanTransaksi(transaksi);

    return (tesBerhasil == jumlahTes) ? 0 : 1;
}
