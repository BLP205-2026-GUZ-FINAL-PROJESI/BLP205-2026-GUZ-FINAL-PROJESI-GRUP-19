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

// Kitap listesindeki tum dugumleri siler.
void kitapListesiniTemizle() {
    KitapDugum* gecici = kitapBas;
    while (gecici != NULL) {
        KitapDugum* sonraki = gecici->next;
        delete gecici;
        gecici = sonraki;
    }
    kitapBas = NULL;
    kitapSon = NULL;
}

// Dairesel duyuru listesinisiler. 
//Once daireyi duz liste haline getirir sonra dugumleri siler.
void duyuruListesiniTemizle() {
    if (sonDuyuru == NULL) {
        return;
    }
    DuyuruDugum* gecici = sonDuyuru->next;
    sonDuyuru->next = NULL;
    while (gecici != NULL) {
        DuyuruDugum* sonraki = gecici->next;
        delete gecici;
        gecici = sonraki;
    }
    sonDuyuru = NULL;
}

// Programin acilisinda test etmke icin ornek kitap ve duyurulari yukler.
void modul1OrnekVeriYukle() {
    Kitap k1 = {101, "Sefiller", "Victor Hugo", 450};
    Kitap k2 = {102, "Simyaci", "Paulo Coelho", 190};
    Kitap k3 = {103, "Kurk Mantolu Madonna", "Sabahattin Ali", 160};
    Kitap k4 = {104, "Nutuk", "Mustafa Kemal Ataturk", 600};
    Kitap k5 = {105, "Suc ve Ceza", "Fyodor Dostoyevski", 520};
    kitabiSonaEkle(k1);
    kitabiSonaEkle(k2);
    kitabiSonaEkle(k3);
    kitabiSonaEkle(k4);
    kitabiSonaEkle(k5);

    duyuruEkle("Kutuphane hafta ici 08:00 - 22:00 arasi aciktir.");
    duyuruEkle("Final haftasinda kutuphane 24 saat acik olacaktir.");
    duyuruEkle("Odunc alinan kitaplar 15 gun icinde iade edilmelidir.");
}

// Kullanicidan tam sayi alir. 
//gecersiz bir giris yapilirsa hata mesaji verip tekrar ister.
int sayiAl(string mesaj) {
    int sayi;
    while (true) {
        cout << mesaj;
        cin >> sayi;
        if (cin.eof()) {
            // Giris tamamen kapandiysa (Ctrl+D) sonsuz donguye girme
            return 0;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris, lutfen bir sayi giriniz." << endl;
        } else {
            cin.ignore(10000, '\n');
            return sayi;
        }
    }
}

// Kullanicidan yeni kitabin bilgilerini alir.
// Ayni IDye sahip kitap varsa false dondurur.
bool kitapBilgisiAl(Kitap& k) {
    k.id = sayiAl("Kitap ID: ");
    if (kitapBul(k.id) != NULL) {
        cout << "Bu ID ile kayitli bir kitap zaten var." << endl;
        return false;
    }
    cout << "Kitap adi: ";
    getline(cin, k.kitapAdi);
    cout << "Yazar adi: ";
    getline(cin, k.yazarAdi);
    k.sayfaSayisi = sayiAl("Sayfa sayisi: ");
    if (k.sayfaSayisi <= 0) {
        cout << "Sayfa sayisi 0'dan buyuk olmalidir." << endl;
        return false;
    }
    return true;
}

// Modul 1 alt menusu ,0 secilince ana menuye doner.
void modul1Menu() {
    string dosyaAdi = "katalog.txt";
    int secim;
    do {
        cout << endl << "--- [MODUL 1: BAGLI LISTELER & DOSYA ISLEMLERI] ---" << endl;
        cout << "1. Kitap Basa Ekle (Cift Yonlu Bagli Liste)" << endl;
        cout << "2. Kitap Sona Ekle (Cift Yonlu Bagli Liste)" << endl;
        cout << "3. Kitap Araya Ekle (Hedef ID Oncesine)" << endl;
        cout << "4. Kitap Sil (ID ile)" << endl;
        cout << "5. Kitaplari Bastan Sona Listele (next ile)" << endl;
        cout << "6. Kitaplari Sondan Basa Listele (prev ile)" << endl;
        cout << "7. Katalog Analizi (Toplam, Ortalama, Min, Max, Filtre)" << endl;
        cout << "8. Duyurulari Goruntule (Dairesel Liste)" << endl;
        cout << "9. Duyuru Ekle (Dairesel Liste)" << endl;
        cout << "10. Katalogu Dosyaya Yaz ve Dosyadan Oku" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = sayiAl("Alt Seciminiz: ");
        cout << endl;

        Kitap k;
        switch (secim) {
            case 1:
                if (kitapBilgisiAl(k)) {
                    kitabiBasaEkle(k);
                    cout << "Kitap basa eklendi." << endl;
                }
                break;
            case 2:
                if (kitapBilgisiAl(k)) {
                    kitabiSonaEkle(k);
                    cout << "Kitap sona eklendi." << endl;
                }
                break;
            case 3: {
                int hedefId = sayiAl("Hangi ID'li kitabin onune eklensin: ");
                if (kitapBul(hedefId) == NULL) {
                    cout << "Hedef kitap bulunamadi." << endl;
                } else if (kitapBilgisiAl(k)) {
                    kitabiArayaEkle(hedefId, k);
                    cout << "Kitap " << hedefId << " oncesine eklendi." << endl;
                }
                break;
            }
            case 4: {
                int id = sayiAl("Silinecek kitabin ID'si: ");
                if (kitabiSil(id)) {
                    cout << "Kitap silindi." << endl;
                } else {
                    cout << "Bu ID ile kitap bulunamadi." << endl;
                }
                break;
            }
            case 5:
                ileriListele();
                break;
            case 6:
                geriListele();
                break;
            case 7: {
                int esik = sayiAl("Sayfa esigi: ");
                katalogAnalizEt(esik);
                break;
            }
            case 8:
                duyuruListele();
                break;
            case 9: {
                string metin;
                cout << "Duyuru metni: ";
                getline(cin, metin);
                if (metin.empty()) {
                    cout << "Bos duyuru eklenemez." << endl;
                } else {
                    duyuruEkle(metin);
                    cout << "Duyuru eklendi." << endl;
                }
                break;
            }
            case 10:
                dosyayaYaz(dosyaAdi);
                dosyadanOku(dosyaAdi);
                break;
            case 0:
                cout << "Ana menuye donuluyor.." << endl;
                break;
            default:
                cout << "Gecersiz secim, lutfen 0-10 arasi bir sayi giriniz." << endl;
        }
    } while (secim != 0);
}
