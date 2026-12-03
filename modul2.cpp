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

// Modul 2 alt menusu sonraki adimlarda doldurulacak
void modul2Menu() {
}
