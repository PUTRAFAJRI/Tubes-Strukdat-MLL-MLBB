#ifndef ML_H_INCLUDED
#define ML_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

typedef struct elmSeason *adrSeason;
typedef struct elmHero *adrHero;

struct Season {
    int nomorSeason;
    string namaTema;
    int tahunRilis;
};

struct Hero {
    string namaHero;
    string role;
    float winRate;
    float banRate;
};

struct elmSeason {
    Season info;
    adrSeason next;
    adrSeason prev;
    adrHero firstChild;
};

struct elmHero {
    Hero info;
    adrHero next;
    adrHero prev;
};

struct ListSeason {
    adrSeason first;
    adrSeason last;
};

void createList(ListSeason &L);
bool isEmptyParent(ListSeason L);
bool isEmptyChild(adrSeason p);

adrSeason createParent(int nomorSeason, string namaTema, int tahunRilis);
void insertParent(ListSeason &L, adrSeason p);
void deleteParent(ListSeason &L, int nomorSeason);
adrSeason findParent(ListSeason L, int nomorSeason);
void printParent(ListSeason L);

adrHero createChild(string namaHero, string role, float winRate, float banRate);
void insertChild(adrSeason p, adrHero q);
void deleteChild(adrSeason p, string namaHero);
adrHero findChild(adrSeason p, string namaHero);
void printChild(adrSeason p);

void printAll(ListSeason L);

void insertHeroToAllSeasons(ListSeason L, string namaHero, string role, float winRate, float banRate);
void deleteHeroFromAllSeasons(ListSeason L, string namaHero);
void printAllMetaHeroes(ListSeason L);
adrHero getHighestBanRateHero(adrSeason p);

void printGaris(int panjang, char simbol);
void tampilkanMenu();

#endif // ML_H_INCLUDED
