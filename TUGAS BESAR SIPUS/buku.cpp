#include "sipus.h"
#include <iostream>

//menginisialisasi daftar buku
void inisialisasi(DaftarBuku& d, int kapasitasAwal) {
    if (kapasitasAwal <= 0) {
        kapasitasAwal = 4;
    }
    d.data = new Buku[kapasitasAwal];
    d.n = 0;
    d.kapasitas = kapasitasAwal;
}

// Mebebaskan memori daftar buku
void bebaskan(DaftarBuku& d){
    delete[] d.data;

    d.data = nullptr;
    d.n = 0;
    d.kapasitas = 0;
}

//menambahkan buku pada daftar
bool tambahBuku(DaftarBuku& d, const Buku& b) {
    if (d.n == d.kapasitas) {
        int kapasitasBaru = d.kapasitas * 2;

        Buku* dataBaru = new Buku[kapasitasBaru];

        for (int i = 0; i < d.n; i++) {
            dataBaru[i] = d.data[i];
        }

        delete[] d.data;

        d.data = dataBaru;
        d.kapasitas = kapasitasBaru;
    }
         d.data[d.n] = b;
        d.n++;

    return true;
}

  
    
// Menghapus buku dari daftar
bool hapusBuku(DaftarBuku& d, const std::string& kode) {
    int posisi = -1;

    // Mencari buku berdasarkan kode
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            posisi = i;
            break;
        }
    }

    // Buku tidak ditemukan
    if (posisi == -1) {
        return false;
    }

    // Buku tidak bisa dihapus jika masih dipinjam
    if (d.data[posisi].sedangDipinjam > 0) {
        return false;
    }

    // Menggeser data setelah buku yang dihapus
    for (int i = posisi; i < d.n - 1; i++) {
        d.data[i] = d.data[i + 1];
    }

    // Mengurangi jumlah buku
    d.n--;

    return true;
}

// Mencari buku berdasarkan kode
Buku* cariKode(DaftarBuku& d, const std::string& kode) {
    for (int i = 0; i < d.n; i++) {
        if (d.data[i].kode == kode) {
            return &d.data[i];
        }
    }

    return nullptr;
}


// Mencari buku berdasarkan kata pada judul
void cariJudul(const DaftarBuku& d, const std::string& kata) {
    bool ditemukan = false;

    for (int i = 0; i < d.n; i++) {
        if (d.data[i].judul.find(kata) != std::string::npos) {
            std::cout << "Kode   : " << d.data[i].kode << '\n';
            std::cout << "Judul  : " << d.data[i].judul << '\n';
            std::cout << "Penulis: " << d.data[i].penulis << '\n';
            std::cout << "Stok   : " << d.data[i].stok << '\n';
            std::cout << "----------------------\n";

            ditemukan = true;
        }
    }

    if (!ditemukan) {
        std::cout << "Buku tidak ditemukan.\n";
    }
}


// Mengurutkan buku berdasarkan kode
void urutkanKode(DaftarBuku& d) {
    for (int i = 0; i < d.n - 1; i++) {
        for (int j = 0; j < d.n - i - 1; j++) {
            if (d.data[j].kode > d.data[j + 1].kode) {
                Buku sementara = d.data[j];
                d.data[j] = d.data[j + 1];
                d.data[j + 1] = sementara;
            }
        }
    }
}


// Mencari kode buku menggunakan Binary Search Rekursif
int binarySearchKode(const Buku arr[], int kiri, int kanan, const std::string& kode) {
    if (kiri > kanan) {
        return -1;
    }

    int tengah = kiri + (kanan - kiri) / 2;

    if (arr[tengah].kode == kode) {
        return tengah;
    }

    if (kode < arr[tengah].kode) {
        return binarySearchKode(arr, kiri, tengah - 1, kode);
    }

    return binarySearchKode(arr, tengah + 1, kanan, kode);

}