#ifndef MODUL3_H
#define MODUL3_H

#include "modul1.h"

const int MAKS_KITAP = 100;

// Bagli listedeki kitaplari diziye kopyalar ve kitap sayisini dondurur.
int listedenDiziyeAktar(Kitap dizi[]);

// Dizideki kitaplari tablo halinde ekrana yazdirir.
void diziyiYazdir(Kitap dizi[], int n);

// Siralama fonksiyonlari; sayaclar referans (&) ile disari aktarilir.
void bubbleSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& takas);
void insertionSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& kaydirma);
void quickSortID(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas);

// ID'ye gore sirali dizide arar. Bulursa indisini, bulamazsa -1 dondurur.
int binarySearchID(Kitap dizi[], int n, int arananId, int& adimSayisi);

// Modul 3 alt menusunu calistirir.
void modul3Menu();

#endif
