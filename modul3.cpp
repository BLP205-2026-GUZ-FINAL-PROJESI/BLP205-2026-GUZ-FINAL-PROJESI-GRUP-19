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

// Modul 3 alt menusu (daha sonra doldurulcak).
void modul3Menu() {
    cout << "Modul 3 menusu hazirlaniyor." << endl;
}
