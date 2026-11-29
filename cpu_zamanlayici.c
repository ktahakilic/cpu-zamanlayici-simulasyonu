/*
 * Algoritma ve Programlama - Grup Ödevi: CPU Süreç Zamanlayıcı Simülasyonu
 *
 * Kullanıcıdan her sürecin geliş zamanı ve CPU süresi (saniye) alınır.
 * Aynı veri FCFS, SJF (kesintisiz) ve Round Robin ile hesaplanır. Her
 * algoritma için Gantt şeması, sonuç tablosu ve özet yazdırılır; en sonda
 * üç algoritma karşılaştırılır.
 *
 * Yalnızca ders notlarındaki yapılar kullanıldı: #define, diziler, for /
 * while / do-while, if-else, switch-case ve void fonksiyonlar.
 * (struct, malloc/free, pointer ve stdio.h dışında kütüphane yok.)
 */
#include <stdio.h>

#define MAX     10      /* en fazla süreç sayısı */
#define MAXCPU  100     /* bir sürecin en uzun CPU süresi */
#define BLOK    2000    /* Gantt şemasında en fazla blok sayısı */

/* Global değişkenler: sadece Gantt şeması ve bağlam değişimi için */
int gSurec[BLOK];   /* bloğun süreci (0..n-1), boşta ise -1 */
int gBas[BLOK];     /* bloğun başlangıç zamanı */
int gBit[BLOK];     /* bloğun bitiş zamanı */
int gSayi = 0;      /* şimdiye kadar eklenen blok sayısı */
int gBagDeg = 0;    /* bağlam değişimi sayacı */
int gSon = -1;      /* en son çalışan süreç, -1 ise henüz yok */

/*
 * Yazan: Muhammed Taha Kılıç
 * Ne yapar: Gantt sayaçlarını ve bağlam değişimi sayacını sıfırlar.
 * Dizilerin içini silmeye gerek yok; sayaç 0 olunca bloklar baştan yazılır.
 */
void sistemiSifirla(void)
{
    gSayi = 0;
    gBagDeg = 0;
    gSon = -1;
}

/*
 * Yazan: Muhammed Taha Kılıç
 * Ne yapar: Gantt şemasına bir blok ekler (surec = -1 ise boşta bloğu).
 * Önceki süreç bloğundan farklı bir süreç gelirse bağlam değişimini 1 artırır.
 * İlk süreç ve boşta blokları sayılmaz.
 */
void ganttEkle(int surec, int bas, int bit)
{
    gSurec[gSayi] = surec;
    gBas[gSayi] = bas;
    gBit[gSayi] = bit;
    gSayi++;

    if (surec != -1) {
        if (gSon != -1) {
            if (gSon != surec) {
                gBagDeg++;
            }
        }
        gSon = surec;
    }
}

/*
 * Yazan: Muhammed Taha Kılıç
 * Ne yapar: FCFS. Süreçleri geliş zamanına göre (eşitlikte küçük numara önce)
 * sırayla, kesintisiz çalıştırır. Bitiş zamanlarını bitis[] dizisine yazar.
 * Dizi adresle geçtiği için main'deki dizi de değişir.
 */
void fcfs(int n, int gelis[], int cpu[], int bitis[])
{
    int sira[MAX];
    int i, k, p, gecici;
    int saat = 0;

    /* sira[] süreç numaralarını tutar: 0, 1, 2, ... */
    for (i = 0; i < n; i++) {
        sira[i] = i;
    }

    /* Baloncuk sıralaması (Diziler notları, Uygulama 4): sira[] geliş
       zamanına göre küçükten büyüğe dizilir. Sadece '>' yazdığımız için geliş
       eşitse küçük numaralı süreç önde kalır. gelis[] ve cpu[] yerinde durur,
       böylece paralel diziler birbirine karışmaz. */
    for (i = 0; i < n - 1; i++) {
        for (k = 0; k < n - 1 - i; k++) {
            if (gelis[sira[k]] > gelis[sira[k + 1]]) {
                gecici = sira[k];
                sira[k] = sira[k + 1];
                sira[k + 1] = gecici;
            }
        }
    }

    for (i = 0; i < n; i++) {
        p = sira[i];
        if (saat < gelis[p]) {              /* süreç gelmedi: CPU boşta */
            ganttEkle(-1, saat, gelis[p]);
            saat = gelis[p];
        }
        ganttEkle(p, saat, saat + cpu[p]);
        saat = saat + cpu[p];
        bitis[p] = saat;
    }
}

/*
 * Yazan: Melikşah Talha Akdağ
 * Ne yapar: SJF (kesintisiz). CPU boşaldığında gelmiş süreçlerden CPU süresi
 * en kısa olanı seçip sonuna kadar çalıştırır. Eşitlikte geliş zamanı erken,
 * o da eşitse numarası küçük olan seçilir. Gelmiş süreç yoksa saat en erken
 * geliş zamanına ilerler ve boşta bloğu eklenir.
 */
void sjf(int n, int gelis[], int cpu[], int bitis[])
{
    int bitti[MAX];
    int i, sec, en;
    int saat = 0;
    int biten = 0;

    for (i = 0; i < n; i++) {
        bitti[i] = 0;
    }

    while (biten < n) {
        /* En küçüğü ve indisini bulma kalıbı (Diziler notları, Uygulama 2) */
        sec = -1;
        for (i = 0; i < n; i++) {
            if (bitti[i] == 0) {
                if (gelis[i] <= saat) {
                    if (sec == -1) {
                        sec = i;
                    } else if (cpu[i] < cpu[sec]) {
                        sec = i;
                    } else if (cpu[i] == cpu[sec]) {
                        if (gelis[i] < gelis[sec]) {
                            sec = i;
                        }
                    }
                }
            }
        }

        if (sec == -1) {
            /* hiç süreç gelmemiş: bitmemişlerin en erken gelişine atla */
            en = -1;
            for (i = 0; i < n; i++) {
                if (bitti[i] == 0) {
                    if (en == -1) {
                        en = gelis[i];
                    } else if (gelis[i] < en) {
                        en = gelis[i];
                    }
                }
            }
            ganttEkle(-1, saat, en);
            saat = en;
        } else {
            ganttEkle(sec, saat, saat + cpu[sec]);
            saat = saat + cpu[sec];
            bitis[sec] = saat;
            bitti[sec] = 1;
            biten++;
        }
    }
}

/*
 * Yazan: Salih Gültekin
 * Ne yapar: Round Robin. P1, P2, ..., Pn, P1, ... sırasıyla dolaşır. Sırası
 * gelen süreç gelmiş ve bitmemişse en fazla 'dilim' saniye çalışır, değilse
 * atlanır. Bir turda kimse çalışmadıysa saat en erken geliş zamanına ilerler,
 * boşta bloğu eklenir ve yeni tur P1'den başlar.
 */
void roundRobin(int n, int dilim, int gelis[], int cpu[], int bitis[])
{
    int kalan[MAX];
    int i, sure, en, calisti;
    int saat = 0;
    int biten = 0;

    for (i = 0; i < n; i++) {
        kalan[i] = cpu[i];
    }

    while (biten < n) {
        calisti = 0;
        for (i = 0; i < n; i++) {
            if (kalan[i] > 0) {
                if (gelis[i] <= saat) {
                    if (kalan[i] < dilim) {
                        sure = kalan[i];
                    } else {
                        sure = dilim;
                    }
                    ganttEkle(i, saat, saat + sure);
                    saat = saat + sure;
                    kalan[i] = kalan[i] - sure;
                    if (kalan[i] == 0) {
                        bitis[i] = saat;
                        biten++;
                    }
                    calisti = 1;
                }
            }
        }

        if (calisti == 0) {                 /* bu turda kimse çalışmadı */
            en = -1;
            for (i = 0; i < n; i++) {
                if (kalan[i] > 0) {
                    if (en == -1) {
                        en = gelis[i];
                    } else if (gelis[i] < en) {
                        en = gelis[i];
                    }
                }
            }
            ganttEkle(-1, saat, en);
            saat = en;
        }
    }
}

/*
 * Yazan: Melikşah Talha Akdağ
 * Ne yapar: Gantt şemasını [P1 0-5] ve [BOS 18-20] biçiminde, satırda en
 * fazla 6 blok olacak şekilde yazar.
 */
void ganttYazdir(void)
{
    int i;

    printf("Gantt semasi:\n");
    for (i = 0; i < gSayi; i++) {
        if (i != 0) {
            if (i % 6 == 0) {
                printf("\n");
            }
        }
        if (gSurec[i] == -1) {
            printf("[BOS %d-%d] ", gBas[i], gBit[i]);
        } else {
            printf("[P%d %d-%d] ", gSurec[i] + 1, gBas[i], gBit[i]);
        }
    }
    printf("\n");
}

/*
 * Yazan: Salih Gültekin
 * Ne yapar: Sonuç tablosunu (süreç numarası sırasıyla) ve özeti yazar:
 * dönüş = bitiş - geliş, bekleme = dönüş - CPU süresi. Ortalama bekleme
 * süresini ort[sira] elemanına yazar; dizi adresle geçtiği için main'deki
 * ort dizisi dolmuş olur ve karşılaştırmada kullanılır.
 */
void sonuclariYazdir(int n, int gelis[], int cpu[], int bitis[],
                     double ort[], int sira)
{
    int i, donus, bekleme;
    int topDonus = 0;
    int topBekleme = 0;

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    for (i = 0; i < n; i++) {
        donus = bitis[i] - gelis[i];
        bekleme = donus - cpu[i];
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, gelis[i], cpu[i], bitis[i],
               donus, bekleme);
        topDonus = topDonus + donus;
        topBekleme = topBekleme + bekleme;
    }

    ort[sira] = (double) topBekleme / n;
    printf("\nOrtalama bekleme suresi : %.2f saniye\n", ort[sira]);
    printf("Ortalama donus suresi   : %.2f saniye\n", (double) topDonus / n);
    printf("Baglam degisimi sayisi  : %d\n", gBagDeg);
    printf("Tum islemlerin bittigi an: %d. saniye\n", gBit[gSayi - 1]);
}

/*
 * Yazan: Tüm grup
 * Ne yapar: ort[0] FCFS, ort[1] SJF, ort[2] Round Robin ortalama bekleme
 * süreleridir. Üçünü yan yana yazar, en düşük olanı belirtir. En küçüğü
 * indisiyle bulurken '<' kullanıldığı için eşitlikte önce gelen (FCFS, SJF,
 * Round Robin sırasıyla) seçilir.
 */
void karsilastir(double ort[])
{
    int i, enIyi;

    enIyi = 0;
    for (i = 1; i < 3; i++) {
        if (ort[i] < ort[enIyi]) {
            enIyi = i;
        }
    }

    printf("\n==== KARSILASTIRMA (ortalama bekleme suresi) ====\n");
    printf("FCFS: %.2f   SJF: %.2f   Round Robin: %.2f\n", ort[0], ort[1], ort[2]);
    printf("En dusuk ortalama bekleme: ");
    switch (enIyi) {
        case 0:
            printf("FCFS");
            break;
        case 1:
            printf("SJF");
            break;
        case 2:
            printf("Round Robin");
            break;
    }
    printf(" (%.2f saniye)\n", ort[enIyi]);
}

/*
 * Yazan: Tüm grup
 * Ne yapar: Verileri kullanıcıdan bir kez okur, sonra her algoritmadan önce
 * sistemi sıfırlayıp aynı veriyle FCFS, SJF ve Round Robin'i çalıştırır.
 */
int main(void)
{
    int n = 0;
    int dilim = 0;
    int i;
    int gelis[MAX] = {0};
    int cpu[MAX] = {0};
    int bitis[MAX] = {0};
    double ort[3] = {0};

    printf("=== CPU Surec Zamanlayici Simulasyonu ===\n\n");

    do {
        printf("Surec sayisi (1-%d): ", MAX);
        scanf("%d", &n);
    } while (n < 1 || n > MAX);

    for (i = 0; i < n; i++) {
        do {
            printf("P%d gelis zamani (saniye, 0 veya buyuk): ", i + 1);
            scanf("%d", &gelis[i]);
        } while (gelis[i] < 0);

        do {
            printf("P%d CPU suresi (kac saniye surecek, 1-%d): ", i + 1, MAXCPU);
            scanf("%d", &cpu[i]);
        } while (cpu[i] < 1 || cpu[i] > MAXCPU);
    }

    do {
        printf("Round Robin zaman dilimi (saniye, 1 veya buyuk): ");
        scanf("%d", &dilim);
    } while (dilim < 1);

    sistemiSifirla();
    fcfs(n, gelis, cpu, bitis);
    printf("\n==== FCFS ====\n");
    ganttYazdir();
    sonuclariYazdir(n, gelis, cpu, bitis, ort, 0);

    sistemiSifirla();
    sjf(n, gelis, cpu, bitis);
    printf("\n==== SJF (kesintisiz) ====\n");
    ganttYazdir();
    sonuclariYazdir(n, gelis, cpu, bitis, ort, 1);

    sistemiSifirla();
    roundRobin(n, dilim, gelis, cpu, bitis);
    printf("\n==== Round Robin (zaman dilimi = %d saniye) ====\n", dilim);
    ganttYazdir();
    sonuclariYazdir(n, gelis, cpu, bitis, ort, 2);

    karsilastir(ort);
    return 0;
}
