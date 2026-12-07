#include "ML.h"

int main()
{
    ListSeason L;
    adrSeason p;
    adrHero q;

    createList(L);

    p = createParent(37, "Rising of the Sea", 2025);
    insertParent(L, p);
    p = createParent(38, "Wonders of Eruditio", 2025);
    insertParent(L, p);
    p = createParent(39, "Fury of the Abyss", 2025);
    insertParent(L, p);
    p = createParent(40, "Clash of Dawn", 2026);
    insertParent(L, p);
    p = createParent(41, "Echoes of Astral", 2026);
    insertParent(L, p);
    p = createParent(42, "Eternal Sovereign", 2026);
    insertParent(L, p);

    p = findParent(L, 37);
    if (p != nullptr) {
        q = createChild("Zhuxin", "Mage", 55.4, 76.2);
        insertChild(p, q);
        q = createChild("Suyou", "Assassin", 54.1, 68.5);
        insertChild(p, q);
        q = createChild("Ling", "Assassin", 53.8, 54.0);
        insertChild(p, q);
    }

    p = findParent(L, 38);
    if (p != nullptr) {
        q = createChild("Mathilda", "Support", 56.1, 71.4);
        insertChild(p, q);
        q = createChild("Harith", "Mage", 54.9, 63.2);
        insertChild(p, q);
        q = createChild("Hylos", "Tank", 55.7, 58.9);
        insertChild(p, q);
    }

    p = findParent(L, 39);
    if (p != nullptr) {
        q = createChild("Lukas", "Fighter", 56.8, 80.1);
        insertChild(p, q);
        q = createChild("Granger", "Marksman", 54.5, 66.7);
        insertChild(p, q);
        q = createChild("Joy", "Assassin", 53.6, 59.3);
        insertChild(p, q);
    }

    p = findParent(L, 40);
    if (p != nullptr) {
        q = createChild("Hayabusa", "Assassin", 54.7, 74.8);
        insertChild(p, q);
        q = createChild("Chip", "Tank", 55.2, 69.5);
        insertChild(p, q);
        q = createChild("Moskov", "Marksman", 53.4, 51.2);
        insertChild(p, q);
    }

    p = findParent(L, 41);
    if (p != nullptr) {
        q = createChild("Kalea", "Fighter", 56.3, 79.4);
        insertChild(p, q);
        q = createChild("Carmilla", "Support", 55.0, 52.8);
        insertChild(p, q);
        q = createChild("Phoveus", "Fighter", 54.2, 61.0);
        insertChild(p, q);
    }

    p = findParent(L, 42);
    if (p != nullptr) {
        q = createChild("Zetian", "Mage", 56.9, 82.3);
        insertChild(p, q);
        q = createChild("Julian", "Fighter", 54.6, 64.1);
        insertChild(p, q);
        q = createChild("Bruno", "Marksman", 53.9, 49.7);
        insertChild(p, q);
    }

    int pilihan;
    do {
        tampilkanMenu();
        cin >> pilihan;

        if (pilihan == 1) {
            int nomor, tahun;
            string tema;
            cout << "Nomor Season: ";
            cin >> nomor;
            if (findParent(L, nomor) != nullptr) {
                cout << "Season " << nomor << " sudah terdaftar!" << endl;
            } else {
                cin.ignore();
                cout << "Nama Tema Season: ";
                getline(cin, tema);
                cout << "Tahun Rilis: ";
                cin >> tahun;
                p = createParent(nomor, tema, tahun);
                insertParent(L, p);
                cout << "Season berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            int nomor;
            cout << "Masukkan Nomor Season tujuan: ";
            cin >> nomor;
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                string nama, role;
                float wr, br;
                cin.ignore();
                cout << "Nama Hero: ";
                getline(cin, nama);
                if (findChild(p, nama) != nullptr) {
                    cout << "Hero sudah ada di Season " << nomor << "!" << endl;
                } else {
                    cout << "Role: ";
                    getline(cin, role);
                    cout << "Win Rate (%): ";
                    cin >> wr;
                    cout << "Ban Rate (%): ";
                    cin >> br;
                    q = createChild(nama, role, wr, br);
                    insertChild(p, q);
                    cout << "Hero berhasil ditambahkan." << endl;
                }
            }
        } else if (pilihan == 3) {
            int nomor;
            cout << "Masukkan Nomor Season yang akan dihapus: ";
            cin >> nomor;
            deleteParent(L, nomor);
        } else if (pilihan == 4) {
            int nomor;
            string nama;
            cout << "Masukkan Nomor Season: ";
            cin >> nomor;
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                cin.ignore();
                cout << "Masukkan Nama Hero yang akan dihapus: ";
                getline(cin, nama);
                deleteChild(p, nama);
            }
        } else if (pilihan == 5) {
            int nomor;
            cout << "Masukkan Nomor Season yang dicari: ";
            cin >> nomor;
            p = findParent(L, nomor);
            if (p != nullptr) {
                cout << "Ditemukan -> Season " << p->info.nomorSeason
                     << " | Tema: " << p->info.namaTema
                     << " (" << p->info.tahunRilis << ")" << endl;
            } else {
                cout << "Season tidak ditemukan." << endl;
            }
        } else if (pilihan == 6) {
            int nomor;
            string nama;
            cout << "Masukkan Nomor Season: ";
            cin >> nomor;
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                cin.ignore();
                cout << "Masukkan Nama Hero yang dicari: ";
                getline(cin, nama);
                q = findChild(p, nama);
                if (q != nullptr) {
                    cout << "Ditemukan -> " << q->info.namaHero
                         << " [" << q->info.role << "] | WR: " << q->info.winRate
                         << "% | BR: " << q->info.banRate << "%" << endl;
                } else {
                    cout << "Hero tidak ditemukan di Season " << nomor << "." << endl;
                }
            }
        } else if (pilihan == 7) {
            printParent(L);
        } else if (pilihan == 8) {
            int nomor;
            cout << "Masukkan Nomor Season: ";
            cin >> nomor;
            printChild(findParent(L, nomor));
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 10) {
            string nama, role;
            float wr, br;
            cin.ignore();
            cout << "Nama Hero All-Meta: ";
            getline(cin, nama);
            cout << "Role: ";
            getline(cin, role);
            cout << "Win Rate (%): ";
            cin >> wr;
            cout << "Ban Rate (%): ";
            cin >> br;
            insertHeroToAllSeasons(L, nama, role, wr, br);
        } else if (pilihan == 11) {
            string nama;
            cin.ignore();
            cout << "Nama Hero All-Meta yang akan dihapus: ";
            getline(cin, nama);
            deleteHeroFromAllSeasons(L, nama);
        } else if (pilihan == 12) {
            printAllMetaHeroes(L);
        } else if (pilihan == 13) {
            int nomor;
            cout << "Masukkan Nomor Season: ";
            cin >> nomor;
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else if (isEmptyChild(p)) {
                cout << "Belum ada data hero pada Season " << nomor << "." << endl;
            } else {
                q = getHighestBanRateHero(p);
                cout << "Hero Ban Rate Tertinggi di Season " << nomor << ": "
                     << q->info.namaHero << " (" << q->info.banRate << "%)" << endl;
            }
        }
    } while (pilihan != 0);

    return 0;
}
