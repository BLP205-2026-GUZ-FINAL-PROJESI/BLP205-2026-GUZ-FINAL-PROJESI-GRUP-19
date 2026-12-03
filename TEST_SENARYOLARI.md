Test Senaryolari
Her modulun testlerini o modulun sorumlusu ekliyor. Testler programin menusu uzerinden yapildi.

Modul 1 - Bagli Listeler ve Dosya Islemleri
Test verisi: acilista yuklenen ornek katalog (101-105) ve 3 duyuru. Bos liste testleri ornek veri yuklenmeden yapildi.

| Test | Girdi | Beklenen sonuc | Gerceklesen sonuc |
|---|---|---|---|
| Bos liste | Veri yokken ileri/geri listele, analiz, duyurular | Hata vermeden mesaj | "Katalogda kitap yok.", "analiz yapilamadi", "Duyuru panosu bos." |
| Basa ekleme | Menu 1, ID 106 | kitabi listenin basina eklemesi| "Kitap basa eklendi", ileri listede ilk sirada |
| Ayni ID | Menu 2, ID 101 | eklenmemesi | "Bu ID ile kayitli bir kitap zaten var." |
| Sona ekleme | Menu 2, ID 107 | kitabi listenin sonuna eklemesi | "Kitap sona eklendi" |
| Araya ekleme | Menu 3, hedef 103, ID 108 | 108 in 103 un onune eklenmesi | "Kitap 103 oncesine eklendi", sira dogru |
| Araya ekleme - olmayan hedef | Menu 3, hedef 999 | boyle bi hedef bulamamasi | "Hedef kitap bulunamadi." |
| Ilk / orta / son dugum silme | Menu 4: 106, 108, 107 | 3 dugum de silinmeli | Ucu de silindi, liste tekrar 101-105 oldu |
| Olmayan ID silme | Menu 4, 999 | boyle bir id yok demesi lazim | "Bu ID ile kitap bulunamadi." |
| Ileri ve geri listeleme | Menu 5 ve 6 | ayni kitaplar ters sirada olmali | 101->105 ve 105->101, ayni 5 kitap |
| Katalog analizi | Menu 7, esik 400 | 5 kitap, 1920 sayfa, ortalama 384, minimu m 103, maksimm 104 | Hepsi dogru. Esigi asan: 101, 104, 105 |
| Dairesel liste | Menu 9 ile duyuru ekle, menu 8 | sadece bir tur gecip durmali | 4 duyuru yazdi ve ilk duyuruya donup durdu sonsuz dongu olmadi |
| Dosya yaz / oku | Menu 10 | yazilan kayitlari geri okunmali | "5 kitap katalog.txt dosyasina yazildi", 5 kayit geri okundu |
| Gecersiz secim | 55 | gecersiz secim yazmasi lazim | "Gecersiz secim, lutfen 0-10 arasi..." |
| Harf girisi | abc | cokmemesi  lazim gecersiz giris yazmasi lazim| "Gecersiz giris" yazip tekrar sordu |
| Bellek | Programdan 0 ile cikis | sizinti olmamasi lazim | macOS leaks araci: 0 leaks |

Modul 2 - Yigin (Stack) ve Kuyruk (Queue)
Test verisi: acilista kuyruga yuklenen 3 ornek ogrenci (Ali Yilmaz - Sefiller, Ayse Kaya - Simyaci,
Mehmet Demir - Nutuk). Bos yigin ve bos kuyruk testleri ornek veri yuklenmeden yapildi.

| Test | Girdi | Beklenen sonuc | Gerceklesen sonuc |
|---|---|---|---|
| Bos kuyruk | Veri yokken menu 2 ve 3 | Cokmeden mesaj vermeli | "Kuyruk bos, kitap verilecek ogrenci yok.", "Bekleyen ogrenci yok, kuyruk bos." |
| Bos yigin | Veri yokken menu 4, 5 ve 6 | Cokmeden mesaj vermeli | "Islem gecmisi bos.", "gosterilecek islem yok", "geri alinacak islem yok" |
| Enqueue | Menu 1, 202507012068, Ahmet Baran Demir, Kurk Mantolu Madonna | Kuyrugun sonuna eklenmeli | "siraya eklendi", listede 4. sirada |
| Bos alan | Menu 1, ogrenci numarasi bos | Kabul etmemeli, tekrar sormali | "Bu alan bos birakilamaz." yazip tekrar sordu |
| Bosluklu giris | Ad ve kitap adi bosluklu | Tam kaydedilmeli | "Ahmet Baran Demir", "Kurk Mantolu Madonna" eksiksiz kaydedildi |
| FIFO sirasi | Menu 2 dort kez | Ilk gelen ilk cikmali | Ali, Ayse, Mehmet, Ahmet sirasiyla kitap aldi |
| Kuyruk bosaldiktan sonra | Menu 2 (bos), sonra menu 1 ile ekleme | Cokmemeli, yeni ogrenci 1. sirada | "Kuyruk bos..." sonra ekleme calisti, 1. sirada gorundu |
| Islem gecmisi (LIFO) | Menu 4 | En son islem en ustte | Son eklenen ogrenci 1. sirada, ilk eklenen en altta |
| Peek | Menu 5 | En ustteki islemi gostermeli, silmemeli | "En son yapilan islem: Kitap verildi: 202507012101 - Sefiller" |
| Pop | Menu 6 | En ustteki islem cikmali | "Geri alinan islem: Kitap verildi: ... Sefiller", menu 4'te artik yok |
| Gecersiz secim | 7 | Hata mesaji | "Gecersiz secim, lutfen 0-6 arasi bir sayi giriniz." |
| Harf girisi | x | Cokmemeli, tekrar sormali | "Gecersiz giris, lutfen sayi giriniz." yazip tekrar sordu |
| Bellek | Ekleme, cikarma, pop sonrasi 0 ile cikis | Sizinti olmamali | macOS leaks araci: 0 leaks |

Modul 3 - Siralama ve Arama
Test verisi: Modul 1'in ornek katalogu (ID 101-105) ve listenin basina eklenen bir test kitabi
(ID 110, "Test Kitabi", 300 sayfa). Ornek katalogdaki IDler zaten sirali oldugu icin 110u basa ekledik,
yoksa Quick Sort hicbir sey yapmamis gibi gorunuyordu.

Siralama oncesi liste: 110 (300), 101 (450), 102 (190), 103 (160), 104 (600), 105 (520)

| Test | Girdi | Beklenen sonuc | Gerceklesen sonuc |
|---|---|---|---|
| Bubble Sort | Menu 1 | Sayfaya gore: 103, 102, 110, 101, 105, 104 | Dogru siraladi. 14 karsilastirma, 6 takas |
| Insertion Sort | Menu 1 | Bubble ile ayni sira | Ayni sira. 9 karsilastirma, 6 kaydirma |
| Quick Sort | Menu 2 | ID'ye gore: 101, 102, 103, 104, 105, 110 | Dogru siraladi. 11 karsilastirma, 5 takas |
| Binary Search - var olan ID | 103 | Bulundu + adim sayisi | Bulundu, 1 adimda (103 tam ortada kaldi) |
| Binary Search - olmayan ID | 999 | Bulunamadi + adim sayisi | "Bulunamadi", 3 adim |
| Bos katalog | Kitap yokken menu 1 ve 2 | Hata vermeden mesaj | Ikisinde de "Katalogda kitap yok." yazdi |
| Gecersiz secim | 5 | Hata mesaji | "Gecersiz secim! Lutfen 0, 1 veya 2 giriniz." |
| Harf girisi | abc | Program cokmemeli | "Gecersiz giris!" yazip tekrar sordu |

Modul 4 - Graf ve Kampus Rota Analizi
Test verisi: programda hazir olan 6 binalik kampus grafi. 1 Merkez Kutuphane, 2 MYO Bilgisayar Lab,
3 Muhendislik, 4 Ogrenci Isleri, 5 Yemekhane, 6 Konferans Salonu.

| Test | Girdi | Beklenen sonuc | Gerceklesen sonuc |
|---|---|---|---|
| Komsuluk matrisi | Menu 1 | 6x6 tablo cikmali yol yoksa 0 yazmali | tablo dogru cikti, 1-2 arasi 120, 1-5 arasi 0 |
| BFS | Menu 2, baslangic 1 | once 1 in komsularinig gezmesi sonra digerlerini gezmesi | 1 -> 2 -> 3 -> 4 -> 5 -> 6 |
| DFS | Menu 3, baslangic 1 | bir yoldan sonuna kadar gidip geri donmesi | 1 -> 2 -> 3 -> 6 -> 4 -> 5 |
| DFS baska baslangic | Menu 3, baslangic 2 | sira farkli olmali | 2 -> 1 -> 3 -> 6 -> 4 -> 5 |
| Dijkstra uzun yol | Menu 4, 1 den 6 ya | en kisa 360m bulmasi lazim | 360 metre, 1 -> 4 -> 5 -> 6. 1-4-6 dan gitse 450 m oluyor |
| Dijkstra direkt yol | Menu 4, 2 den 5 e | 250m direkt gitmeli | 250 metre, 2 -> 5 |
| Dijkstra ara durak | Menu 4, 2 den 6 ya | 3 ten gecip 270m olmali | 270 metre, 2 -> 3 -> 6 |
| Ayni bina | Menu 4, 3 ten 3 e | 0 metre cikti olmasi | 0 metre, rota sadece Muhendislik Binasi |
| Olmayan bina | 7 ve 0 | uyari vermesi lazim | "Gecersiz bina numarasi!" yazdi alt menuye geri dondu |
| Bina yerine harf | abc | cokmemesi lazim | "Hatali giris! Lutfen bir tam sayi giriniz." |
| Gecersiz secim | 9 | gecersiz secim yazmasi | "Gecersiz secim! Lutfen 0-4 arasinda..." |
| Harf girisi | xyz | cokmeden tekrar sormasi | "Hatali giris!" yazip tekrar sordu |
| Bellek | hepsini deneyip 0 ile cikis | sizinti olmamasi lazim | macOS leaks araci: 0 leaks |
