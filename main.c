#include <stdio.h>

#define MAX 50

int gelis[MAX];
int cpu[MAX];
int bitis[MAX];
int donus[MAX];
int bekleme[MAX];
int kalan_cpu[MAX];

/* Gantt ve baglam degisimi icin gerekli durum degiskenleri */
int gantt_blok_sayisi = 0;
int son_calisan_p = -1; /* -1: henuz surec calismadi veya son blok BOS idi */
int baglam_degisimi = 0;
/* Yazan: Umut Avunç
   Aciklama: Her algoritma oncesi gecici dizileri ve zamanlayici/Gantt sayaclarini sifirlar. */
void sistemi_sifirla(int n, int *zaman) {
    int i;
    *zaman = 0;
    gantt_blok_sayisi = 0;
    son_calisan_p = -1;
    baglam_degisimi = 0;

    for (i = 0; i < n; i++) {
        kalan_cpu[i] = cpu[i];
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
    }
}

/* Yazan: Umut Avunç
   Aciklama: Gantt blogunu (P veya BOS) yazar, satir basina en fazla 6 blok sinirini korur ve baglam degisimini sayar. */
void gantt_ekle_surec(int p_idx, int baslangic, int bitis_an) {
    if (son_calisan_p != -1 && son_calisan_p != p_idx) {
        baglam_degisimi++;
    }
    son_calisan_p = p_idx;

    if (gantt_blok_sayisi > 0 && gantt_blok_sayisi % 6 == 0) {
        printf("\n");
    }
    printf("[P%d %d-%d] ", p_idx + 1, baslangic, bitis_an);
    gantt_blok_sayisi++;
}

/* Yazan: Umut Avunç
   Aciklama: Bosta gecen zaman blogunu Gantt semasina ekler ve baglam degisimini artirmaz. */
void gantt_ekle_bos(int baslangic, int bitis_an) {
    son_calisan_p = -1;

    if (gantt_blok_sayisi > 0 && gantt_blok_sayisi % 6 == 0) {
        printf("\n");
    }
    printf("[BOS %d-%d] ", baslangic, bitis_an);
    gantt_blok_sayisi++;
}

/* Yazan: Erdem Kutlu
   Aciklama: Ortalama bekleme ve ortalama donus suresini return yerine pointer parametrelerle dondurur. */
void ortalamalar(int n, double *ort_bekleme, double *ort_donus) {
    int i;
    double top_bek = 0.0;
    double top_don = 0.0;

    for (i = 0; i < n; i++) {
        top_bek += bekleme[i];
        top_don += donus[i];
    }

    *ort_bekleme = top_bek / n;
    *ort_donus = top_don / n;
}
/* Yazan: Erdem Kutlu
   Aciklama: Surec tablosunu, ortalama sureleri ve baglam degisimi sayisini ekrana yazdirir. */
void sonuclari_yazdir(int n, double ort_bek, double ort_don) {
    int i;
    printf("\n\nSurec | Gelis | CPU | Bitis | Donus | Bekleme\n");
    for (i = 0; i < n; i++) {
        printf("P%-4d | %-5d | %-3d | %-5d | %-5d | %-7d\n",
               i + 1, gelis[i], cpu[i], bitis[i], donus[i], bekleme[i]);
    }
    printf("Ortalama Bekleme Suresi: %.2f\n", ort_bek);
    printf("Ortalama Donus Suresi : %.2f\n", ort_don);
    printf("Baglam Degisimi Sayisi : %d\n\n", baglam_degisimi);
}
/* Yazan: Erdem Kutlu
   Aciklama: FCFS algoritmasini calistirir. */
void fcfs(int n) {
    int zaman = 0, tamamlanan = 0, i;
    sistemi_sifirla(n, &zaman);

    while (tamamlanan < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (kalan_cpu[i] > 0 && gelis[i] <= zaman) {
                if (secilen == -1 || gelis[i] < gelis[secilen] ||
                    (gelis[i] == gelis[secilen] && i < secilen)) {
                    secilen = i;
                }
            }
        }

        if (secilen == -1) {
            int erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan_cpu[i] > 0 && (erken == -1 || gelis[i] < erken)) {
                    erken = gelis[i];
                }
            }
            gantt_ekle_bos(zaman, erken);
            zaman = erken;
        } else {
            int bas = zaman;
            zaman += kalan_cpu[secilen];
            kalan_cpu[secilen] = 0;
            bitis[secilen] = zaman;
            donus[secilen] = bitis[secilen] - gelis[secilen];
            bekleme[secilen] = donus[secilen] - cpu[secilen];
            tamamlanan++;
            gantt_ekle_surec(secilen, bas, zaman);
        }
    }
}

/* Yazan: Umut Sezer
   Aciklama: Kesintisiz SJF algoritmasini calistirir. */
void sjf(int n) {
    int zaman = 0, tamamlanan = 0, i;
    sistemi_sifirla(n, &zaman);

    while (tamamlanan < n) {
        int secilen = -1;
        for (i = 0; i < n; i++) {
            if (kalan_cpu[i] > 0 && gelis[i] <= zaman) {
                if (secilen == -1 ||
                    cpu[i] < cpu[secilen] ||
                    (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) ||
                    (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && i < secilen)) {
                    secilen = i;
                }
            }
        }

        if (secilen == -1) {
            int erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan_cpu[i] > 0 && (erken == -1 || gelis[i] < erken)) {
                    erken = gelis[i];
                }
            }
            gantt_ekle_bos(zaman, erken);
            zaman = erken;
        } else {
            int bas = zaman;
            zaman += kalan_cpu[secilen];
            kalan_cpu[secilen] = 0;
            bitis[secilen] = zaman;
            donus[secilen] = bitis[secilen] - gelis[secilen];
            bekleme[secilen] = donus[secilen] - cpu[secilen];
            tamamlanan++;
            gantt_ekle_surec(secilen, bas, zaman);
        }
    }
}

/* Yazan: Umut Sezer
   Aciklama: Round Robin algoritmasini verilen zaman dilimi (quantum) ile calistirir. */
void round_robin(int n, int quantum) {
    int zaman = 0, tamamlanan = 0, i;
    sistemi_sifirla(n, &zaman);

    while (tamamlanan < n) {
        int turda_calisan_var = 0;

        for (i = 0; i < n; i++) {
            if (kalan_cpu[i] > 0 && gelis[i] <= zaman) {
                int calisma = (kalan_cpu[i] < quantum) ? kalan_cpu[i] : quantum;
                int bas = zaman;
                zaman += calisma;
                kalan_cpu[i] -= calisma;
                turda_calisan_var = 1;
                gantt_ekle_surec(i, bas, zaman);

                if (kalan_cpu[i] == 0) {
                    bitis[i] = zaman;
                    donus[i] = bitis[i] - gelis[i];
                    bekleme[i] = donus[i] - cpu[i];
                    tamamlanan++;
                }
            }
        }

        if (!turda_calisan_var && tamamlanan < n) {
            int erken = -1;
            for (i = 0; i < n; i++) {
                if (kalan_cpu[i] > 0 && (erken == -1 || gelis[i] < erken)) {
                    erken = gelis[i];
                }
            }
            gantt_ekle_bos(zaman, erken);
            zaman = erken;
        }
    }
}
/* Yazan: Umut Sezer
   Aciklama: Surecleri bir kez okur, FCFS, SJF ve Round Robin calistirir ve karsilastirir. */
int main(void) {
    int n, quantum, i;
    double fcfs_bek, fcfs_don;
    double sjf_bek, sjf_don;
    double rr_bek, rr_don;

    printf("Surec sayisini girin (en fazla %d): ", MAX);
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX) {
        printf("Gecersiz surec sayisi.\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("P%d gelis zamani ve CPU suresi: ", i + 1);
        scanf("%d %d", &gelis[i], &cpu[i]);
    }

    printf("Round Robin zaman dilimi (quantum): ");
    scanf("%d", &quantum);
    if (quantum <= 0) {
        quantum = 1;
    }

    printf("\n=== FCFS ===\n");
    fcfs(n);
    ortalamalar(n, &fcfs_bek, &fcfs_don);
    sonuclari_yazdir(n, fcfs_bek, fcfs_don);

    printf("=== SJF ===\n");
    sjf(n);
    ortalamalar(n, &sjf_bek, &sjf_don);
    sonuclari_yazdir(n, sjf_bek, sjf_don);

    printf("=== ROUND ROBIN (q=%d) ===\n", quantum);
    round_robin(n, quantum);
    ortalamalar(n, &rr_bek, &rr_don);
    sonuclari_yazdir(n, rr_bek, rr_don);

    printf("=== KARSILASTIRMA (Ortalama Bekleme Suresi) ===\n");
    printf("FCFS: %.2f | SJF: %.2f | Round Robin: %.2f\n", fcfs_bek, sjf_bek, rr_bek);

    /* Esitlikte oncelik sirasi: FCFS -> SJF -> Round Robin */
    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: FCFS (%.2f)\n", fcfs_bek);
    } else if (sjf_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresi: SJF (%.2f)\n", sjf_bek);
    } else {
        printf("En dusuk ortalama bekleme suresi: Round Robin (%.2f)\n", rr_bek);
    }

    return 0;
}