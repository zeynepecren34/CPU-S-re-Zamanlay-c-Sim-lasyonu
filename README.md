# CPU Zamanlayıcı Simülasyonu (CPU Scheduler Simulation)

Bu proje, işletim sistemlerinde kullanılan temel CPU zamanlama (scheduling) algoritmalarını C programlama dili ile simüle eden ve performanslarını karşılaştıran bir konsol uygulamasıdır.

## Özellikler

Program, kullanıcıdan alınan süreç (process) verileri üzerinden aşağıdaki üç temel algoritmayı çalıştırır ve analiz eder:

* **FCFS (First-Come, First-Served):** Süreçleri geliş zamanına göre sıraya koyar ve kesintisiz olarak çalıştırır. Geliş zamanı eşit olan durumlarda süreç numarasına göre öncelik verir.
* **SJF (Shortest Job First - Kesintisiz):** O an sisteme ulaşmış ve bekleyen süreçler arasından CPU süresi (patlama zamanı) en kısa olanı seçerek çalıştırır.
* **Round Robin (RR):** Kullanıcı tarafından belirlenen zaman dilimi (quantum) kadar her sürece sırayla işlemci süresi tanır; süresi bitmeyen süreci durdurup sıradaki sürece geçer.

### Çıktı ve Analiz Metrikleri
Her algoritma için ayrı ayrı ve program sonunda karşılaştırmalı olarak şu veriler sunulur:
* **Gantt Şeması:** İşlemcinin hangi zaman aralıklarında hangi süreci çalıştırdığını veya ne zaman boşta (`BOS`) kaldığını gösteren zaman çizelgesi.
* **Süreç Tablosu:** Her bir sürecin geliş, CPU, bitiş, dönüş (turnaround) ve bekleme (waiting) süreleri.
* **Ortalama Değerler:** Algoritmanın ortalama bekleme ve ortalama dönüş süreleri.
* **Bağlam Değişimi (Context Switch):** İşlemcinin bir süreçten diğerine geçiş yapma sayısı.
* **Performans Karşılaştırması:** Üç algoritma arasından en düşük ortalama bekleme süresine sahip olan algoritmanın tespiti.

## Gereksinimler ve Kısıtlamalar

* Standart C kütüphanesi (`stdio.h`) dışında harici bir bağımlılık gerektirmez.
* Sistem aynı anda en fazla **20** süreci (`MAX = 20`) işleyebilir.
* Gantt şemasında maksimum **10.000** zaman bloğu (`MAX_BLOK = 10000`) tutulabilir.
* Süreç sayısı `1-20` arasında, geliş zamanları `0` veya pozitif, CPU süreleri ve zaman dilimi (quantum) ise `0`'dan büyük tam sayılar olmalıdır.



## Kullanım Örneği

Program çalıştırıldığında sırasıyla süreç sayısını, her sürecin geliş ve CPU sürelerini, son olarak da Round Robin için zaman dilimini (quantum) girmeniz istenir:

```text
CPU ZAMANLAYICI SIMULASYONU
Surec sayisini giriniz (1-20): 3
P1 gelis zamanini giriniz: 0
P1 CPU suresini giriniz: 5
P2 gelis zamanini giriniz: 1
P2 CPU suresini giriniz: 3
P3 gelis zamanini giriniz: 2
P3 CPU suresini giriniz: 8
Round Robin zaman dilimini giriniz: 2
```

## Geliştiriciler

* **Zeynep Ecren Aydoğan**
* **Elif Ece Yamen**
