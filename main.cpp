#include <iostream>
#include <string>
#include "mll.h"

using namespace std;

void seedData(ListParent &L) {
    // Minimal 3 elemen parent dan minimal 5 elemen child sesuai ketentuan pengujian
    adrParent a1 = createParent("Hybrid Theory", "Linkin Park", 2000);
    adrParent a2 = createParent("21", "Adele", 2011);
    adrParent a3 = createParent("Divide", "Ed Sheeran", 2017);

    insertParent(L, a1);
    insertParent(L, a2);
    insertParent(L, a3);

    insertChild(a1, createChild("In the End", 216, 150));
    insertChild(a1, createChild("Crawling", 209, 95));
    insertChild(a2, createChild("Rolling in the Deep", 228, 210));
    insertChild(a2, createChild("Someone Like You", 285, 180));
    insertChild(a3, createChild("Shape of You", 233, 300));
    insertChild(a3, createChild("Perfect", 263, 250));
}

void runAutomatedTests() {
    cout << "\n========== MENJALANKAN PENGUJIAN OTOMATIS ==========\n";
    ListParent L;
    createListParent(L);

    // 8. Penanganan kondisi data kosong
    cout << "[Test 1] Kondisi List Kosong:\n";
    printParent(L);
    printAll(L);
    bool sukses = false;
    deleteParent(L, "Tidak Ada", sukses);
    cout << "Hapus album pada list kosong -> sukses = " << (sukses ? "true" : "false") << "\n\n";

    // 1. Penambahan dan penampilan data parent (minimal 3 parent) & 3. Penambahan child (minimal 5 child)
    cout << "[Test 2] Seed 3 Album & 6 Lagu:\n";
    seedData(L);
    printAll(L);

    // 2. Pencarian parent berdasarkan kunci tertentu
    cout << "\n[Test 3] Pencarian Album '21' dan 'Unknown':\n";
    adrParent foundP = findParent(L, "21");
    cout << "Cari '21': " << (foundP != nullptr ? "Ditemukan (" + foundP->info.artis + ")" : "Tidak ditemukan") << "\n";
    adrParent notFoundP = findParent(L, "Unknown");
    cout << "Cari 'Unknown': " << (notFoundP != nullptr ? "Ditemukan" : "Tidak ditemukan") << "\n";

    // 4. Pencarian dan penampilan child berdasarkan parent
    cout << "\n[Test 4] Pencarian Lagu 'In the End' pada Album 'Hybrid Theory':\n";
    adrParent p1 = findParent(L, "Hybrid Theory");
    adrChild foundC = findChild(p1, "In the End");
    cout << "Cari 'In the End': " << (foundC != nullptr ? "Ditemukan" : "Tidak ditemukan") << "\n";
    printChild(p1);

    // Fitur tambahan: putar lagu & lagu paling sering diputar
    cout << "\n[Test 5] Fitur Tambahan (Putar Lagu & Most Played):\n";
    playSong(p1, "In the End", sukses);
    adrChild top = mostPlayedSong(p1);
    if (top != nullptr) {
        cout << "Lagu terpopuler di Hybrid Theory: " << top->info.judul
             << " (" << top->info.jumlahDiputar << "x diputar)\n";
    }

    // 5. Penghapusan child dari parent tertentu
    cout << "\n[Test 6] Penghapusan Lagu 'Crawling' dari 'Hybrid Theory':\n";
    deleteChild(p1, "Crawling", sukses);
    cout << "Hapus 'Crawling' -> sukses = " << (sukses ? "true" : "false") << "\n";
    printChild(p1);

    // 6. Penghapusan parent dari List utama
    cout << "\n[Test 7] Penghapusan Album '21' dari List:\n";
    deleteParent(L, "21", sukses);
    cout << "Hapus '21' -> sukses = " << (sukses ? "true" : "false") << "\n";

    // 7. Penampilan seluruh struktur Multi Linked List setelah modifikasi
    cout << "\n[Test 8] Struktur MLL Akhir:\n";
    printAll(L);
    cout << "========== PENGUJIAN OTOMATIS SELESAI ==========\n";
}

int main() {
    ListParent L;
    createListParent(L);
    seedData(L);

    int pilihan;
    do {
        cout << "\n=== MENU MANAJEMEN ALBUM MUSIK & LAGU ===\n";
        cout << "1. Tambah Album (Parent)\n";
        cout << "2. Hapus Album (Parent)\n";
        cout << "3. Cari Album (Parent)\n";
        cout << "4. Tampilkan Daftar Album\n";
        cout << "5. Tambah Lagu ke Album (Child)\n";
        cout << "6. Hapus Lagu dari Album (Child)\n";
        cout << "7. Cari Lagu di Album (Child)\n";
        cout << "8. Tampilkan Lagu di Album\n";
        cout << "9. Tampilkan Semua Album & Lagu (printAll)\n";
        cout << "10. Putar Lagu & Lihat Lagu Terpopuler\n";
        cout << "11. Jalankan Pengujian Otomatis\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            pilihan = -1;
        } else {
            cin.ignore();
        }

        if (pilihan == 1) {
            string judul, artis;
            int tahun;
            cout << "Judul Album: "; getline(cin, judul);
            cout << "Artis: "; getline(cin, artis);
            cout << "Tahun Rilis: "; cin >> tahun; cin.ignore();
            insertParent(L, createParent(judul, artis, tahun));
            cout << "Album berhasil ditambahkan.\n";
        } else if (pilihan == 2) {
            string judul;
            bool sukses = false;
            cout << "Judul Album yang akan dihapus: "; getline(cin, judul);
            deleteParent(L, judul, sukses);
            cout << (sukses ? "Album berhasil dihapus." : "Album tidak ditemukan.") << "\n";
        } else if (pilihan == 3) {
            string judul;
            cout << "Judul Album yang dicari: "; getline(cin, judul);
            adrParent P = findParent(L, judul);
            if (P != nullptr) {
                cout << "Ditemukan: " << P->info.judul << " | Artis: " << P->info.artis
                     << " | Tahun: " << P->info.tahunRilis << "\n";
            } else {
                cout << "Album tidak ditemukan.\n";
            }
        } else if (pilihan == 4) {
            printParent(L);
        } else if (pilihan == 5) {
            string judulAlbum, judulLagu;
            int durasi, diputar;
            cout << "Judul Album tujuan: "; getline(cin, judulAlbum);
            adrParent P = findParent(L, judulAlbum);
            if (P == nullptr) {
                cout << "Album tidak ditemukan.\n";
            } else {
                cout << "Judul Lagu: "; getline(cin, judulLagu);
                cout << "Durasi (detik): "; cin >> durasi;
                cout << "Jumlah Diputar: "; cin >> diputar; cin.ignore();
                insertChild(P, createChild(judulLagu, durasi, diputar));
                cout << "Lagu berhasil ditambahkan ke album.\n";
            }
        } else if (pilihan == 6) {
            string judulAlbum, judulLagu;
            bool sukses = false;
            cout << "Judul Album: "; getline(cin, judulAlbum);
            adrParent P = findParent(L, judulAlbum);
            if (P == nullptr) {
                cout << "Album tidak ditemukan.\n";
            } else {
                cout << "Judul Lagu yang akan dihapus: "; getline(cin, judulLagu);
                deleteChild(P, judulLagu, sukses);
                cout << (sukses ? "Lagu berhasil dihapus." : "Lagu tidak ditemukan.") << "\n";
            }
        } else if (pilihan == 7) {
            string judulAlbum, judulLagu;
            cout << "Judul Album: "; getline(cin, judulAlbum);
            adrParent P = findParent(L, judulAlbum);
            if (P == nullptr) {
                cout << "Album tidak ditemukan.\n";
            } else {
                cout << "Judul Lagu yang dicari: "; getline(cin, judulLagu);
                adrChild C = findChild(P, judulLagu);
                if (C != nullptr) {
                    cout << "Ditemukan: " << C->info.judul << " (" << C->info.durasi
                         << "s, diputar " << C->info.jumlahDiputar << "x)\n";
                } else {
                    cout << "Lagu tidak ditemukan.\n";
                }
            }
        } else if (pilihan == 8) {
            string judulAlbum;
            cout << "Judul Album: "; getline(cin, judulAlbum);
            printChild(findParent(L, judulAlbum));
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 10) {
            string judulAlbum, judulLagu;
            bool sukses = false;
            cout << "Judul Album: "; getline(cin, judulAlbum);
            adrParent P = findParent(L, judulAlbum);
            if (P == nullptr) {
                cout << "Album tidak ditemukan.\n";
            } else {
                cout << "Judul Lagu yang diputar: "; getline(cin, judulLagu);
                playSong(P, judulLagu, sukses);
                cout << (sukses ? "Lagu diputar!" : "Lagu tidak ditemukan.") << "\n";
                adrChild top = mostPlayedSong(P);
                if (top != nullptr) {
                    cout << "Lagu terpopuler saat ini: " << top->info.judul
                         << " (" << top->info.jumlahDiputar << "x)\n";
                }
            }
        } else if (pilihan == 11) {
            runAutomatedTests();
        } else if (pilihan == 0) {
            cout << "Terima kasih.\n";
        } else {
            cout << "Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
