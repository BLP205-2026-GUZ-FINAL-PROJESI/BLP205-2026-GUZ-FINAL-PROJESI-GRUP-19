Test Senaryolari
Her modulun testlerini o modulun sorumlusu ekliyor. Testler programin menusu uzerinden yapildi.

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
