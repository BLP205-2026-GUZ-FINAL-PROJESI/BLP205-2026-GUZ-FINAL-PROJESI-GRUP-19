#include "modul4.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <climits>
#include <limits>

using namespace std;

const int BIRIM_SAYISI = 6;

string birimAdlari[BIRIM_SAYISI];
int komsulukMatrisi[BIRIM_SAYISI][BIRIM_SAYISI];
static bool matrisHazir = false;

static void birimleriListele() {
    cout << "\n--- KAMPUS BIRIMLERI ---\n";
    for (int i = 0; i < BIRIM_SAYISI; i++) {
        cout << (i + 1) << ". " << birimAdlari[i] << endl;
    }
}

static bool tamSayiOku(const string& mesaj, int& deger) {
    cout << mesaj;
    if (!(cin >> deger)) {
        if (cin.eof()) {
            return false;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Hatali giris! Lutfen bir tam sayi giriniz." << endl;
        return false;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

void komsulukMatrisiOlustur() {
    birimAdlari[0] = "Merkez Kutuphane";
    birimAdlari[1] = "MYO Bilgisayar Laboratuvari";
    birimAdlari[2] = "Muhendislik Binasi";
    birimAdlari[3] = "Ogrenci Isleri";
    birimAdlari[4] = "Yemekhane ve Sosyal Alan";
    birimAdlari[5] = "Konferans Salonu";

    int baslangicMatrisi[BIRIM_SAYISI][BIRIM_SAYISI] = {
        {  0, 120, 200, 150,   0,   0},
        {120,   0,  90,   0, 250,   0},
        {200,  90,   0,   0,   0, 180},
        {150,   0,   0,   0, 100, 300},
        {  0, 250,   0, 100,   0, 110},
        {  0,   0, 180, 300, 110,   0}
    };

    for (int i = 0; i < BIRIM_SAYISI; i++) {
        for (int j = 0; j < BIRIM_SAYISI; j++) {
            komsulukMatrisi[i][j] = baslangicMatrisi[i][j];
        }
    }
    matrisHazir = true;
}

void matrisiYazdir() {
    if (!matrisHazir) {
        komsulukMatrisiOlustur();
    }

    birimleriListele();

    cout << "\n--- KOMSULUK MATRISI (Mesafeler metre, 0 = dogrudan yol yok) ---\n\n";

    cout << setw(6) << " ";
    for (int j = 0; j < BIRIM_SAYISI; j++) {
        cout << setw(6) << (j + 1);
    }
    cout << endl;

    cout << "      ------------------------------------\n";

    for (int i = 0; i < BIRIM_SAYISI; i++) {
        cout << setw(4) << (i + 1) << " |";
        for (int j = 0; j < BIRIM_SAYISI; j++) {
            cout << setw(6) << komsulukMatrisi[i][j];
        }
        cout << endl;
    }
    cout << endl;
}

void bfsGezinme(int baslangic) {
    if (!matrisHazir) {
        komsulukMatrisiOlustur();
    }

    if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
        cout << "Gecersiz baslangic birimi!" << endl;
        return;
    }

    bool ziyaretEdildi[BIRIM_SAYISI] = {false};
    int kuyruk[BIRIM_SAYISI];
    int bas = 0;
    int son = 0;

    ziyaretEdildi[baslangic] = true;
    kuyruk[son] = baslangic;
    son++;

    cout << "\n--- BFS Gezinme (" << birimAdlari[baslangic] << ") ---\n";

    bool ilkMi = true;
    while (bas < son) {
        int suanki = kuyruk[bas];
        bas++;

        if (!ilkMi) {
            cout << " -> ";
        }
        cout << birimAdlari[suanki];
        ilkMi = false;

        for (int i = 0; i < BIRIM_SAYISI; i++) {
            if (komsulukMatrisi[suanki][i] > 0 && !ziyaretEdildi[i]) {
                ziyaretEdildi[i] = true;
                kuyruk[son] = i;
                son++;
            }
        }
    }
    cout << endl << endl;
}

static void dfsYardimci(int dugum, bool ziyaretEdildi[], bool& ilkMi) {
    ziyaretEdildi[dugum] = true;

    if (!ilkMi) {
        cout << " -> ";
    }
    cout << birimAdlari[dugum];
    ilkMi = false;

    for (int i = 0; i < BIRIM_SAYISI; i++) {
        if (komsulukMatrisi[dugum][i] > 0 && !ziyaretEdildi[i]) {
            dfsYardimci(i, ziyaretEdildi, ilkMi);
        }
    }
}

void dfsGezinme(int baslangic) {
    if (!matrisHazir) {
        komsulukMatrisiOlustur();
    }

    if (baslangic < 0 || baslangic >= BIRIM_SAYISI) {
        cout << "Gecersiz baslangic birimi!" << endl;
        return;
    }

    bool ziyaretEdildi[BIRIM_SAYISI] = {false};
    bool ilkMi = true;

    cout << "\n--- DFS Gezinme (" << birimAdlari[baslangic] << ") ---\n";
    dfsYardimci(baslangic, ziyaretEdildi, ilkMi);
    cout << endl << endl;
}

void dijkstraEnKisaYol(int baslangic, int hedef) {
    if (!matrisHazir) {
        komsulukMatrisiOlustur();
    }

    if (baslangic < 0 || baslangic >= BIRIM_SAYISI || hedef < 0 || hedef >= BIRIM_SAYISI) {
        cout << "Gecersiz baslangic veya hedef birimi!" << endl;
        return;
    }

    int mesafe[BIRIM_SAYISI];
    int onceki[BIRIM_SAYISI];
    bool ziyaretEdildi[BIRIM_SAYISI];

    for (int i = 0; i < BIRIM_SAYISI; i++) {
        mesafe[i] = INT_MAX;
        onceki[i] = -1;
        ziyaretEdildi[i] = false;
    }

    mesafe[baslangic] = 0;

    for (int adim = 0; adim < BIRIM_SAYISI; adim++) {
        int enKucukDugum = -1;
        int enKucukMesafe = INT_MAX;

        // Ziyaret edilmemis dugumler arasindan en kisa mesafeli dugumu sec
        for (int i = 0; i < BIRIM_SAYISI; i++) {
            if (!ziyaretEdildi[i] && mesafe[i] < enKucukMesafe) {
                enKucukMesafe = mesafe[i];
                enKucukDugum = i;
            }
        }

        if (enKucukDugum == -1) {
            break;
        }

        ziyaretEdildi[enKucukDugum] = true;

        // Secilen dugumun komsularinin mesafelerini guncelle
        for (int komsu = 0; komsu < BIRIM_SAYISI; komsu++) {
            int kenarAgirligi = komsulukMatrisi[enKucukDugum][komsu];
            if (!ziyaretEdildi[komsu] && kenarAgirligi > 0 &&
                mesafe[enKucukDugum] != INT_MAX &&
                mesafe[enKucukDugum] + kenarAgirligi < mesafe[komsu]) {
                mesafe[komsu] = mesafe[enKucukDugum] + kenarAgirligi;
                onceki[komsu] = enKucukDugum;
            }
        }
    }

    cout << "\n--- DIJKSTRA EN KISA ROTA ---\n";
    cout << "Baslangic      : " << birimAdlari[baslangic] << endl;
    cout << "Hedef          : " << birimAdlari[hedef] << endl;

    if (mesafe[hedef] == INT_MAX) {
        cout << "Secilen iki birim arasinda ulasilabilir bir rota bulunamadi!" << endl << endl;
        return;
    }

    // onceki dizisini geriye dogru takip ederek rotayi cikar
    int rota[BIRIM_SAYISI];
    int rotaUzunlugu = 0;
    for (int dugum = hedef; dugum != -1; dugum = onceki[dugum]) {
        rota[rotaUzunlugu] = dugum;
        rotaUzunlugu++;
    }

    cout << "En Kisa Mesafe : " << mesafe[hedef] << " metre" << endl;
    cout << "Izlenen Rota   : ";
    for (int i = rotaUzunlugu - 1; i >= 0; i--) {
        cout << birimAdlari[rota[i]];
        if (i > 0) {
            cout << " -> ";
        }
    }
    cout << endl << endl;
}

void modul4Menu() {
    if (!matrisHazir) {
        komsulukMatrisiOlustur();
    }

    int secim = -1;
    while (secim != 0) {
        cout << "\n--- [MODUL 4: GRAF (GRAPH) VERI YAPISI & KAMPUS ROTA ANALIZI] ---\n";
        cout << "1. Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)\n";
        cout << "2. Graf BFS (Genislik Oncelikli Arama) Gezinmesi\n";
        cout << "3. Graf DFS (Derinlik Oncelikli Arama) Gezinmesi\n";
        cout << "4. Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)\n";
        cout << "0. Ana Menuye Don\n";

        if (!tamSayiOku("Alt Seciminiz: ", secim)) {
            if (cin.eof()) {
                break;
            }
            secim = -1;
            continue;
        }

        switch (secim) {
            case 1:
                matrisiYazdir();
                break;

            case 2: {
                birimleriListele();
                int baslangicNo = 0;
                if (!tamSayiOku("Baslangic bina numarasini giriniz (1-6): ", baslangicNo)) {
                    break;
                }
                if (baslangicNo < 1 || baslangicNo > BIRIM_SAYISI) {
                    cout << "Gecersiz bina numarasi! Lutfen 1-" << BIRIM_SAYISI
                         << " arasinda bir deger giriniz." << endl;
                    break;
                }
                bfsGezinme(baslangicNo - 1);
                break;
            }

            case 3: {
                birimleriListele();
                int baslangicNo = 0;
                if (!tamSayiOku("Baslangic bina numarasini giriniz (1-6): ", baslangicNo)) {
                    break;
                }
                if (baslangicNo < 1 || baslangicNo > BIRIM_SAYISI) {
                    cout << "Gecersiz bina numarasi! Lutfen 1-" << BIRIM_SAYISI
                         << " arasinda bir deger giriniz." << endl;
                    break;
                }
                dfsGezinme(baslangicNo - 1);
                break;
            }

            case 4: {
                birimleriListele();
                int baslangicNo = 0;
                int hedefNo = 0;
                if (!tamSayiOku("Baslangic bina numarasini giriniz (1-6): ", baslangicNo)) {
                    break;
                }
                if (baslangicNo < 1 || baslangicNo > BIRIM_SAYISI) {
                    cout << "Gecersiz baslangic bina numarasi! Lutfen 1-" << BIRIM_SAYISI
                         << " arasinda bir deger giriniz." << endl;
                    break;
                }
                if (!tamSayiOku("Hedef bina numarasini giriniz (1-6): ", hedefNo)) {
                    break;
                }
                if (hedefNo < 1 || hedefNo > BIRIM_SAYISI) {
                    cout << "Gecersiz hedef bina numarasi! Lutfen 1-" << BIRIM_SAYISI
                         << " arasinda bir deger giriniz." << endl;
                    break;
                }
                dijkstraEnKisaYol(baslangicNo - 1, hedefNo - 1);
                break;
            }

            case 0:
                cout << "Ana menuye donuluyor..." << endl;
                break;

            default:
                cout << "Gecersiz secim! Lutfen 0-4 arasinda bir secenek giriniz." << endl;
                break;
        }
    }
}