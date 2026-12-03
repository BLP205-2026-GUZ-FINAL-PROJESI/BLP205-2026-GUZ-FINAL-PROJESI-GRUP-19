# Gorev Dagilimi

**Proje:** Kampus Kutuphanesi ve Ogrenci Hizmetleri Otomasyonu
**Ders:** BLP 205 - Veri Yapilari (2026-2027 Guz Donemi)

| No | Ad Soyad | Ogrenci No | GitHub | Ana Sorumluluk |
| :-- | :-- | :-- | :-- | :-- |
| 1 | Yavuz Buğra Sorguç | 202507012024 | henwaffles | Modul 1 - Bagli Listeler ve Dosya Islemleri |
| 2 | Ahmet Baran Demir | 202507012068 | barw21 | Modul 2 - Yigin (Stack) ve Kuyruk (Queue) |
| 3 | Rızkullah Yasin Balkış | 202507012034 | yasinbalkis | Modul 3 - Siralama ve Arama Algoritmalari |
| 4 | Mert Tunç Pervane | 202507012049 | Odlizz | Modul 4 - Graf ve Kampus Rota Analizi |

## 1. Yavuz Buğra Sorguç - Modul 1

- **Dosyalar:** `ortak.h`, `modul1.h`, `modul1.cpp`, `main.cpp`
- **Yazdigi fonksiyonlar:** Cift yonlu bagli listede `kitabiBasaEkle`, `kitabiSonaEkle`, `kitabiArayaEkle`, `kitabiSil`, `ileriListele`, `geriListele`, `katalogAnalizEt`; dairesel listede `duyuruEkle`, `duyuruListele`; `dosyayaYaz`, `dosyadanOku`; `kitapListesiniTemizle`, `duyuruListesiniTemizle`, `modul1OrnekVeriYukle`, `modul1Menu`. Yardimcilar: `kitapYazdir`, `kitapBul`, `sayiAl`, `kitapBilgisiAl`. `main.cpp` icinde ana menu, `menuSecimiAl`, `tumBellegiTemizle`.
- **Test ettigi bolumler:** Bos liste, basa sona vearaya ekleme, ilk orta son dugum silme, ileri-geri listelemenin ters sirada ayni kayitlari gostermesi, dairesel listenin bir tur sonra durmasi, dosya yazma ve okuma, ayni ID ile kitap ekleme, harf ve gecersiz girisleri, cikista bellek sizintisi olmamasi.
- **Ortak calismalar:** `Kitap` yapisinin `ortak.h` icinde tanimlanmasi ve Modul 3 ile paylasimi; ana menu (`main.cpp`) ve modullerin birlestirilmesi, acilista ornek verilerin yuklenmesi, cikista tum bellegin temizlenmesi.

## 2. Ahmet Baran Demir - Modul 2

- **Dosyalar:** `modul2.h`, `modul2.cpp`
- **Yazdigi fonksiyonlar:** Bagli liste tabanli yiginda `stackPush`, `stackPop`, `stackPeek`, `stackListele`; bagli liste tabanli kuyrukta `queueEnqueue`, `queueDequeue`, `queueListele`; `yiginiTemizle`, `kuyruguTemizle`, `modul2OrnekVeriYukle`, `modul2Menu`. Yardimcilar: `modul2SayiAl`, `modul2MetinAl`.
- **Test ettigi bolumler:** Bos yiginda Peek/Pop ve bos kuyrukta Dequeue (program cokmeden mesaj veriyor), yiginda LIFO ve kuyrukta FIFO sirasinin korunmasi, kuyruk tamamen bosaldiktan sonra yeniden ekleme, kuyruk islemlerinin islem gecmisi yiginina kaydedilmesi, gecersiz menu secimi (`9`) ve harf girisi (`abc`), bos ogrenci numarasi/ad/kitap girisi, bosluk iceren ad ve kitap adlari, giris kapandiginda sonsuz donguye girmeme, temizleme sonrasi bellek sizintisi olmamasi.
- **Ortak calismalar:** `main.cpp` ile entegrasyon icin `modul2OrnekVeriYukle`, `modul2Menu`, `yiginiTemizle` ve `kuyruguTemizle` fonksiyonlarinin hazirlanmasi; ornek odunc taleplerinde Modul 1 katalogundaki kitaplarin kullanilmasi; `TEST_SENARYOLARI.md` dosyasina Modul 2 testlerinin eklenmesi.

## 3. Rızkullah Yasin Balkış - Modul 3

- **Dosyalar:** `modul3.h`, `modul3.cpp`
- **Yazdigi fonksiyonlar:** `listedenDiziyeAktar`, `diziyiYazdir`, `bubbleSortSayfa`, `insertionSortSayfa`, `quickSortBolme`, `quickSortID`, `binarySearchID`, `modul3SayiAl`, `modul3Menu` (karsilastirma, takas, kaydirma ve adim sayaclari ile).
- **Test ettigi bolumler:** Bubble Sort, Insertion Sort ve Quick Sort sonuclari ile sayaclarin dogrulugu; Binary Search'un bulunan (ID 103) ve bulunamayan (ID 999) kayitlarla denenmesi; bos katalog, gecersiz menu secimi (`5`) ve harf girisi (`abc`) kontrolleri.
- **Ortak calismalar:** Modul 1 katalog verisiyle entegrasyon, `TEST_SENARYOLARI.md` dosyasinin hazirlanmasi.

## 4. Mert Tunç Pervane - Modul 4

- **Dosyalar:** `modul4.h`, `modul4.cpp`
- **Yazdigi fonksiyonlar:** Kampus grafi icin `komsulukMatrisiOlustur`, `matrisiYazdir`, `bfsGezinme`, `dfsGezinme`, `dijkstraEnKisaYol`, `modul4Menu` ve yardimci fonksiyonlar (`birimleriListele`, `tamSayiOku`, `dfsYardimci`).
- **Test ettigi bolumler:** Komsuluk matrisi goruntuleme, farkli baslangic dugumleriyle BFS/DFS gezinme, Dijkstra en kisa yol ve rota sorgulari (cok adimli rota, ayni baslangic/hedef), gecersiz bina numarasi (1-6 disi), gecersiz menu secimi ve sayisal olmayan girisler.
- **Ortak calismalar:** Program ekran goruntuleri ve `README.md` dosyasinin derleme, kullanim ve menu ozeti bolumleri.
