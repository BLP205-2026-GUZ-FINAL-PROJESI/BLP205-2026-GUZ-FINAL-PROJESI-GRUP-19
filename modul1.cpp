#include <iostream>
#include "modul1.h"

using namespace std;

KitapDugum* kitapBas = NULL;
KitapDugum* kitapSon = NULL;
DuyuruDugum* duyuruSon = NULL;

// bir kitabin bilgilerini tek satirda ekrana yazar.
void kitapYazdir(Kitap k) {
    cout << k.id << " | " << k.kitapAdi << " | " << k.yazarAdi
         << " | " << k.sayfaSayisi << " sayfa" << endl;
}

// yeni kitabi listenin sonuna ekler.
// liste bossa yeni dugum hem bas dugum hem de son dugum olur.
void kitabiSonaEkle(Kitap k) {
    KitapDugum* yeni = new KitapDugum;
    yeni->veri = k;
    yeni->next = NULL;
    yeni->prev = kitapSon;

    if (kitapBas == NULL) {
        kitapBas = yeni;
    } else {
        kitapSon->next = yeni;
    }
    kitapSon = yeni;
}

// kitap listesini bastan sona dogru ekrana yazar.
void ileriListele() {
    if (kitapBas == NULL) {
        cout << "Katalogda kitap yok." << endl;
        return;
    }
    KitapDugum* gecici = kitapBas;
    while (gecici != NULL) {
        kitapYazdir(gecici->veri);
        gecici = gecici->next;
    }
}

void modul1Menu() {
    // daha sonra doldurulacak
}
