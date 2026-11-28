//
//  main.c
//  MyTool
//
//  
//

#include <stdio.h>


#define MAX 20 // sistemin aynı anda en fazla 20 süreci işleyebileceğini belirtir.
#define MAX_BLOK 10000 //Gantt şemasında oluşabilecek zaman dilimi (blok) sayısının üst sınırıdır.

/* Yazan: Zeynep Ecren Aydoğan
   Gantt semasina blok ekler ve baglam degisimini hesaplar. */
void blokEkle(int surecIndeksi, int baslangicZamani, int bitisZamani,
              int ganttSurecleri[], int ganttBaslangiclari[],
              int ganttBitisleri[], int *blokSayisi,
              int *baglamDegisimiSayisi, int *oncekiSurecIndeksi)
{
    if (surecIndeksi != -1) //Bağlam değişimi hesabı:Süreç boşta değil
    {
        if (*oncekiSurecIndeksi != -1 &&
            *oncekiSurecIndeksi != surecIndeksi)
            (*baglamDegisimiSayisi)++; // Süreç bir önceki süreçten farklıysa cpu başka bir sürece geçmiş demektir. bu durumda değişim süreci 1 artırır.
        *oncekiSurecIndeksi = surecIndeksi;
    }

    if (*blokSayisi > 0 &&
        ganttSurecleri[*blokSayisi - 1] == surecIndeksi &&
        ganttBitisleri[*blokSayisi - 1] == baslangicZamani)
    {
        ganttBitisleri[*blokSayisi - 1] = bitisZamani; //Aynı süreç kesintisiz olarak arka arkaya çalışmaya devam ediyorsa yeni bir kutucuk açmak yerine mevcut son bloğun bitiş zamanını (gsOn) günceller.
    }
        else if (*blokSayisi < MAX_BLOK)
    {
        ganttSurecleri[*blokSayisi] = surecIndeksi;
        ganttBaslangiclari[*blokSayisi] = baslangicZamani;
        ganttBitisleri[*blokSayisi] = bitisZamani;
        (*blokSayisi)++; //Aksi halde yeni bir Gantt bloğu ekler.
    
    }
}

/* Yazan: Elif Ece Yamen
   Gantt semasini ekrana yazdirir. */
void ganttYazdir(int ganttSurecleri[], int ganttBaslangiclari[],
                 int ganttBitisleri[], int blokSayisi)
//Bellekte biriktirilen Gantt şeması verilerini kullanıcının okuyabileceği görsel bir zaman çizelgesi formatında ekrana basar.

{
    int donguSayaci;
    
    printf("\nGANTT SEMASI:\n");
    
    for (donguSayaci = 0; donguSayaci < blokSayisi; donguSayaci++)
    {
        if (ganttSurecleri[donguSayaci] == -1) //CPU'nun o aralıkta iş yapmadığını belirtmek için
            printf ("[BOS %d-%d]",
                    ganttBaslangiclari[donguSayaci],
                    ganttBitisleri[donguSayaci]);
        else
            printf("[P%d %d-%d] ",
                   ganttSurecleri[donguSayaci] + 1, //ndis 0'dan başladığı için gs[i] + 1 diyerek) [P1 0-5] formatında çıktı verir.
                   
                   ganttBaslangiclari[donguSayaci],
                   ganttBitisleri[donguSayaci]);
        
        if ((donguSayaci + 1) % 6 == 0)
            printf("\n"); //Ekranın yatayda çok uzayıp okunmaz hale gelmesini önlemek için her 6 blokta bir ((i + 1) % 6 == 0) alt satıra geçer.
    }
    
    printf("\n");
}

/* Yazan: Zeynep Ecren Aydoğan
   Surec sonuclarini ve ortalama sureleri hesaplayip yazdirir. */
void sonuclariYazdir(int surecSayisi, int gelisZamanlari[],
                     int cpuSureleri[], int bitisZamanlari[],
                     double *ortalamaBekleme, double *ortalamaDonus)
//Her bir sürecin performans metriklerini (Dönüş ve Bekleme süreleri) hesaplayıp tablo halinde sunar ve genel ortalamaları bulur.

{
    int donguSayaci;
    int donusSuresi, beklemeSuresi;
    int toplamBekleme = 0, toplamDonus = 0;

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
    {
        donusSuresi = bitisZamanlari[donguSayaci]
                      - gelisZamanlari[donguSayaci];
        //Sürecin sisteme girdiği andan tamamen bittiği ana kadar geçen toplam süredir.
        beklemeSuresi = donusSuresi - cpuSureleri[donguSayaci];
        //Sürecin hazır kuyruğunda CPU'yu bekleyerek geçirdiği süredir
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               donguSayaci + 1,
               gelisZamanlari[donguSayaci],
               cpuSureleri[donguSayaci],
               bitisZamanlari[donguSayaci],
               donusSuresi,
               beklemeSuresi);

        toplamDonus += donusSuresi;
        toplamBekleme += beklemeSuresi;
    }

    *ortalamaBekleme = (double)toplamBekleme / surecSayisi;
    *ortalamaDonus = (double)toplamDonus / surecSayisi;
    //Bulduğu ortalama değerleri pointer (*ortBekleme, *ortDonus) kullanarak main fonksiyonundaki değişkenlere aktarır; böylece program sonunda algoritmalar kıyaslanabilir.
    
    printf("\nOrtalama bekleme: %.2f\n", *ortalamaBekleme);
    printf("Ortalama donus: %.2f\n", *ortalamaDonus);
}

/* Yazan: Elif Ece Yamen
   FCFS algoritmasini gelis zamanina gore sıraya koyar ve calistirir. */
void fcfs(int surecSayisi, int gelisZamanlari[], int cpuSureleri[],
          int bitisZamanlari[], int ganttSurecleri[],
          int ganttBaslangiclari[], int ganttBitisleri[],
          int *blokSayisi, int *baglamDegisimiSayisi)
{
    int surecSirasi[MAX];
    int donguSayaci, ikinciDonguSayaci;
    int geciciDeger, mevcutZaman = 0;
    int oncekiSurecIndeksi = -1;

    *blokSayisi = 0;
    *baglamDegisimiSayisi = 0;

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
        surecSirasi[donguSayaci] = donguSayaci;

    for (donguSayaci = 0; donguSayaci < surecSayisi - 1; donguSayaci++)
    {
        for (ikinciDonguSayaci = 0;
             ikinciDonguSayaci < surecSayisi - donguSayaci - 1;
             ikinciDonguSayaci++)
        {
            if (gelisZamanlari[surecSirasi[ikinciDonguSayaci]] >
                gelisZamanlari[surecSirasi[ikinciDonguSayaci + 1]] ||
                (gelisZamanlari[surecSirasi[ikinciDonguSayaci]] ==
                 gelisZamanlari[surecSirasi[ikinciDonguSayaci + 1]] &&
                 surecSirasi[ikinciDonguSayaci] >
                 surecSirasi[ikinciDonguSayaci + 1]))
           //sira dizisini kullanarak süreçleri gelis zamanına göre küçükten büyüğe sıralar. Geliş zamanları eşitse süreç numarasına (sira[j] > sira[j + 1]) göre öncelik verir.
                
            {
                geciciDeger = surecSirasi[ikinciDonguSayaci];
                surecSirasi[ikinciDonguSayaci] =
                    surecSirasi[ikinciDonguSayaci + 1];
                surecSirasi[ikinciDonguSayaci + 1] = geciciDeger;
            }
        }
    }

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
    {
        int surecIndeksi = surecSirasi[donguSayaci];

        if (mevcutZaman < gelisZamanlari[surecIndeksi])
        //• ıradaki sürecin geliş zamanı mevcut sistem zamanından büyükse (zaman < gelis[p]), aradaki fark kadar sisteme -1 (BOŞ) bloğu ekler. Ardından süreci baştan sona çalıştırıp bitiş zamanını kaydeder.
        {
            blokEkle(-1, mevcutZaman,
                     gelisZamanlari[surecIndeksi],
                     ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                     blokSayisi, baglamDegisimiSayisi,
                     &oncekiSurecIndeksi);

            mevcutZaman = gelisZamanlari[surecIndeksi];
        }

        blokEkle(surecIndeksi, mevcutZaman,
                 mevcutZaman + cpuSureleri[surecIndeksi],
                 ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                 blokSayisi, baglamDegisimiSayisi,
                 &oncekiSurecIndeksi);

        mevcutZaman += cpuSureleri[surecIndeksi];
        bitisZamanlari[surecIndeksi] = mevcutZaman;
    }
}

/* Yazan: Zeynep Ecren Aydoğan
   Kesintisiz SJF algoritmasini calistirir. O an sisteme ulaşmış olan süreçler arasından CPU süresi (patlama zamanı) en kısa olanı seçip çalıştırır.*/
void sjf(int surecSayisi, int gelisZamanlari[], int cpuSureleri[],
         int bitisZamanlari[], int ganttSurecleri[],
         int ganttBaslangiclari[], int ganttBitisleri[],
         int *blokSayisi, int *baglamDegisimiSayisi)
{
    int kalanSurecler[MAX];
    int donguSayaci, secilenSurec;
    int tamamlananSurec = 0, mevcutZaman = 0;
    int oncekiSurecIndeksi = -1;

    *blokSayisi = 0;
    *baglamDegisimiSayisi = 0;

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
        kalanSurecler[donguSayaci] = 1; //kalan dizisi sürecin tamamlanıp tamamlanmadığını (1: bekliyor, 0: bitti) takip eder.
    

    while (tamamlananSurec < surecSayisi)
    {
        secilenSurec = -1;

        for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
        {
            if (kalanSurecler[donguSayaci] &&
                gelisZamanlari[donguSayaci] <= mevcutZaman)
          //Her adımda mevcut zaman itibarıyla sisteme gelmiş (gelis[i] <= zaman) ve henüz bitmemiş süreçleri tarar; aralarından cpu[i] değeri en küçük olanı secilen olarak belirler.
                
                
            {
                if (secilenSurec == -1 ||
                    cpuSureleri[donguSayaci] < cpuSureleri[secilenSurec] ||
                    (cpuSureleri[donguSayaci] == cpuSureleri[secilenSurec] &&
                     (gelisZamanlari[donguSayaci] <
                      gelisZamanlari[secilenSurec] ||
                      (gelisZamanlari[donguSayaci] ==
                       gelisZamanlari[secilenSurec] &&
                       donguSayaci < secilenSurec))))
                {
                    secilenSurec = donguSayaci;
               //• Eğer o an sistemde hazır bekleyen hiçbir süreç yoksa (secilen == -1), gelecek olan en erken süreci bulur ve o zamana kadar CPU'yu boşta (-1) geçirir.

                }
            }
        }

        if (secilenSurec == -1)
        {
            int enErkenSurec = -1;

            for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
            {
                if (kalanSurecler[donguSayaci] &&
                    (enErkenSurec == -1 ||
                     gelisZamanlari[donguSayaci] <
                     gelisZamanlari[enErkenSurec]))
                    enErkenSurec = donguSayaci;
            }

            blokEkle(-1, mevcutZaman,
                     gelisZamanlari[enErkenSurec],
                     ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                     blokSayisi, baglamDegisimiSayisi,
                     &oncekiSurecIndeksi);

            mevcutZaman = gelisZamanlari[enErkenSurec];
        }
        else
        {
            blokEkle(secilenSurec, mevcutZaman,
                     mevcutZaman + cpuSureleri[secilenSurec],
                     ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                     blokSayisi, baglamDegisimiSayisi,
                     &oncekiSurecIndeksi);

            mevcutZaman += cpuSureleri[secilenSurec];
            bitisZamanlari[secilenSurec] = mevcutZaman;
            kalanSurecler[secilenSurec] = 0;
            tamamlananSurec++;
        }
    }
}

/* Yazan: Elif Ece Yamen
   Round Robin algoritmasini zaman dilimi kullanarak calistirir.Her sürece quantum adı verilen eşit bir zaman dilimi tanır; süresi bitmeyen süreci durdurup sıradakine geçer.*/
void roundRobin(int surecSayisi, int gelisZamanlari[],
                int cpuSureleri[], int zamanDilimi,
                int bitisZamanlari[], int ganttSurecleri[],
                int ganttBaslangiclari[], int ganttBitisleri[],
                int *blokSayisi, int *baglamDegisimiSayisi)
{
    int kalanSureler[MAX];
    int donguSayaci, calismaSuresi;
    int mevcutZaman = 0, tamamlananSurec = 0;
    int calisanSurecVar, enErkenSurec;
    int oncekiSurecIndeksi = -1;
//kalan dizisi burada her sürecin bitmesi için gereken kalan CPU süresini tutar.
    *blokSayisi = 0;
    *baglamDegisimiSayisi = 0;

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
        kalanSureler[donguSayaci] = cpuSureleri[donguSayaci];
//for döngüsü ile süreçleri sırayla gezer; süreci quantum süresi kadar (veya kalan süresi quantum'dan azsa kalan süresi kadar) çalıştırır.
    
    while (tamamlananSurec < surecSayisi)
    {
        calisanSurecVar = 0;

        for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
        {
            if (kalanSureler[donguSayaci] > 0 &&
                gelisZamanlari[donguSayaci] <= mevcutZaman)
            {
                calisanSurecVar = 1;

                if (kalanSureler[donguSayaci] < zamanDilimi)
                    calismaSuresi = kalanSureler[donguSayaci];
                else
                    calismaSuresi = zamanDilimi;

                blokEkle(donguSayaci, mevcutZaman,
                         mevcutZaman + calismaSuresi,
                         ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                         blokSayisi, baglamDegisimiSayisi,
                         &oncekiSurecIndeksi);

                mevcutZaman += calismaSuresi;
                kalanSureler[donguSayaci] -= calismaSuresi;

                if (kalanSureler[donguSayaci] == 0)
                {
                    bitisZamanlari[donguSayaci] = mevcutZaman;
                    tamamlananSurec++;
                }
            }
        }

        if (!calisanSurecVar && tamamlananSurec < surecSayisi)
    //Döngü boyunca hiçbir süreç çalıştırılamadıysa (!calisti), sistemdeki en erken gelecek süreci beklemek için aradaki süreyi BOS olarak işaretler.
            
            
        {
            enErkenSurec = -1;

            for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
            {
                if (kalanSureler[donguSayaci] > 0 &&
                    (enErkenSurec == -1 ||
                     gelisZamanlari[donguSayaci] <
                     gelisZamanlari[enErkenSurec]))
                    enErkenSurec = donguSayaci;
            }

            if (enErkenSurec != -1 &&
                gelisZamanlari[enErkenSurec] > mevcutZaman)
            {
                blokEkle(-1, mevcutZaman,
                         gelisZamanlari[enErkenSurec],
                         ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
                         blokSayisi, baglamDegisimiSayisi,
                         &oncekiSurecIndeksi);

                mevcutZaman = gelisZamanlari[enErkenSurec];
            }
        }
    }
}

/* Yazan: Zeynep Ecren Aydoğan
 Kod tekrarını önlemek için oluşturulmuş yardımcı bir çıktı fonksiyonudur.   Gantt semasini ve algoritma sonuclarini yazdirir. */

void rapor(int surecSayisi, int gelisZamanlari[], int cpuSureleri[],
           int bitisZamanlari[], int ganttSurecleri[],
           int ganttBaslangiclari[], int ganttBitisleri[],
           int blokSayisi, int baglamDegisimiSayisi,
           double *ortalamaBekleme, double *ortalamaDonus)
    {
    ganttYazdir(ganttSurecleri, ganttBaslangiclari,
                ganttBitisleri, blokSayisi);
    
    sonuclariYazdir(surecSayisi, gelisZamanlari, cpuSureleri,
                    bitisZamanlari, ortalamaBekleme, ortalamaDonus);

    //Her algoritmadan sonra ayrı ayrı ganttYazdir, sonuclariYazdir ve bağlam değişimi printf satırlarını yazmak yerine, bu üç işlemi tek çatı altında toplayıp sırayla çağırır.
    
    
    printf("Baglam degisimi sayisi: %d\n", baglamDegisimiSayisi);
}

/* Yazan: Zeynep Ecren Aydoğan ve Elif Ece Yamen
    */
int main(void)
//Programın giriş noktasıdır; kullanıcı etkileşimini yönetir, verileri doğrular, algoritmaları sırasıyla tetikler ve final karşılaştırmasını yapar.Ana fonksiyondur. Algoritmalari calistirir ve karsilastirir.

{
    int surecSayisi;
    int gelisZamanlari[MAX], cpuSureleri[MAX], bitisZamanlari[MAX];

    int ganttSurecleri[MAX_BLOK];
    int ganttBaslangiclari[MAX_BLOK];
    int ganttBitisleri[MAX_BLOK];

    int blokSayisi, baglamDegisimiSayisi;
    int zamanDilimi, donguSayaci;

    double fcfsBekleme, fcfsDonus;
    double sjfBekleme, sjfDonus;
    double rrBekleme, rrDonus;

    printf("CPU ZAMANLAYICI SIMULASYONU\n");

    printf("Surec sayisini giriniz (1-20): ");
    scanf("%d", &surecSayisi);
    
    ////• Süreç sayısının 1-20 arasında olmasını, geliş zamanının negatif olmamasını ve CPU/quantum sürelerinin 0'dan büyük olmasını kontrol eder. Hatalı girişte return 1; ile programı güvenli şekilde sonlandırır.
    if (surecSayisi < 1 || surecSayisi > MAX)
    {
        printf("Hatali surec sayisi!\n");
        return 1;
    }

    for (donguSayaci = 0; donguSayaci < surecSayisi; donguSayaci++)
    {
        printf("P%d gelis zamanini giriniz: ", donguSayaci + 1);
        scanf("%d", &gelisZamanlari[donguSayaci]);

        printf("P%d CPU suresini giriniz: ", donguSayaci + 1);
        scanf("%d", &cpuSureleri[donguSayaci]);

        if (gelisZamanlari[donguSayaci] < 0 ||
            cpuSureleri[donguSayaci] <= 0)
        {
            printf("Hatali deger!\n");
            return 1;
        }
    }

    printf("Round Robin zaman dilimini giriniz: ");
    scanf("%d", &zamanDilimi);

    if (zamanDilimi <= 0)
    {
        printf("Zaman dilimi pozitif olmalidir!\n");
        return 1;
    }

    printf("\n========== FCFS ==========\n");

    fcfs(surecSayisi, gelisZamanlari, cpuSureleri, bitisZamanlari,
         ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
         &blokSayisi, &baglamDegisimiSayisi);

    rapor(surecSayisi, gelisZamanlari, cpuSureleri, bitisZamanlari,
          ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
          blokSayisi, baglamDegisimiSayisi,
          &fcfsBekleme, &fcfsDonus);

    printf("\n========== SJF ==========\n");

    sjf(surecSayisi, gelisZamanlari, cpuSureleri, bitisZamanlari,
        ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
        &blokSayisi, &baglamDegisimiSayisi);

    rapor(surecSayisi, gelisZamanlari, cpuSureleri, bitisZamanlari,
          ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
          blokSayisi, baglamDegisimiSayisi,
          &sjfBekleme, &sjfDonus);

    printf("\n========== ROUND ROBIN ==========\n");

    roundRobin(surecSayisi, gelisZamanlari, cpuSureleri, zamanDilimi,
               bitisZamanlari, ganttSurecleri,
               ganttBaslangiclari, ganttBitisleri,
               &blokSayisi, &baglamDegisimiSayisi);

    rapor(surecSayisi, gelisZamanlari, cpuSureleri, bitisZamanlari,
          ganttSurecleri, ganttBaslangiclari, ganttBitisleri,
          blokSayisi, baglamDegisimiSayisi,
          &rrBekleme, &rrDonus);

    printf("\n========== KARSILASTIRMA ==========\n");

    printf("FCFS ortalama bekleme: %.2f\n", fcfsBekleme);
    printf("SJF ortalama bekleme: %.2f\n", sjfBekleme);
    printf("Round Robin ortalama bekleme: %.2f\n", rrBekleme);

    if (fcfsBekleme <= sjfBekleme && fcfsBekleme <= rrBekleme)
        printf("En dusuk bekleme suresi: FCFS\n");
    else if (sjfBekleme <= rrBekleme)
        printf("En dusuk bekleme suresi: SJF\n");
    else
        printf("En dusuk bekleme suresi: Round Robin\n");
////Her algoritmadan dönen ortalama bekleme sürelerini (fcfsBekleme, sjfBekleme, rrBekleme) kıyaslayarak en düşük bekleme süresine sahip algoritmayı ekrana yazdırır.
    
    
    
    return 0;

}
