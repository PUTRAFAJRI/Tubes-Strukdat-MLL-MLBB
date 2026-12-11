#include "ML.h"

int bacaInt() {
    string s;
    while (true) {
        if (!getline(cin, s)) return 0;
        if (!s.empty()) {
            bool valid = true;
            int start = (s[0] == '-') ? 1 : 0;
            if (start == 1 && s.length() == 1) valid = false;
            for (int i = start; i < (int)s.length(); i++) {
                if (s[i] < '0' || s[i] > '9') {
                    valid = false;
                    break;
                }
            }
            if (valid) return stoi(s);
        }
        cout << "Input harus angka: ";
    }
}

float bacaFloat() {
    string s;
    while (true) {
        if (!getline(cin, s)) return 0.0f;
        if (!s.empty()) {
            bool valid = true;
            int titik = 0;
            int start = (s[0] == '-') ? 1 : 0;
            if (start == 1 && s.length() == 1) valid = false;
            for (int i = start; i < (int)s.length(); i++) {
                if (s[i] == '.') {
                    titik++;
                    if (titik > 1) {
                        valid = false;
                        break;
                    }
                } else if (s[i] < '0' || s[i] > '9') {
                    valid = false;
                    break;
                }
            }
            if (valid) return stof(s);
        }
        cout << "Input harus angka desimal/bulat: ";
    }
}

string bacaString() {
    string s;
    if (!getline(cin, s)) return "";
    return s;
}

int main() {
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
        pilihan = bacaInt();
        if (cin.eof()) break;

        if (pilihan == 1) {
            int nomor, tahun;
            string tema;
            cout << "Nomor Season: ";
            nomor = bacaInt();
            if (findParent(L, nomor) != nullptr) {
                cout << "Season " << nomor << " sudah terdaftar!" << endl;
            } else {
                cout << "Nama Tema Season: ";
                tema = bacaString();
                cout << "Tahun Rilis: ";
                tahun = bacaInt();
                p = createParent(nomor, tema, tahun);
                insertParent(L, p);
                cout << "Season berhasil ditambahkan." << endl;
            }
        } else if (pilihan == 2) {
            int nomor;
            cout << "Masukkan Nomor Season tujuan: ";
            nomor = bacaInt();
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                string nama, role;
                float wr, br;
                cout << "Nama Hero: ";
                nama = bacaString();
                if (findChild(p, nama) != nullptr) {
                    cout << "Hero sudah ada di Season " << nomor << "!" << endl;
                } else {
                    cout << "Role: ";
                    role = bacaString();
                    cout << "Win Rate (%): ";
                    wr = bacaFloat();
                    cout << "Ban Rate (%): ";
                    br = bacaFloat();
                    q = createChild(nama, role, wr, br);
                    insertChild(p, q);
                    cout << "Hero berhasil ditambahkan." << endl;
                }
            }
        } else if (pilihan == 3) {
            int nomor;
            cout << "Masukkan Nomor Season yang akan dihapus: ";
            nomor = bacaInt();
            deleteParent(L, nomor);
        } else if (pilihan == 4) {
            int nomor;
            string nama;
            cout << "Masukkan Nomor Season: ";
            nomor = bacaInt();
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                cout << "Masukkan Nama Hero yang akan dihapus: ";
                nama = bacaString();
                deleteChild(p, nama);
            }
        } else if (pilihan == 5) {
            int nomor;
            cout << "Masukkan Nomor Season yang dicari: ";
            nomor = bacaInt();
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
            nomor = bacaInt();
            p = findParent(L, nomor);
            if (p == nullptr) {
                cout << "Season tidak ditemukan." << endl;
            } else {
                cout << "Masukkan Nama Hero yang dicari: ";
                nama = bacaString();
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
            nomor = bacaInt();
            printChild(findParent(L, nomor));
        } else if (pilihan == 9) {
            printAll(L);
        } else if (pilihan == 10) {
            string nama, role;
            float wr, br;
            cout << "Nama Hero All-Meta: ";
            nama = bacaString();
            cout << "Role: ";
            role = bacaString();
            cout << "Win Rate (%): ";
            wr = bacaFloat();
            cout << "Ban Rate (%): ";
            br = bacaFloat();
            insertHeroToAllSeasons(L, nama, role, wr, br);
        } else if (pilihan == 11) {
            string nama;
            cout << "Nama Hero All-Meta yang akan dihapus: ";
            nama = bacaString();
            deleteHeroFromAllSeasons(L, nama);
        } else if (pilihan == 12) {
            printAllMetaHeroes(L);
        } else if (pilihan == 13) {
            int nomor;
            cout << "Masukkan Nomor Season: ";
            nomor = bacaInt();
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
        } else if (pilihan != 0) {
            cout << "Menu tidak tersedia." << endl;
        }
    } while (pilihan != 0);

    return 0;
}
