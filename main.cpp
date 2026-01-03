#include <iostream>
#include <cstdlib>
#include <chrono>

using namespace std;
using namespace std::chrono;

const int NMAX = 10000;

struct Produk {
    string nama;
    int harga;
    int stok;
};

typedef Produk tabProduk[NMAX];

int hitungIteratif = 0;
int hitungRekursif = 0;

void tambahProduk(tabProduk A, int *n, string nama, int harga, int stok) {
    if (*n < NMAX) {
        A[*n].nama = nama;
        A[*n].harga = harga;
        A[*n].stok = stok;
        *n = *n + 1;
    } else {
        cout << "Array penuh" << endl;
    }
}

void insertionSortIteratif(tabProduk A, int n) {
    hitungIteratif = 0;
    int i, j;
    Produk temp;
    
    for (i = 1; i < n; i++) {
        temp = A[i];
        j = i - 1;
        hitungIteratif++;

        while (j >= 0 && A[j].harga > temp.harga) {
            hitungIteratif++;
            A[j + 1] = A[j];
            j--;
            hitungIteratif++;
        }
        A[j + 1] = temp;
        hitungIteratif++;
    }
}

void insertionSortRekursif(tabProduk A, int n) {
    if (n <= 1) {
        return;
    }

    insertionSortRekursif(A, n - 1);

    Produk terakhir = A[n - 1];
    int j = n - 2;
    hitungRekursif++; 

    while (j >= 0 && A[j].harga > terakhir.harga) {
        hitungRekursif++; 
        A[j + 1] = A[j];
        j--;
        hitungRekursif++; 
    }
    A[j + 1] = terakhir;
    hitungRekursif++; 
}

void tampilkanData(tabProduk A, int n) {
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << A[i].nama << " | Harga: " << A[i].harga << " | Stok: " << A[i].stok << endl;
    }
}

int main() {
    tabProduk dataProduk;
    int nData = 0;

    for (int i = 0; i < 1000; i++) {
        tambahProduk(dataProduk, &nData, "Produk" + to_string(i), rand() % 100000, rand() % 100);
    }

    cout << "=== DATA SEBELUM DIURUTKAN (N = " << nData << ") ===" << endl;
    cout << "Menampilkan 5 data pertama:" << endl;
    for (int i = 0; i < 5 && i < nData; i++) {
        cout << i + 1 << ". " << dataProduk[i].nama << " | Harga: " << dataProduk[i].harga << " | Stok: " << dataProduk[i].stok << endl;
    }

    tabProduk dataRekursif;
    for (int i = 0; i < nData; i++) {
        dataRekursif[i] = dataProduk[i];
    }

    auto startIter = high_resolution_clock::now();
    insertionSortIteratif(dataProduk, nData);
    auto endIter = high_resolution_clock::now();
    auto durasiIter = duration_cast<milliseconds>(endIter - startIter);

    hitungRekursif = 0;
    auto startRek = high_resolution_clock::now();
    insertionSortRekursif(dataRekursif, nData);
    auto endRek = high_resolution_clock::now();
    auto durasiRek = duration_cast<milliseconds>(endRek - startRek);

    cout << "\n=== DATA SETELAH DIURUTKAN (HARGA) ===" << endl;
    cout << "Menampilkan 5 data pertama:" << endl;
    for (int i = 0; i < 5 && i < nData; i++) {
        cout << i + 1 << ". " << dataProduk[i].nama << " | Harga: " << dataProduk[i].harga << " | Stok: " << dataProduk[i].stok << endl;
    }

    cout << "\n=== ANALISIS KOMPLEKSITAS (N = " << nData << ") ===" << endl;
    cout << "Total Operasi (Iteratif): " << hitungIteratif << " langkah" << endl;
    cout << "Total Operasi (Rekursif): " << hitungRekursif << " langkah" << endl;
    
    cout << "\n=== ANALISIS WAKTU EKSEKUSI ===" << endl;
    cout << "Waktu Iteratif: " << durasiIter.count() << " ms" << endl;
    cout << "Waktu Rekursif: " << durasiRek.count() << " ms" << endl;
    
    cout << "\n=== PERBANDINGAN ===" << endl;
    cout << "Operasi: ";
    if (hitungIteratif < hitungRekursif) {
        cout << "Iteratif lebih efisien (selisih " << (hitungRekursif - hitungIteratif) << " langkah)" << endl;
    } else if (hitungRekursif < hitungIteratif) {
        cout << "Rekursif lebih efisien (selisih " << (hitungIteratif - hitungRekursif) << " langkah)" << endl;
    } else {
        cout << "Sama" << endl;
    }
    
    cout << "Waktu: ";
    if (durasiIter.count() < durasiRek.count()) {
        cout << "Iteratif lebih cepat (selisih " << (durasiRek.count() - durasiIter.count()) << " ms)" << endl;
    } else if (durasiRek.count() < durasiIter.count()) {
        cout << "Rekursif lebih cepat (selisih " << (durasiIter.count() - durasiRek.count()) << " ms)" << endl;
    } else {
        cout << "Sama" << endl;
    }

    return 0;
}