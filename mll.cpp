#include "mll.h"

void createListParent(ListParent &L) {
    L.first = nullptr;
}

adrParent createParent(string judul, string artis, int tahunRilis) {
    adrParent P = new ElmParent;
    P->info.judul = judul;
    P->info.artis = artis;
    P->info.tahunRilis = tahunRilis;
    P->next = nullptr;
    P->firstChild = nullptr;
    return P;
}

void insertParent(ListParent &L, adrParent P) {
    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrParent Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void deleteParent(ListParent &L, string judulAlbum, bool &sukses) {
    sukses = false;
    if (L.first == nullptr) {
        return;
    }

    adrParent P = L.first;
    adrParent prev = nullptr;

    while (P != nullptr && P->info.judul != judulAlbum) {
        prev = P;
        P = P->next;
    }

    if (P == nullptr) {
        return; // Album tidak ditemukan
    }

    // Hapus seluruh child milik album ini terlebih dahulu agar tidak terjadi memory leak
    adrChild C = P->firstChild;
    while (C != nullptr) {
        adrChild tempC = C;
        C = C->next;
        delete tempC;
    }
    P->firstChild = nullptr;

    // Putuskan elemen parent dari list
    if (P == L.first) {
        L.first = P->next;
    } else {
        prev->next = P->next;
    }
    delete P;
    sukses = true;
}

adrParent findParent(ListParent L, string judulAlbum) {
    adrParent P = L.first;
    while (P != nullptr) {
        if (P->info.judul == judulAlbum) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}

void printParent(ListParent L) {
    if (L.first == nullptr) {
        cout << "[Info] Daftar album kosong." << endl;
        return;
    }
    adrParent P = L.first;
    int idx = 1;
    cout << "=== DAFTAR ALBUM MUSIK ===" << endl;
    while (P != nullptr) {
        cout << idx << ". " << P->info.judul
             << " | Artis: " << P->info.artis
             << " | Tahun: " << P->info.tahunRilis
             << " | Jumlah Lagu: " << countChild(P) << endl;
        P = P->next;
        idx++;
    }
}

adrChild createChild(string judul, int durasi, int jumlahDiputar) {
    adrChild C = new ElmChild;
    C->info.judul = judul;
    C->info.durasi = durasi;
    C->info.jumlahDiputar = jumlahDiputar;
    C->next = nullptr;
    return C;
}

void insertChild(adrParent P, adrChild C) {
    if (P == nullptr) {
        return;
    }
    if (P->firstChild == nullptr) {
        P->firstChild = C;
    } else {
        adrChild Q = P->firstChild;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

void deleteChild(adrParent P, string judulLagu, bool &sukses) {
    sukses = false;
    if (P == nullptr || P->firstChild == nullptr) {
        return;
    }

    adrChild C = P->firstChild;
    adrChild prev = nullptr;

    while (C != nullptr && C->info.judul != judulLagu) {
        prev = C;
        C = C->next;
    }

    if (C == nullptr) {
        return; // Lagu tidak ditemukan pada album ini
    }

    if (C == P->firstChild) {
        P->firstChild = C->next;
    } else {
        prev->next = C->next;
    }
    delete C;
    sukses = true;
}

adrChild findChild(adrParent P, string judulLagu) {
    if (P == nullptr) {
        return nullptr;
    }
    adrChild C = P->firstChild;
    while (C != nullptr) {
        if (C->info.judul == judulLagu) {
            return C;
        }
        C = C->next;
    }
    return nullptr;
}

void printChild(adrParent P) {
    if (P == nullptr) {
        cout << "[Info] Album tidak ditemukan." << endl;
        return;
    }
    cout << "Daftar Lagu pada Album \"" << P->info.judul << "\":" << endl;
    if (P->firstChild == nullptr) {
        cout << "  (Belum ada lagu di album ini)" << endl;
        return;
    }
    adrChild C = P->firstChild;
    int idx = 1;
    while (C != nullptr) {
        int menit = C->info.durasi / 60;
        int detik = C->info.durasi % 60;
        cout << "  " << idx << ". " << C->info.judul
             << " (" << menit << "m " << detik << "s)"
             << " - Diputar: " << C->info.jumlahDiputar << "x" << endl;
        C = C->next;
        idx++;
    }
}

void printAll(ListParent L) {
    if (L.first == nullptr) {
        cout << "[Info] Data Album dan Lagu masih kosong." << endl;
        return;
    }
    cout << "==========================================" << endl;
    cout << "     MANAJEMEN ALBUM MUSIK DAN LAGU       " << endl;
    cout << "==========================================" << endl;
    adrParent P = L.first;
    int idxP = 1;
    while (P != nullptr) {
        cout << idxP << ". Album: " << P->info.judul
             << " | Artis: " << P->info.artis
             << " | Tahun: " << P->info.tahunRilis << endl;
        if (P->firstChild == nullptr) {
            cout << "   -> (Belum memiliki lagu)" << endl;
        } else {
            adrChild C = P->firstChild;
            int idxC = 1;
            while (C != nullptr) {
                int menit = C->info.durasi / 60;
                int detik = C->info.durasi % 60;
                cout << "   -> " << idxC << ". " << C->info.judul
                     << " [" << menit << "m " << detik << "s | "
                     << C->info.jumlahDiputar << "x diputar]" << endl;
                C = C->next;
                idxC++;
            }
            cout << "   [Total Lagu: " << countChild(P)
                 << " | Total Durasi: " << totalDuration(P) << " detik]" << endl;
        }
        P = P->next;
        idxP++;
    }
    cout << "==========================================" << endl;
}

int countChild(adrParent P) {
    if (P == nullptr) return 0;
    int count = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        count++;
        C = C->next;
    }
    return count;
}

int totalDuration(adrParent P) {
    if (P == nullptr) return 0;
    int total = 0;
    adrChild C = P->firstChild;
    while (C != nullptr) {
        total += C->info.durasi;
        C = C->next;
    }
    return total;
}

adrChild mostPlayedSong(adrParent P) {
    if (P == nullptr || P->firstChild == nullptr) return nullptr;
    adrChild best = P->firstChild;
    adrChild C = P->firstChild->next;
    while (C != nullptr) {
        if (C->info.jumlahDiputar > best->info.jumlahDiputar) {
            best = C;
        }
        C = C->next;
    }
    return best;
}

void playSong(adrParent P, string judulLagu, bool &sukses) {
    sukses = false;
    adrChild C = findChild(P, judulLagu);
    if (C != nullptr) {
        C->info.jumlahDiputar++;
        sukses = true;
    }
}
