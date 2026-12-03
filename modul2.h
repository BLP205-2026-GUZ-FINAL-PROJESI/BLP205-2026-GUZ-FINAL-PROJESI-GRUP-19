#ifndef MODUL2_H
#define MODUL2_H

#include <string>
using namespace std;

// Yigin dugumu: bir islem aciklamasi tutar
struct IslemDugum {
    string aciklama;
    IslemDugum* next;
};

// Kuyruktaki bir ogrencinin talep bilgisi
struct OgrenciTalep {
    string ogrenciNo;   // 12 haneli numara int'e sigmaz, bu yuzden string
    string adSoyad;
    string kitapAdi;
};

// Kuyruk dugumu
struct OgrenciDugum {
    OgrenciTalep veri;
    OgrenciDugum* next;
};

extern IslemDugum* yiginUst;      // yiginin en ustu
extern OgrenciDugum* kuyrukBas;   // kuyrugun basi (ilk cikacak)
extern OgrenciDugum* kuyrukSon;   // kuyrugun sonu (son giren)

void stackPush(string aciklama);
bool stackPop();
void stackPeek();
void stackListele();

void queueEnqueue(OgrenciTalep talep);
bool queueDequeue();
void queueListele();

void yiginiTemizle();
void kuyruguTemizle();
void modul2OrnekVeriYukle();
void modul2Menu();

#endif
