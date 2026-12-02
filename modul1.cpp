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

// Yeni kitabi listenin en basina ekler.
// Liste bossa yeni dugum hem listenin basi hem de sonu olur.
void kitabiBasaEkle(Kitap k) {
    KitapDugum* yeni = new KitapDugum;
    yeni->veri = k;
    yeni->prev = NULL;
    yeni->next = kitapBas;

    if (kitapBas == NULL) {
        kitapSon = yeni;
    } else {
        kitapBas->prev = yeni;
    }
    kitapBas = yeni;
}

// Kitaplari sondan basa prev ile yazdirir.
void geriListele() {
    if (kitapSon == NULL) {
        cout << "Katalogda kitap yok." << endl;
        return;
    }
    KitapDugum* gecici = kitapSon;
    while (gecici != NULL) {
        kitapYazdir(gecici->veri);
        gecici = gecici->prev;
    }
}

// Verilen IDye sahip kitabin dugumunu bulur eger yoksa NULL dondurur.
KitapDugum* kitapBul(int id) {
    KitapDugum* gecici = kitapBas;
    while (gecici != NULL) {
        if (gecici->veri.id == id) {
            return gecici;
        }
        gecici = gecici->next;
    }
    return NULL;
}

// Yeni kitabi IDsi hedefID olan kitabin onune ekliyor.
// Hedef bulunamazsa false donduruyor.
bool kitabiArayaEkle(int hedefId, Kitap k) {
    KitapDugum* hedef = kitapBul(hedefId);
    if (hedef == NULL) {
        return false;
    }

    // Hedef eger ilk dugumse bu islem basa eklemeyle ayni
    if (hedef == kitapBas) {
        kitabiBasaEkle(k);
        return true;
    }

    KitapDugum* yeni = new KitapDugum;
    yeni->veri = k;
    yeni->prev = hedef->prev;
    yeni->next = hedef;

    hedef->prev->next = yeni;
    hedef->prev = yeni;
    return true;
}

// ID'si verilen kitabi listeden cikariyor ve bellegini geri veriyor.
// Kitap bulunamazsa false donduruyor.
bool kitabiSil(int id) {
    KitapDugum* silinecek = kitapBul(id);
    if (silinecek == NULL) {
        return false;
    }

    // kendinden onceki dugumun next baglantisini duzeltir
    if (silinecek->prev != NULL) {
        silinecek->prev->next = silinecek->next;
    } else {
        kitapBas = silinecek->next;
    }

    // kendinden sonra gelen dugumun prev baglantisini duzeltir
    if (silinecek->next != NULL) {
        silinecek->next->prev = silinecek->prev;
    } else {
        kitapSon = silinecek->prev;
    }

    delete silinecek;
    return true;
}

void modul1Menu() {
    // daha sonra doldurulacak
}
