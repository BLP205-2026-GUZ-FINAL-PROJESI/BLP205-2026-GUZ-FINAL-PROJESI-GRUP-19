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
