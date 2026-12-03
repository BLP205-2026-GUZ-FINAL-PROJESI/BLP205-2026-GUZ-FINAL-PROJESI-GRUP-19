# Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu

BLP 205 - Veri Yapilari | Final Projesi | 2026-2027 Guz Donemi
Dogus Universitesi MYO - Bilgisayar Programciligi

Durum: Tamamlandi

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

Proje klasorunde su komutla derlenir:

```bash
g++ -std=c++11 main.cpp modul1.cpp modul2.cpp modul3.cpp modul4.cpp -o kutuphane
```

Calistirma:

- **Windows (PowerShell / CMD):** `.\kutuphane.exe`
- **Linux / macOS:** `./kutuphane`

Program acilirken ornek kitaplar, duyurular, odunc talepleri ve kampus grafi bellege yuklenir. Ana menuden `0` ile cikildiginda tum dinamik bellek temizlenir.

## Menu Ozeti

Program acildiginda kullaniciya ana menu sunulur ve secilen modulun alt menusune gecilir:

| Ana menu | Alt menu secenekleri |
|---|---|
| `[1]` Modul 1 | Basa ekle, sona ekle, hedef ID oncesine ekle, IDyle sil, bastan sona listele (next), sondan basa listele (prev), katalog analizi, duyurulari goruntule, duyuru ekle, dosyaya yaz ve dosyadan oku |
| `[2]` Modul 2 | Kuyruga ogrenci ekle (Enqueue), siradakine kitap ver (Dequeue), kuyrugu listele (FIFO), islem gecmisini goruntule (LIFO), son islemi gor (Peek), son islemi geri al (Pop) |
| `[3]` Modul 3 | Bubble Sort ve Insertion Sort karsilastirmasi (sayfa sayisina gore), Quick Sort (ID'ye gore) ve Binary Search |
| `[4]` Modul 4 | Komsuluk matrisi, BFS gezinme, DFS gezinme, Dijkstra en kisa rota |
| `[0]` | Bellegi temizle ve cikis |

Her alt menude `0` ile ana menuye donulur.

## Ornek Kullanim

Asagidaki ciktilar programin acilista yukledigi ornek verilerle alindi.

**Modul 1 - Katalog analizi** (menu 7, sayfa esigi 400):

```text
Toplam kitap sayisi   : 5
Toplam sayfa sayisi   : 1920
Ortalama sayfa sayisi : 384
En az sayfa sayisi    : 103 | Kurk Mantolu Madonna | Sabahattin Ali | 160 sayfa
En cok sayfa sayisi   : 104 | Nutuk | Mustafa Kemal Ataturk | 600 sayfa

400 sayfadan fazla olan kitaplar:
101 | Sefiller | Victor Hugo | 450 sayfa
104 | Nutuk | Mustafa Kemal Ataturk | 600 sayfa
105 | Suc ve Ceza | Fyodor Dostoyevski | 520 sayfa
```

**Modul 2 - Kitap verme ve islem gecmisi** (menu 2, sonra menu 4):

```text
Ali Yilmaz (202507012101) ogrencisine 'Sefiller' kitabi verildi.

--- Islem Gecmisi (en yeni en ustte) ---
1. Kitap verildi: 202507012101 - Sefiller
2. Siraya eklendi: 202507012103 - Mehmet Demir
3. Siraya eklendi: 202507012102 - Ayse Kaya
```

**Modul 3 - Siralama karsilastirmasi ve arama** (menu 1, sonra menu 2 ile ID 999 arama):

```text
--- Karsilastirma Ozeti ---
Bubble Sort    : 9 karsilastirma, 4 takas
Insertion Sort : 6 karsilastirma, 4 kaydirma

Bulunamadi: 999 ID'li kitap katalogda yok. (Adim sayisi: 3)
```

**Modul 4 - Dijkstra en kisa rota**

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

Modul 4 - DFS gezinme:

![Modul 4](ekrangoruntuleri/modul4.png)

Test senaryolari icin `TEST_SENARYOLARI.md` dosyasina bakabilirsiniz.

## Bilinen Sinirliliklar ve Notlar

- Tum C++ kod tanimlayicilari, yorumlar,konsol ciktilari yonerge geregi yalnizca ASCII karakterler kullanir.
- Modul 4'te kullanici arayuzu bina numaralarini `1-6` araliginda alir ve fonksiyonlara `0-5` indeks olarak iletir; aralik disi veya sayisal olmayan girislerde uyari verilir.
