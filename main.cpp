#include <iostream>
#include <string>
#include "modul1.h"
//#include "modul2.h"   // Modul 2 eklenince acilacak
#include "modul3.h"
#include "modul4.h"

using namespace std;

// Ana menu icin kullanicidan sayi alir, gecersiz giriste tekrar sorar.
// Giris tamamen kapanirsa 0 dondurur program kapanir
static int menuSecimiAl() {
    int secim;
    while (true) {
        cout << "Seciminiz: ";
        cin >> secim;
        if (cin.eof()) {
            return 0;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris, lutfen bir sayi giriniz." << endl;
        } else {
            cin.ignore(10000, '\n');
            return secim;
        }
    }
}

// Ana menu
static void anaMenuyuYazdir() {
    cout << endl;
    cout << "=================================================================" << endl;
    cout << " DOGUS UNIVERSITESI MYO - BLP 205 VERI YAPILARI FINAL PROJESI" << endl;
    cout << " KAMPUS KUTUPHANE VE OGRENCI HIZMETLERI OTOMASYONU (C++)" << endl;
    cout << "=================================================================" << endl;
    cout << "[1] MODUL 1: Bagli Listeler (Cift Yonlu & Dairesel) ve Dosya" << endl;
    cout << "[2] MODUL 2: Yigin (Stack - Undo) ve Kuyruk (Queue - Sira)" << endl;
    cout << "[3] MODUL 3: Siralama ve Arama Algoritmalari" << endl;
    cout << "[4] MODUL 4: Graf (Matris, BFS, DFS, En Kisa Yol)" << endl;
    cout << "[0] Bellegi Temizle (delete) ve Cikis" << endl;
    cout << "-----------------------------------------------------------------" << endl;
}

// Programdan cikarken tum dibnamik bellek alanlarini temizler.
static void tumBellegiTemizle() {
    kitapListesiniTemizle();
    duyuruListesiniTemizle();
    // yiginiTemizle();     
    // kuyruguTemizle();  
    cout << "Tum dinamik bellek temizlendi." << endl;
}

int main() {
    // Program acilirken her modul icin ornek veriler yukler
    modul1OrnekVeriYukle();
    // modul2OrnekVeriYukle();
    komsulukMatrisiOlustur();
    cout << "[OK] Ornek veriler bellege yuklendi." << endl;

    int secim;
    do {
        anaMenuyuYazdir();
        secim = menuSecimiAl();

        switch (secim) {
            case 1:
                modul1Menu();
                break;
            case 2:
                // modul2Menu();    
                cout << "Modul 2 henuz eklenmedi." << endl;
                break;
            case 3:
                modul3Menu();
                break;
            case 4:
                modul4Menu();
                break;
            case 0:
                tumBellegiTemizle();
                cout << "Programdan cikiliyor..." << endl;
                break;
            default:
                cout << "Gecersiz secim, lutfen 0-4 arasi bir sayi giriniz." << endl;
        }
    } while (secim != 0);

    return 0;
}
