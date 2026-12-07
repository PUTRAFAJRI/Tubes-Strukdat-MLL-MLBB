#include "ML.h"

void createList(ListSeason &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyParent(ListSeason L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyChild(adrSeason p) {
    return p == nullptr || p->firstChild == nullptr;
}

void printGaris(int panjang, char simbol) {
    for (int i = 0; i < panjang; i++) {
        cout << simbol;
    }
    cout << endl;
}

void tampilkanMenu() {
    cout << endl;
    printGaris(48, '=');
    cout << "       MENU SEASON META HERO TRACKER" << endl;
    printGaris(48, '=');
    cout << "1.  Tambah Season (Insert Parent)" << endl;
    cout << "2.  Tambah Hero Meta ke Season (Insert Child)" << endl;
    cout << "3.  Hapus Season (Delete Parent)" << endl;
    cout << "4.  Hapus Hero dari Season (Delete Child)" << endl;
    cout << "5.  Cari Season (Find Parent)" << endl;
    cout << "6.  Cari Hero di Season (Find Child)" << endl;
    cout << "7.  Tampilkan Daftar Season (Print Parent)" << endl;
    cout << "8.  Tampilkan Hero per Season (Print Child)" << endl;
    cout << "9.  Tampilkan Semua Data (Print All)" << endl;
    cout << "10. Tambah Hero All-Meta (Semua Season)" << endl;
    cout << "11. Hapus Hero All-Meta (Semua Season)" << endl;
    cout << "12. Cek Daftar Hero All-Meta" << endl;
    cout << "13. Cek Hero Ban Rate Tertinggi per Season" << endl;
    cout << "0.  Keluar" << endl;
    printGaris(48, '-');
    cout << "Pilih menu: ";
}

adrSeason createParent(int nomorSeason, string namaTema, int tahunRilis) {
    adrSeason p = new elmSeason;
    p->info.nomorSeason = nomorSeason;
    p->info.namaTema = namaTema;
    p->info.tahunRilis = tahunRilis;
    p->firstChild = nullptr;
    p->next = nullptr;
    p->prev = nullptr;
    return p;
}

void insertParent(ListSeason &L, adrSeason p) {
    if (isEmptyParent(L)) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        p->prev = L.last;
        L.last = p;
    }
}

void deleteParent(ListSeason &L, int nomorSeason) {
    adrSeason p = findParent(L, nomorSeason);
    if (p == nullptr) {
        cout << "Season " << nomorSeason << " tidak ditemukan." << endl;
        return;
    }

    adrHero q = p->firstChild;
    while (q != nullptr) {
        adrHero temp = q;
        q = q->next;
        delete temp;
    }
    p->firstChild = nullptr;

    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
    cout << "Season " << nomorSeason << " beserta seluruh hero di dalamnya berhasil dihapus." << endl;
}

adrSeason findParent(ListSeason L, int nomorSeason) {
    adrSeason p = L.first;
    while (p != nullptr) {
        if (p->info.nomorSeason == nomorSeason) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

void printParent(ListSeason L) {
    if (isEmptyParent(L)) {
        cout << "Data Season masih kosong." << endl;
        return;
    }
    adrSeason p = L.first;
    printGaris(48, '=');
    cout << "                 DAFTAR SEASON" << endl;
    printGaris(48, '=');
    while (p != nullptr) {
        cout << "Season " << p->info.nomorSeason
             << " | Tema: " << p->info.namaTema
             << " (" << p->info.tahunRilis << ")" << endl;
        p = p->next;
    }
    printGaris(48, '=');
}

adrHero createChild(string namaHero, string role, float winRate, float banRate) {
    adrHero q = new elmHero;
    q->info.namaHero = namaHero;
    q->info.role = role;
    q->info.winRate = winRate;
    q->info.banRate = banRate;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

void insertChild(adrSeason p, adrHero q) {
    if (p == nullptr) {
        cout << "Parent Season tidak valid." << endl;
        return;
    }
    if (isEmptyChild(p)) {
        p->firstChild = q;
    } else {
        adrHero temp = p->firstChild;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = q;
        q->prev = temp;
    }
}

void deleteChild(adrSeason p, string namaHero) {
    if (p == nullptr) {
        cout << "Season tidak ditemukan." << endl;
        return;
    }
    adrHero q = findChild(p, namaHero);
    if (q == nullptr) {
        cout << "Hero " << namaHero << " tidak ditemukan di Season " << p->info.nomorSeason << "." << endl;
        return;
    }

    if (q == p->firstChild) {
        p->firstChild = q->next;
        if (p->firstChild != nullptr) {
            p->firstChild->prev = nullptr;
        }
    } else {
        q->prev->next = q->next;
        if (q->next != nullptr) {
            q->next->prev = q->prev;
        }
    }
    delete q;
    cout << "Hero " << namaHero << " berhasil dihapus dari Season " << p->info.nomorSeason << "." << endl;
}

adrHero findChild(adrSeason p, string namaHero) {
    if (p == nullptr) {
        return nullptr;
    }
    adrHero q = p->firstChild;
    while (q != nullptr) {
        if (q->info.namaHero == namaHero) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

void printChild(adrSeason p) {
    if (p == nullptr) {
        cout << "Season tidak ditemukan." << endl;
        return;
    }
    printGaris(48, '-');
    cout << "Hero Meta Season " << p->info.nomorSeason << " (" << p->info.namaTema << "):" << endl;
    printGaris(48, '-');
    if (isEmptyChild(p)) {
        cout << "  - Belum ada hero meta yang tercatat." << endl;
        return;
    }
    adrHero q = p->firstChild;
    int no = 1;
    while (q != nullptr) {
        cout << "  " << no++ << ". " << q->info.namaHero
             << " [" << q->info.role << "] | WR: " << q->info.winRate
             << "% | BR: " << q->info.banRate << "%" << endl;
        q = q->next;
    }
}

void printAll(ListSeason L) {
    if (isEmptyParent(L)) {
        cout << "Data Multi Linked List kosong." << endl;
        return;
    }
    adrSeason p = L.first;
    cout << endl;
    printGaris(52, '=');
    cout << "           REKAP SEASON META HERO TRACKER" << endl;
    printGaris(52, '=');
    while (p != nullptr) {
        cout << "Season " << p->info.nomorSeason << " - " << p->info.namaTema
             << " (" << p->info.tahunRilis << ")" << endl;
        if (isEmptyChild(p)) {
            cout << "  -> Tidak ada data hero meta." << endl;
        } else {
            adrHero q = p->firstChild;
            while (q != nullptr) {
                cout << "  -> " << q->info.namaHero
                     << " (" << q->info.role << ") | WR: " << q->info.winRate
                     << "% | BR: " << q->info.banRate << "%" << endl;
                q = q->next;
            }
        }
        printGaris(52, '-');
        p = p->next;
    }
}

void insertHeroToAllSeasons(ListSeason L, string namaHero, string role, float winRate, float banRate) {
    if (isEmptyParent(L)) {
        cout << "Data Season kosong. Tambahkan Season terlebih dahulu." << endl;
        return;
    }
    adrSeason p = L.first;
    int count = 0;
    while (p != nullptr) {
        if (findChild(p, namaHero) == nullptr) {
            adrHero q = createChild(namaHero, role, winRate, banRate);
            insertChild(p, q);
            count++;
        }
        p = p->next;
    }
    cout << "Hero " << namaHero << " berhasil ditambahkan sebagai All-Meta ke " << count << " season." << endl;
}

void deleteHeroFromAllSeasons(ListSeason L, string namaHero) {
    if (isEmptyParent(L)) {
        cout << "Data Season kosong." << endl;
        return;
    }
    adrSeason p = L.first;
    int count = 0;
    while (p != nullptr) {
        if (findChild(p, namaHero) != nullptr) {
            deleteChild(p, namaHero);
            count++;
        }
        p = p->next;
    }
    if (count == 0) {
        cout << "Hero " << namaHero << " tidak ditemukan di season mana pun." << endl;
    } else {
        cout << "Total dihapus dari " << count << " season." << endl;
    }
}

void printAllMetaHeroes(ListSeason L) {
    if (isEmptyParent(L) || isEmptyChild(L.first)) {
        cout << "Belum ada hero yang berstatus All-Meta." << endl;
        return;
    }
    adrHero kandidat = L.first->firstChild;
    int totalAllMeta = 0;

    printGaris(48, '-');
    cout << "DAFTAR HERO ALL-META (META DI SEMUA SEASON):" << endl;
    printGaris(48, '-');

    while (kandidat != nullptr) {
        bool adaDiSemua = true;
        adrSeason p = L.first->next;
        while (p != nullptr) {
            if (findChild(p, kandidat->info.namaHero) == nullptr) {
                adaDiSemua = false;
                break;
            }
            p = p->next;
        }
        if (adaDiSemua) {
            cout << "  - " << kandidat->info.namaHero << " [" << kandidat->info.role << "]" << endl;
            totalAllMeta++;
        }
        kandidat = kandidat->next;
    }

    if (totalAllMeta == 0) {
        cout << "  Tidak ada hero yang bertahan meta di seluruh season." << endl;
    }
}

adrHero getHighestBanRateHero(adrSeason p) {
    if (isEmptyChild(p)) {
        return nullptr;
    }
    adrHero q = p->firstChild;
    adrHero highest = q;
    while (q != nullptr) {
        if (q->info.banRate > highest->info.banRate) {
            highest = q;
        }
        q = q->next;
    }
    return highest;
}
