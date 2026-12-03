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

// Modul 3 alt menusu (daha sonra doldurulcak).
void modul3Menu() {
    cout << "Modul 3 menusu hazirlaniyor." << endl;
}
