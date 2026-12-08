#ifndef SIPUS_H //Memeriksa apakah header belum pernah dibaca.
#define SIPUS_H //Menandai header agar tidak diproses berulang.

#include <string> //Mengizinkan penggunaan tipe std::string.

//konstanta program
const int JML_KATEGORI = 5;
const int JML_BULAN = 12;
const int MAKS_PINJAM = 3;
const int DENDA_HARIAN = 1000;

//Struktur Tanggal
struct Tanggal {
    int hari;
    int bulan;
    int tahun;
};

//Struktur buku
struct Buku {
    std::string kode;
    std:: string judul;
    std:: string penulis;
    int kategori;
    int tahun;
    int stok;
    int totalDipinjam;
    int sedangDipinjam;
};

//Struktur anggota
struct Anggota {
    std:: string id;
    std:: string nama;
    std::string prodi;
    int sedangPinjam;
};

//Struktur Transaksi
struct Transaksi{
    int nomor;
    std::string idAnggota;
    std::string kodeBuku;
    Tanggal tglPinjam;
    Tanggal tglKembali;
    bool selesai;
    int denda;
};

//Daftar buku
struct DaftarBuku {
    Buku* data;
    int n;
    int kapasitas;
};

//Daftar Anggota
struct DaftarAnggota {
    Anggota* data;
    int n;
    int kapasitas;
};

//Daftar Transaksi
struct DaftarTransaksi {
    Transaksi* data;
    int n;
    int kapasitas;
};

// modul buku
void inisialisasi(DaftarBuku& d, int kapasitasAwal);
bool tambahBuku(DaftarBuku& d, const Buku& b);
void bebaskan(DaftarBuku& d);
bool hapusBuku(DaftarBuku& d, const std::string& kode);
Buku* cariKode(DaftarBuku& d, const std::string& kode);
void cariJudul(const DaftarBuku& d, const std::string& kata);
void urutkanKode(DaftarBuku& d);
int binarySearchKode(const Buku arr[], int kiri, 
    int kanan, const std::string& kode);

 //modul anggota transaksi
bool pinjamBuku(DaftarTransaksi& t, DaftarBuku& b, 
    DaftarAnggota& a, const std::string& idAg, 
    const std::string& kodeBk, const Tanggal& tgl);
bool kembalikanBuku(DaftarTransaksi& t, DaftarBuku& b, 
    DaftarAnggota& a, int nomor,
    const Tanggal& tgl);
 int selisihHari(const Tanggal& awal, const Tanggal& akhir);
 int totalDendaRekursif(const Transaksi arr[], int n);

 //modul laporann
 void isiRekap(const DaftarTransaksi& t,
    const DaftarBuku& b,
    int rekap[][JML_BULAN]);
 void tampilRekap(const int rekap[][JML_BULAN], 
    const std::string namaKategori[]);



#endif