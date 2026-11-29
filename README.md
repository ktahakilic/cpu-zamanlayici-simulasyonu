# CPU Süreç Zamanlayıcı Simülasyonu (C)

İşletim sistemlerindeki temel CPU zamanlama algoritmalarını (**FCFS**, **SJF** ve **Round Robin**) aynı veri seti üzerinde simüle eden ve sonuçlarını karşılaştıran sade bir C uygulaması.

Algoritma ve Programlama dersi grup ödevi kapsamında geliştirilmiştir. Kod, temel C yapılarıyla (`#define`, diziler, döngüler, koşul ifadeleri, `switch-case` ve `void` fonksiyonlar) yazılmıştır; `struct`, `malloc/free`, pointer veya `stdio.h` dışında herhangi bir kütüphane içermez.

---

## Özellikler

- **Üç Temel Algoritma:**
  - **FCFS (First Come First Served):** Süreçleri geliş zamanına göre sırayla, kesintisiz çalıştırır.
  - **SJF (Shortest Job First - Kesintisiz):** Hazır süreçler arasından CPU süresi en kısa olanı seçer.
  - **Round Robin:** Süreçleri sırayla dolaşarak her birine belirlenen zaman dilimi (quantum) kadar işlemci süresi verir.
- **Gantt Şeması Çıktısı:** Her çalışma ve CPU boşta (`[BOS]`) aralığını zaman damgalarıyla satırda en fazla 6 blok olacak şekilde yazdırır.
- **Performans Metrikleri:** Her süreç için bitiş, dönüş (turnaround) ve bekleme (waiting) sürelerini; özet olarak ortalama bekleme süresi, ortalama dönüş süresi ve bağlam değişimi sayısını hesaplar.
- **Otomatik Karşılaştırma:** Üç algoritmanın ortalama bekleme sürelerini yan yana göstererek en düşük ortalamaya sahip algoritmayı belirler.
- **Girdi Doğrulama:** `do-while` döngüleri ile geçersiz süreç sayısı, negatif geliş zamanı veya aralık dışı CPU süresi girişlerini engeller.

---

## Kurulum ve Çalıştırma

Proje yalnızca standart C kütüphanesi (`<stdio.h>`) kullandığı için herhangi bir C derleyicisi (GCC, Clang, MinGW vb.) ile doğrudan derlenebilir.

> Not: Dosya adını GitHub'a yüklerken boşluksuz olacak şekilde `cpu_zamanlayici.c` olarak kaydetmeniz önerilir.

### Linux / macOS
```bash
gcc cpu_zamanlayici.c -o cpu_zamanlayici
./cpu_zamanlayici
```

### Windows (MinGW / GCC)
```bash
gcc cpu_zamanlayici.c -o cpu_zamanlayici.exe
cpu_zamanlayici.exe
```

---

## Örnek Kullanım

### Girdi
```text
Surec sayisi (1-10): 3
P1 gelis zamani (saniye, 0 veya buyuk): 0
P1 CPU suresi (kac saniye surecek, 1-100): 5
P2 gelis zamani (saniye, 0 veya buyuk): 1
P2 CPU suresi (kac saniye surecek, 1-100): 4
P3 gelis zamani (saniye, 0 veya buyuk): 2
P3 CPU suresi (kac saniye surecek, 1-100): 2
Round Robin zaman dilimi (saniye, 1 veya buyuk): 2
```

### Örnek Çıktı (Özet)
```text
==== FCFS ====
Gantt semasi:
[P1 0-5] [P2 5-9] [P3 9-11]

Ortalama bekleme suresi : 3.67 saniye
Ortalama donus suresi   : 7.33 saniye
Baglam degisimi sayisi  : 2

==== SJF (kesintisiz) ====
Gantt semasi:
[P1 0-5] [P3 5-7] [P2 7-11]

Ortalama bekleme suresi : 3.00 saniye
Ortalama donus suresi   : 6.67 saniye
Baglam degisimi sayisi  : 2

==== Round Robin (zaman dilimi = 2 saniye) ====
Gantt semasi:
[P1 0-2] [P2 2-4] [P3 4-6] [P1 6-8] [P2 8-10] [P1 10-11]

Ortalama bekleme suresi : 4.33 saniye
Ortalama donus suresi   : 8.00 saniye
Baglam degisimi sayisi  : 5

==== KARSILASTIRMA (ortalama bekleme suresi) ====
FCFS: 3.67   SJF: 3.00   Round Robin: 4.33
En dusuk ortalama bekleme: SJF (3.00 saniye)
```

---

## Kod Mimarisi

| Fonksiyon | Görevi |
| :--- | :--- |
| `sistemiSifirla()` | Her algoritmadan önce Gantt ve bağlam değişimi sayaçlarını sıfırlar. |
| `ganttEkle()` | Gantt dizilerine yeni blok ekler ve süreç değişimlerinde bağlam değişimi sayacını artırır. |
| `fcfs()` | İndeks sıralaması (`sira[]`) kullanarak orijinal dizileri bozmadan FCFS algoritmasını çalıştırır. |
| `sjf()` | Hazır ve bitmemiş süreçler arasından en kısa CPU süresine sahip olanı seçerek çalıştırır. |
| `roundRobin()` | Süreçleri belirlenen zaman dilimine göre turlar halinde çalıştırır. |
| `ganttYazdir()` | Kaydedilen Gantt bloklarını okunaklı biçimde ekrana basar. |
| `sonuclariYazdir()` | Süreç tablosunu ve ortalama metrikleri hesaplayıp yazdırır. |
| `karsilastir()` | Üç algoritmanın ortalama bekleme sürelerini karşılaştırarak en iyisini seçer. |

### Sabit Sınırlar
- `MAX = 10` : En fazla süreç sayısı
- `MAXCPU = 100` : Bir sürecin en uzun CPU süresi (saniye)
- `BLOK = 2000` : Gantt şemasında tutulabilecek en fazla blok sayısı

---

## Katkıda Bulunanlar

- **Üye 1:** [Ad Soyad] — `sistemiSifirla`, `ganttEkle`, `fcfs`
- **Üye 2:** [Ad Soyad] — `sjf`, `ganttYazdir`
- **Üye 3:** [Ad Soyad] — `roundRobin`, `sonuclariYazdir`
- **Ortak:** `main`, `karsilastir`