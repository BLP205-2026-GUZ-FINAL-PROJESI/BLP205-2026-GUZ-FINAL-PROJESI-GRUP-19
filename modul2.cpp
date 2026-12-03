#include <iostream>
#include <string>
#include "modul2.h"

using namespace std;

// Baslangicta yigin ve kuyruk bos hicbir dugumu gostermiyorlar
IslemDugum* yiginUst = NULL;
OgrenciDugum* kuyrukBas = NULL;
OgrenciDugum* kuyrukSon = NULL;

// Yeni islemi yiginin en ustune koyar
void stackPush(string aciklama) {
    IslemDugum* yeni = new IslemDugum;
    yeni->aciklama = aciklama;
    yeni->next = yiginUst;   // yeni dugum eski ustun uzerine oturur
    yiginUst = yeni;         // artik en ustte yeni dugum var
}

// En ustteki islemi gosterir, yigini degistirmez
void stackPeek() {
    if (yiginUst == NULL) {
        cout << "Islem gecmisi bos, gosterilecek islem yok." << endl;
        return;
    }
    cout << "En son yapilan islem: " << yiginUst->aciklama << endl;
}

// En ustteki islemi yigindan cikarir ve siler
bool stackPop() {
    if (yiginUst == NULL) {
        cout << "Islem gecmisi bos, geri alinacak islem yok." << endl;
        return false;
    }
    IslemDugum* silinecek = yiginUst;   // ustu kaybetmemek icin gecici pointer
    yiginUst = yiginUst->next;          // once ustu bir alta kaydir
    cout << "Geri alinan islem: " << silinecek->aciklama << endl;
    delete silinecek;                   // sonra eski ustu sil
    return true;
}

// Yigini en ustten alta dogru yazdirir (en son yapilan islem ilk gorunur)
void stackListele() {
    if (yiginUst == NULL) {
        cout << "Islem gecmisi bos." << endl;
        return;
    }
    cout << "--- Islem Gecmisi (en yeni en ustte) ---" << endl;
    IslemDugum* gezici = yiginUst;
    int sira = 1;
    while (gezici != NULL) {
        cout << sira << ". " << gezici->aciklama << endl;
        gezici = gezici->next;
        sira++;
    }
}

// Yeni ogrenciyi kuyrugun sonuna ekler
void queueEnqueue(OgrenciTalep talep) {
    OgrenciDugum* yeni = new OgrenciDugum;
    yeni->veri = talep;
    yeni->next = NULL;   // sona eklenecegi icin arkasinda kimse yok

    if (kuyrukSon == NULL) {
        // kuyruk bossa ilk ogrenci hem bas hem son olur
        kuyrukBas = yeni;
        kuyrukSon = yeni;
    } else {
        kuyrukSon->next = yeni;   // eski sondaki ogrenci yeniyi gosterir
        kuyrukSon = yeni;         // artik en sonda yeni ogrenci var
    }

    stackPush("Siraya eklendi: " + talep.ogrenciNo + " - " + talep.adSoyad);
}

// Siradaki ilk ogrenciye kitabi verir ve onu kuyruktan cikarir
bool queueDequeue() {
    if (kuyrukBas == NULL) {
        cout << "Kuyruk bos, kitap verilecek ogrenci yok." << endl;
        return false;
    }
    OgrenciDugum* cikan = kuyrukBas;   // bastaki ogrenciyi kaybetmemek icin tut
    kuyrukBas = kuyrukBas->next;       // sira bir sonraki ogrenciye gecer

    if (kuyrukBas == NULL) {
        kuyrukSon = NULL;   // son ogrenci de ciktiysa kuyruk tamamen bos
    }

    cout << cikan->veri.adSoyad << " (" << cikan->veri.ogrenciNo << ") ogrencisine '"
         << cikan->veri.kitapAdi << "' kitabi verildi." << endl;
    stackPush("Kitap verildi: " + cikan->veri.ogrenciNo + " - " + cikan->veri.kitapAdi);

    delete cikan;
    return true;
}

// Kuyrugu bastan sona yazdirir (ilk gelen ilk gorunur)
void queueListele() {
    if (kuyrukBas == NULL) {
        cout << "Bekleyen ogrenci yok, kuyruk bos." << endl;
        return;
    }
    cout << "--- Odunc Kitap Bekleyen Ogrenciler ---" << endl;
    OgrenciDugum* gezici = kuyrukBas;
    int sira = 1;
    while (gezici != NULL) {
        cout << sira << ". sirada: " << gezici->veri.ogrenciNo << " - "
             << gezici->veri.adSoyad << " - Kitap: " << gezici->veri.kitapAdi << endl;
        gezici = gezici->next;
        sira++;
    }
}

// Yigindaki tum dugumleri siler (program kapanirken)
void yiginiTemizle() {
    while (yiginUst != NULL) {
        IslemDugum* sonraki = yiginUst->next;   // silmeden once alttakini kaydet
        delete yiginUst;
        yiginUst = sonraki;
    }
    // dongu bitince yiginUst zaten NULL
}

// Kuyruktaki tum dugumleri siler (program kapanirken)
void kuyruguTemizle() {
    while (kuyrukBas != NULL) {
        OgrenciDugum* sonraki = kuyrukBas->next;   // silmeden once arkadakini kaydet
        delete kuyrukBas;
        kuyrukBas = sonraki;
    }
    kuyrukSon = NULL;
}

// Program acilisinda kuyruga ve yigina ornek veriler ekler
void modul2OrnekVeriYukle() {
    OgrenciTalep t1 = {"202507012101", "Ali Yilmaz", "Sefiller"};
    OgrenciTalep t2 = {"202507012102", "Ayse Kaya", "Simyaci"};
    OgrenciTalep t3 = {"202507012103", "Mehmet Demir", "Nutuk"};
    queueEnqueue(t1);
    queueEnqueue(t2);
    queueEnqueue(t3);
}

// Kullanicidan sayi alir, harf girilirse tekrar sorar
int modul2SayiAl(string mesaj) {
    int sayi;
    while (true) {
        cout << mesaj;
        cin >> sayi;
        if (cin.eof()) {
            return 0;   // giris kapandiysa menuden cik, sonsuz donguye girme
        }
        if (cin.fail()) {
            cout << "Gecersiz giris, lutfen sayi giriniz." << endl;
            cin.clear();               // hata durumunu sifirla
            cin.ignore(10000, '\n');   // hatali yaziyi satirdan at
        } else {
            cin.ignore(10000, '\n');   // sayidan sonra kalan Enter'i temizle
            return sayi;
        }
    }
}

// Kullanicidan bosluk iceren bir metin alir, bos birakilirsa tekrar sorar
string modul2MetinAl(string mesaj) {
    string metin;
    while (true) {
        cout << mesaj;
        if (!getline(cin, metin)) {
            return "";   // giris kapandiysa
        }
        if (metin != "") {
            return metin;
        }
        cout << "Bu alan bos birakilamaz." << endl;
    }
}

// Modul 2 alt menusu, 0 secilince ana menuye doner
void modul2Menu() {
    int secim;
    do {
        cout << endl;
        cout << "--- [MODUL 2: YIGIN (STACK) & KUYRUK (QUEUE)] ---" << endl;
        cout << "1. Odunc Sirasina Ogrenci Ekle (Queue - Enqueue)" << endl;
        cout << "2. Siradaki Ogrenciye Kitap Ver ve Cikar (Queue - Dequeue)" << endl;
        cout << "3. Bekleyen Ogrenci Kuyrugunu Listele (FIFO)" << endl;
        cout << "4. Islem Gecmisi Yiginini Goruntule (Stack - LIFO)" << endl;
        cout << "5. En Son Yapilan Islemi Gor (Stack - Peek/Top)" << endl;
        cout << "6. Son Islemi Geri Al / Yigindan Cikar (Stack - Pop/Undo)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = modul2SayiAl("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                OgrenciTalep talep;
                talep.ogrenciNo = modul2MetinAl("Ogrenci numarasi: ");
                talep.adSoyad = modul2MetinAl("Ad Soyad: ");
                talep.kitapAdi = modul2MetinAl("Talep edilen kitap: ");
                if (cin.eof()) {
                    secim = 0;   // giris kapandiysa yarim kaydi ekleme
                    break;
                }
                queueEnqueue(talep);
                cout << "Ogrenci " << talep.ogrenciNo << " siraya eklendi." << endl;
                break;
            }
            case 2:
                queueDequeue();
                break;
            case 3:
                queueListele();
                break;
            case 4:
                stackListele();
                break;
            case 5:
                stackPeek();
                break;
            case 6:
                stackPop();
                break;
            case 0:
                cout << "Ana menuye donuluyor..." << endl;
                break;
            default:
                cout << "Gecersiz secim, lutfen 0-6 arasi bir sayi giriniz." << endl;
        }
    } while (secim != 0);
}
