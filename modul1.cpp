#include <iostream>
#include <fstream>
#include "modul1.h"

using namespace std;

KitapDugum* kitapBas = NULL;
KitapDugum* kitapSon = NULL;
DuyuruDugum* sonDuyuru = NULL;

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

// Katalogdaki kitap sayisini toplam syf sayisini ve ortalama syf sayisini
// en az  syf sayisi olan ve en cok syf sayisi olan kitabi bulur 
// sonra sayfa sayisi esiginden fazla syf sayisi olan kitaplari ayrica listeler.
void katalogAnalizEt(int sayfaEsigi) {
    if (kitapBas == NULL) {
        cout << "Katalogda kitap yok, analiz yapilamadi." << endl;
        return;
    }

    int kitapSayisi = 0;
    int toplamSayfa = 0;
    KitapDugum* enAz = kitapBas;
    KitapDugum* enCok = kitapBas;

    KitapDugum* gecici = kitapBas;
    while (gecici != NULL) {
        kitapSayisi++;
        toplamSayfa += gecici->veri.sayfaSayisi;

        if (gecici->veri.sayfaSayisi < enAz->veri.sayfaSayisi) {
            enAz = gecici;
        }
        if (gecici->veri.sayfaSayisi > enCok->veri.sayfaSayisi) {
            enCok = gecici;
        }
        gecici = gecici->next;
    }

    double ortalama = (double)toplamSayfa / kitapSayisi;

    cout << "Toplam kitap sayisi   : " << kitapSayisi << endl;
    cout << "Toplam sayfa sayisi   : " << toplamSayfa << endl;
    cout << "Ortalama sayfa sayisi : " << ortalama << endl;
    cout << "En az sayfa sayisi    : ";
    kitapYazdir(enAz->veri);
    cout << "En cok sayfa sayisi   : ";
    kitapYazdir(enCok->veri);

    cout << endl << sayfaEsigi << " sayfadan fazla olan kitaplar:" << endl;
    bool bulundu = false;
    gecici = kitapBas;
    while (gecici != NULL) {
        if (gecici->veri.sayfaSayisi > sayfaEsigi) {
            kitapYazdir(gecici->veri);
            bulundu = true;
        }
        gecici = gecici->next;
    }
    if (!bulundu) {
        cout << "Bu esigi asan kitap yok." << endl;
    }
}

// Yeni duyuruyu listenin en sonuna ekler.
// Son dugumun nexti her zaman ilk dugumu gosterir
void duyuruEkle(string metin) {
    DuyuruDugum* yeni = new DuyuruDugum;
    yeni->metin = metin;

    if (sonDuyuru == NULL) {
        // Tek dugum kendini gosterir
        yeni->next = yeni;
    } else {
        yeni->next = sonDuyuru->next;
        sonDuyuru->next = yeni;
    }
    sonDuyuru = yeni;
}

// ilk duyurudan baslayip yazdirir
// Tekrar ilk dugume gelince durdugu icin sonsuz donguye girmez.
void duyuruListele() {
    if (sonDuyuru == NULL) {
        cout << "Duyuru panosu bos." << endl;
        return;
    }

    DuyuruDugum* ilk = sonDuyuru->next;
    DuyuruDugum* gecici = ilk;
    int sira = 1;
    do {
        cout << sira << ". " << gecici->metin << endl;
        sira++;
        gecici = gecici->next;
    } while (gecici != ilk);

    cout << "(Bir tur tamamlandi, tekrar ilk duyuruya donuldu: "
         << ilk->metin << ")" << endl;
}

// katalogdaki tum kitaplari metin dosyasina yazar dosya yoksa dosya olusturur
// dosya formatina gore her bir kitap bir satira yazilir ve alanlar ; ile ayriilir
void dosyayaYaz(string dosyaAdi) {
    if (kitapBas == NULL) {
        cout << "Katalogda kitap yok, dosyaya yazilacak kayit bulunamadi." << endl;
        return;
    }

    ofstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        cout << "Dosya acilamadi: " << dosyaAdi << endl;
        return;
    }

    int kayitSayisi = 0;
    KitapDugum* gecici = kitapBas;
    while (gecici != NULL) {
        dosya << gecici->veri.id << ";"
              << gecici->veri.kitapAdi << ";"
              << gecici->veri.yazarAdi << ";"
              << gecici->veri.sayfaSayisi << endl;
        kayitSayisi++;
        gecici = gecici->next;
    }
    dosya.close();

    cout << kayitSayisi << " kitap '" << dosyaAdi << "' dosyasina yazildi." << endl;
}

// dosyadan kitap bilgilerini okur ve ekrana yazdirir 
void dosyadanOku(string dosyaAdi) {
    ifstream dosya(dosyaAdi.c_str());
    if (!dosya.is_open()) {
        cout << "Dosya acilamadi: " << dosyaAdi << endl;
        return;
    }

    string id, kitapAdi, yazarAdi, sayfaSayisi;
    int kayitSayisi = 0;

    cout << "--- " << dosyaAdi << " dosyasindaki kayitlar ---" << endl;
    while (getline(dosya, id, ';') &&
           getline(dosya, kitapAdi, ';') &&
           getline(dosya, yazarAdi, ';') &&
           getline(dosya, sayfaSayisi)) {
        cout << id << " | " << kitapAdi << " | " << yazarAdi
             << " | " << sayfaSayisi << " sayfa" << endl;
        kayitSayisi++;
    }
    dosya.close();

    if (kayitSayisi == 0) {
        cout << "Dosyada kayit yok." << endl;
    }
}

void modul1Menu() {
    // daha sonra doldurulacak
}
