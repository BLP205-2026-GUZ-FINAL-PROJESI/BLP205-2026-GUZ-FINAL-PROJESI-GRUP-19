# Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu

BLP 205 - Veri Yapilari | Final Projesi | 2026-2027 Guz Donemi
Dogus Universitesi MYO - Bilgisayar Programciligi

Durum: Gelistirme Asamasinda

## Projenin Amaci

Bir kampus kutuphanesi icin kitap katalogunu, duyuru panosunu, odunc kitap bekleme sirasini,
islem gecmisini ve kampus birimleri arasindaki rota bilgilerini yoneten, menu tabanli bir
C++ konsol uygulamasi.

## Grup Uyeleri

| No | Ad Soyad | Ogrenci No | GitHub | Modul |
|----|----------|------------|--------|-------|
| 1 | Yavuz Buğra Sorguç | 202507012024 | henwaffles | Modul 1 - Bagli Listeler ve Dosya Islemleri |
| 2 | Ahmet Baran Demir | 202507012068 | barw21 | Modul 2 - Yigin (Stack) ve Kuyruk (Queue) |
| 3 | Rızkullah Yasin Balkış | 202507012034 | yasinbalkis | Modul 3 - Siralama ve Arama Algoritmalari |
| 4 | Mert Tunç Pervane | 202507012049 | Odlizz | Modul 4 - Graf ve Kampus Rota Analizi |

Ayrintili gorev dagilimi icin: [GOREV_DAGILIMI.md](GOREV_DAGILIMI.md)

## Kullanilan Veri Yapilari ve Moduller

- **Modul 1 (Bagli Listeler ve Dosya Islemleri):** Cift yonlu dogrusal bagli liste (kitap katalogu), tek yonlu dairesel bagli liste (duyuru panosu), metin dosyasina yazma/okuma.
- **Modul 2 (Yigin ve Kuyruk):** Bagli liste tabanli Stack (islem gecmisi - LIFO) ve Queue (odunc kitap bekleme sirasi - FIFO).
- **Modul 3 (Siralama ve Arama):** Dizi uzerinde Bubble Sort, Insertion Sort, Quick Sort ve Binary Search.
- **Modul 4 (Graf ve Kampus Rota Analizi):** 6 birimlik kampus grafi icin 2 boyutlu komsuluk matrisi, BFS (Genislik Oncelikli Arama), ozyinelemeli DFS (Derinlik Oncelikli Arama) ve Dijkstra en kisa yol algoritmasi.

## Derleme ve Calistirma

Program C++11 veya uzeri bir derleyici (`g++`) ile derlenebilir.

### Tum Proje (Entegrasyon Tamamlandiginda)

```bash
g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
```

Calistirma:

- **Windows (PowerShell / CMD):** `.\kutuphane.exe`
- **Linux / macOS:** `./kutuphane`

### Modul 4 Bagimsiz Test Derlemesi

Modul 4 tek basina test edilmek istendiginde `modul4Menu()` fonksiyonunu cagiran kisa bir test dosyasiyla derlenebilir:

```bash
g++ -std=c++11 -Wall -Wextra modul4.cpp test4.cpp -o test4
```

## Menu Ozeti

Program acildiginda kullaniciya ana menu sunulur ve secilen modulun alt menusune gecilir:

- `[1]` Modul 1 - Bagli Listeler ve Dosya Islemleri
- `[2]` Modul 2 - Yigin (Stack) ve Kuyruk (Queue)
- `[3]` Modul 3 - Siralama ve Arama Algoritmalari
- `[4]` Modul 4 - Graf ve Kampus Rota Analizi
  - `1.` Kampus Binalari Komsuluk Matrisini Goruntule (2B Dizi)
  - `2.` Graf BFS (Genislik Oncelikli Arama) Gezinmesi
  - `3.` Graf DFS (Derinlik Oncelikli Arama) Gezinmesi
  - `4.` Iki Kampus Binasi Arasi En Kisa Rota (Dijkstra Algoritmasi)
  - `0.` Ana Menuye Don
- `[0]` Bellegi Temizle ve Cikis

## Ornek Kullanim (Modul 4)

Kampus grafi, proje yonergesindeki 6 referans birimden olusur:
1. Merkez Kutuphane
2. MYO Bilgisayar Laboratuvari
3. Muhendislik Binasi
4. Ogrenci Isleri
5. Yemekhane ve Sosyal Alan
6. Konferans Salonu

Ornek Dijkstra sorgusu (`Baslangic: 1 - Merkez Kutuphane`, `Hedef: 6 - Konferans Salonu`):

```text
--- DIJKSTRA EN KISA ROTA ---
Baslangic      : Merkez Kutuphane
Hedef          : Konferans Salonu
En Kisa Mesafe : 360 metre
Izlenen Rota   : Merkez Kutuphane -> Ogrenci Isleri -> Yemekhane ve Sosyal Alan -> Konferans Salonu
```

## Ekran Goruntuleri

Ana menu:

![Ana menu](ekrangoruntuleri/ana_menu.png)

Modul 1 - Kitaplarin bastan sona listelenmesi:

![Modul 1](ekrangoruntuleri/modul1.png)

Modul 2 - Odunc kuyrugunun listelenmesi:

![Modul 2](ekrangoruntuleri/modul2.png)

Modul 3 - Quick Sort ve Binary Search:

![Modul 3](ekrangoruntuleri/modul3.png)

Modul 4 - Kampus grafi:

![Modul 4](ekrangoruntuleri/modul4.png)

Test senaryolari icin `TEST_SENARYOLARI.md` dosyasina bakabilirsiniz.

## Bilinen Sinirliliklar ve Notlar

- Tum C++ kod tanimlayicilari, yorumlar ve konsol ciktilari yonerge geregi yalnizca ASCII karakterler kullanir.
- Modul 4'te kullanici arayuzu bina numaralarini `1-6` araliginda alir ve fonksiyonlara `0-5` indeks olarak iletir; aralik disi veya sayisal olmayan girislerde uyari verilir.
