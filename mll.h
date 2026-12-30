#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

// Tipe data informasi Parent (Album Musik)
struct Album {
    string judul;
    string artis;
    int tahunRilis;
};

// Tipe data informasi Child (Lagu)
struct Lagu {
    string judul;
    int durasi;        // dalam detik
    int jumlahDiputar;
};

// Deklarasi pointer elemen
typedef struct ElmParent *adrParent;
typedef struct ElmChild *adrChild;

// Struktur elemen Child (Lagu)
struct ElmChild {
    Lagu info;
    adrChild next;
};

// Struktur elemen Parent (Album)
struct ElmParent {
    Album info;
    adrParent next;
    adrChild firstChild; // Pointer ke daftar child (List to List)
};

// Struktur List utama (Parent List)
struct ListParent {
    adrParent first;
};

// Inisialisasi List
void createListParent(ListParent &L);

// Operasi Wajib Parent List
adrParent createParent(string judul, string artis, int tahunRilis);
void insertParent(ListParent &L, adrParent P);
void deleteParent(ListParent &L, string judulAlbum, bool &sukses);
adrParent findParent(ListParent L, string judulAlbum);
void printParent(ListParent L);

// Operasi Wajib Child List
adrChild createChild(string judul, int durasi, int jumlahDiputar);
void insertChild(adrParent P, adrChild C);
void deleteChild(adrParent P, string judulLagu, bool &sukses);
adrChild findChild(adrParent P, string judulLagu);
void printChild(adrParent P);

// Operasi Wajib Menampilkan Keseluruhan Data
void printAll(ListParent L);

// Fitur Tambahan yang Relevan dengan Studi Kasus
int countChild(adrParent P);
int totalDuration(adrParent P);
adrChild mostPlayedSong(adrParent P);
void playSong(adrParent P, string judulLagu, bool &sukses);

#endif
