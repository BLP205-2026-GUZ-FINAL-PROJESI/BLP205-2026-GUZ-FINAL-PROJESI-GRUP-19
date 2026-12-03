#include <iostream>
#include <iomanip>
#include "modul3.h"

using namespace std;

// Bagli listedeki kitaplari diziye aktarir.
int listedenDiziyeAktar(Kitap dizi[]) {
    KitapDugum* gecici = kitapBas;
    int n = 0;

    while (gecici != NULL && n < MAKS_KITAP) {
        dizi[n] = gecici->veri;
        n++;
        gecici = gecici->next;
    }

    return n;
}

// Dizideki tum kitap kayitlarini yazar.
void diziyiYazdir(Kitap dizi[], int n) {
    if (n <= 0) {
        cout << "Katalogda gosterilecek kitap yok." << endl;
        return;
    }

    cout << left
         << setw(6) << "Sira"
         << setw(8) << "ID"
         << setw(25) << "Kitap Adi"
         << setw(22) << "Yazar"
         << setw(8) << "Sayfa" << endl;
    cout << "---------------------------------------------------------------------" << endl;

    for (int i = 0; i < n; i++) {
        cout << left
             << setw(6) << (i + 1)
             << setw(8) << dizi[i].id
             << setw(25) << dizi[i].kitapAdi
             << setw(22) << dizi[i].yazarAdi
             << setw(8) << dizi[i].sayfaSayisi << endl;
    }
}

// Kitaplari sayfa sayisina gore kucukten buyuge Bubble Sort ile siralar.
void bubbleSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& takas) {
    karsilastirma = 0;
    takas = 0;

    for (int i = 0; i < n - 1; i++) {
        bool takasOldu = false;
        for (int j = 0; j < n - 1 - i; j++) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > dizi[j + 1].sayfaSayisi) {
                Kitap gecici = dizi[j];
                dizi[j] = dizi[j + 1];
                dizi[j + 1] = gecici;
                takas++;
                takasOldu = true;
            }
        }
        if (!takasOldu) {
            break;
        }
    }
}

// Kitaplari sayfa sayisina gore kucukten buyuge Insertion Sort ile siralar.
void insertionSortSayfa(Kitap dizi[], int n, int& karsilastirma, int& kaydirma) {
    karsilastirma = 0;
    kaydirma = 0;

    for (int i = 1; i < n; i++) {
        Kitap anahtar = dizi[i];
        int j = i - 1;

        while (j >= 0) {
            karsilastirma++;
            if (dizi[j].sayfaSayisi > anahtar.sayfaSayisi) {
                dizi[j + 1] = dizi[j];
                kaydirma++;
                j--;
            } else {
                break;
            }
        }
        dizi[j + 1] = anahtar;
    }
}

// Diziyi son eleman etrafinda boler ve son eleman yeni indisini dondururur.
int quickSortBolme(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas) {
    int pivot = dizi[sag].id;
    int i = sol - 1;

    for (int j = sol; j < sag; j++) {
        karsilastirma++;
        if (dizi[j].id <= pivot) {
            i++;
            if (i != j) {
                Kitap gecici = dizi[i];
                dizi[i] = dizi[j];
                dizi[j] = gecici;
                takas++;
            }
        }
    }

    if (i + 1 != sag) {
        Kitap gecici = dizi[i + 1];
        dizi[i + 1] = dizi[sag];
        dizi[sag] = gecici;
        takas++;
    }

    return i + 1;
}

// Kitaplari IDye gore kucukten buyuge Quick Sortla siralar.
void quickSortID(Kitap dizi[], int sol, int sag, int& karsilastirma, int& takas) {
    if (sol < sag) {
        int pivotIndis = quickSortBolme(dizi, sol, sag, karsilastirma, takas);
        quickSortID(dizi, sol, pivotIndis - 1, karsilastirma, takas);
        quickSortID(dizi, pivotIndis + 1, sag, karsilastirma, takas);
    }
}

// IDye gore sirali dizide ikili arama yapar sonucu bulursa indisini bulamazsa -1 dondurur.
int binarySearchID(Kitap dizi[], int n, int arananId, int& adimSayisi) {
    adimSayisi = 0;
    int sol = 0;
    int sag = n - 1;

    while (sol <= sag) {
        int orta = (sol + sag) / 2;
        adimSayisi++;

        if (dizi[orta].id == arananId) {
            return orta;
        } else if (arananId < dizi[orta].id) {
            sag = orta - 1;
        } else {
            sol = orta + 1;
        }
    }

    return -1;
}

// Kullanicidan tam sayi alir hatali giris yapilirsa tekrar ister.
int modul3SayiAl(string mesaj) {
    int sayi;
    while (true) {
        cout << mesaj;
        cin >> sayi;

        if (cin.eof()) {
            return 0;
        }
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Gecersiz giris! Lutfen bir tam sayi giriniz." << endl;
        } else {
            cin.ignore(10000, '\n');
            return sayi;
        }
    }
}

// Modul 3 alt menusunu gosterir ve secilen islemi calistirir.
void modul3Menu() {
    Kitap dizi[MAKS_KITAP];
    int secim;

    do {
        cout << endl;
        cout << "--- [MODUL 3: SIRALAMA VE ARAMA ALGORITMALARI] ---" << endl;
        cout << "1. Bubble Sort vs Insertion Sort (Sayfa Sayisina Gore Karsilastirma)" << endl;
        cout << "2. Quick Sort (ID'ye Gore) ve Binary Search (Ikili Arama)" << endl;
        cout << "0. Ana Menuye Don" << endl;
        secim = modul3SayiAl("Alt Seciminiz: ");

        switch (secim) {
            case 1: {
                int n = listedenDiziyeAktar(dizi);
                if (n == 0) {
                    cout << "Katalogda kitap yok." << endl;
                    break;
                }

                cout << endl << "--- Siralama Oncesi Katalog ---" << endl;
                diziyiYazdir(dizi, n);

                int bKarsilastirma = 0;
                int bTakas = 0;
                bubbleSortSayfa(dizi, n, bKarsilastirma, bTakas);

                cout << endl << "--- Bubble Sort Sonucu (Sayfa Sayisina Gore) ---" << endl;
                diziyiYazdir(dizi, n);
                cout << "Bubble Sort -> Karsilastirma: " << bKarsilastirma
                     << ", Takas: " << bTakas << endl;

                // Adil karsilastirma icin listeyi diziye yeniden aktariyoruz.
                n = listedenDiziyeAktar(dizi);
                int iKarsilastirma = 0;
                int iKaydirma = 0;
                insertionSortSayfa(dizi, n, iKarsilastirma, iKaydirma);

                cout << endl << "--- Insertion Sort Sonucu (Sayfa Sayisina Gore) ---" << endl;
                diziyiYazdir(dizi, n);
                cout << "Insertion Sort -> Karsilastirma: " << iKarsilastirma
                     << ", Kaydirma: " << iKaydirma << endl;

                cout << endl << "--- Karsilastirma Ozeti ---" << endl;
                cout << "Bubble Sort    : " << bKarsilastirma << " karsilastirma, "
                     << bTakas << " takas" << endl;
                cout << "Insertion Sort : " << iKarsilastirma << " karsilastirma, "
                     << iKaydirma << " kaydirma" << endl;
                break;
            }
            case 2: {
                int n = listedenDiziyeAktar(dizi);
                if (n == 0) {
                    cout << "Katalogda kitap yok." << endl;
                    break;
                }

                int qKarsilastirma = 0;
                int qTakas = 0;
                quickSortID(dizi, 0, n - 1, qKarsilastirma, qTakas);

                cout << endl << "--- Quick Sort Sonucu (ID'ye Gore) ---" << endl;
                diziyiYazdir(dizi, n);
                cout << "Quick Sort -> Karsilastirma: " << qKarsilastirma
                     << ", Takas: " << qTakas << endl;

                int arananId = modul3SayiAl("Aranacak Kitap ID: ");
                int adimSayisi = 0;
                int indeks = binarySearchID(dizi, n, arananId, adimSayisi);

                if (indeks != -1) {
                    cout << "Bulundu: ID=" << dizi[indeks].id
                         << " | " << dizi[indeks].kitapAdi
                         << " | " << dizi[indeks].yazarAdi
                         << " | " << dizi[indeks].sayfaSayisi << " sayfa"
                         << " (Adim sayisi: " << adimSayisi << ")" << endl;
                } else {
                    cout << "Bulunamadi: " << arananId
                         << " ID'li kitap katalogda yok. (Adim sayisi: " << adimSayisi << ")" << endl;
                }
                break;
            }
            case 0:
                cout << "Ana menuye donuluyor..." << endl;
                break;
            default:
                cout << "Gecersiz secim! Lutfen 0, 1 veya 2 giriniz." << endl;
                break;
        }
    } while (secim != 0);
}
