#include "sipus.h"
#include <iostream>


// memproses peminjaman buku
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b,
                DaftarAnggota& a, const std::string& idAg,
                const std::string& kodeBk, const Tanggal& tgl) {

    // Mencari anggota berdasarkan ID
    int posisiAnggota = -1;

    for (int i = 0; i < a.n; i++) {
        if (a.data[i].id == idAg) { //Program mencocokkan ID anggota yang dimasukkan dengan ID yang tersimpan.
            posisiAnggota = i;
            break;
        }
    }

    // Anggota tidak ditemukan
    if (posisiAnggota == -1) {
        return false;
    }

    // Mencari buku berdasarkan kode
    Buku* buku = cariKode(b, kodeBk);

    if (buku == nullptr) {
        return false;
    }

    // Memeriksa ketersediaan stok.
    if (buku->stok <= 0) {
        return false;
    }

    // Memeriksa batas maksimal peminjaman
    if (a.data[posisiAnggota].sedangPinjam >= MAKS_PINJAM) {
        return false;
    }

    // Memperbesar kapasitas transaksi jika penuh
    if (t.n == t.kapasitas) {
        int kapasitasBaru = (t.kapasitas == 0) ? 4 : t.kapasitas * 2;

        Transaksi* dataBaru = new Transaksi[kapasitasBaru];

        for (int i = 0; i < t.n; i++) {
            dataBaru[i] = t.data[i];
        }

        delete[] t.data;

        t.data = dataBaru;
        t.kapasitas = kapasitasBaru;
    }

    // Menentukan nomor transaksi
    int nomorBaru = 1;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor >= nomorBaru) {
            nomorBaru = t.data[i].nomor + 1;
        }
    }

    // Membuat transaksi baru
    Transaksi transaksiBaru;

    transaksiBaru.nomor = nomorBaru;
    transaksiBaru.idAnggota = idAg;
    transaksiBaru.kodeBuku = kodeBk;
    transaksiBaru.tglPinjam = tgl;
    transaksiBaru.tglKembali = {0, 0, 0};
    transaksiBaru.selesai = false;
    transaksiBaru.denda = 0;

    t.data[t.n] = transaksiBaru;
    t.n++;

    // Memperbarui data buku dan anggota
    buku->stok--;
    buku->totalDipinjam++;
    buku->sedangDipinjam++;
    a.data[posisiAnggota].sedangPinjam++;

    return true;
}



// Memproses pengembalian buku
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b,
                    DaftarAnggota& a, int nomor,
                    const Tanggal& tgl) {

    // Mencari transaksi berdasarkan nomor
    int posisiTransaksi = -1;

    for (int i = 0; i < t.n; i++) {
        if (t.data[i].nomor == nomor) {
            posisiTransaksi = i;
            break;
        }
    }

    // Jika transaksi tidak ditemukan
    if (posisiTransaksi == -1) {
        return false;
    }

    // Jika buku sudah pernah dikembalikan
    if (t.data[posisiTransaksi].selesai) {
        return false;
    }

    // Mencari buku berdasarkan kode buku dalam transaksi
    Buku* buku = cariKode(b, t.data[posisiTransaksi].kodeBuku);

    // Jika buku tidak ditemukan
    if (buku == nullptr) {
        return false;
    }

    // Mencari anggota berdasarkan ID dalam transaksi
    int posisiAnggota = -1;

    for (int i = 0; i < a.n; i++) {
        if (a.data[i].id == t.data[posisiTransaksi].idAnggota) {
            posisiAnggota = i;
            break;
        }
    }

    // Jika anggota tidak ditemukan
    if (posisiAnggota == -1) {
        return false;
    }

    // Menghitung lama peminjaman buku
    int lamaPinjam = selisihHari(
        t.data[posisiTransaksi].tglPinjam,
        tgl
    );

    // Menghitung jumlah denda
    int hariTerlambat = lamaPinjam - 7;

    if (hariTerlambat < 0) {
        hariTerlambat = 0;
    }

    int jumlahDenda = hariTerlambat * DENDA_HARIAN;

    // Memperbarui data transaksi
    t.data[posisiTransaksi].tglKembali = tgl;
    t.data[posisiTransaksi].selesai = true;
    t.data[posisiTransaksi].denda = jumlahDenda;

    // Mengembalikan stok buku
    buku->stok++;
    buku->sedangDipinjam--;

    // Mengurangi jumlah pinjaman anggota
    a.data[posisiAnggota].sedangPinjam--;

    return true;
}

// Menghitung total hari dari tanggal tertentu
int hitungTotalHari(const Tanggal& tanggal) {

    int totalHari = 0;

    // Menghitung jumlah hari dari tahun sebelumnya
    for (int tahun = 1; tahun < tanggal.tahun; tahun++) {

        if (tahun % 400 == 0 ||
            (tahun % 4 == 0 && tahun % 100 != 0)) {
            totalHari += 366;
        } else {
            totalHari += 365;
        }
    }

        // Menyimpan jumlah hari setiap bulan
    int jumlahHariBulan[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Memeriksa tahun kabisat
    if (tanggal.tahun % 400 == 0 ||
        (tanggal.tahun % 4 == 0 && tanggal.tahun % 100 != 0)) {
        jumlahHariBulan[1] = 29;
    }

    // Menghitung hari dari bulan-bulan sebelumnya
    for (int i = 0; i < tanggal.bulan - 1; i++) {
        totalHari += jumlahHariBulan[i];
    }

    // Menambahkan tanggal
    totalHari += tanggal.hari;

    return totalHari;
}

// Memeriksa validitas tanggal
bool tanggalValid(const Tanggal& tanggal) {

    // Memeriksa apakah bulan berada pada rentang 1 sampai 12
    if (tanggal.bulan < 1 || tanggal.bulan > 12) {
        return false;
    }

    return true;
}


// Menghitung selisih antara dua tanggal
int selisihHari(const Tanggal& awal, const Tanggal& akhir) {

    int totalAwal = hitungTotalHari(awal);
    int totalAkhir = hitungTotalHari(akhir);

    return totalAkhir - totalAwal;
}

// Menghitung total denda secara rekursif
// Menghitung total denda secara rekursif
int totalDendaRekursif(const Transaksi arr[], int n) {

    // Kondisi berhenti
    if (n <= 0) {
        return 0;
    }

    // Menjumlahkan denda transaksi terakhir
    return arr[n - 1].denda + totalDendaRekursif(arr, n - 1);
}