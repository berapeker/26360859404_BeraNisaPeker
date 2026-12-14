#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* Ortak ve yrdimci fonksiyon bildirimleri */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis);
void tutanakBaslikYazdir(const char *muhendisAd, const char *sicilNo, const char *deneyAdi);
void sonuclariYazdir(const char * const *malzemeler, const double *sonuclar, const char *sembol, const char *birim, int ondalik);
void ozetYazdir(const char * const *malzemeler, const double *sonuclar,const char *birim, int ondalik);
void tamponTemizle(void);

/* 9 deney fonksiyonu bildirimleri */
void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *muhendisAd,const char *sicilNo);
void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo);
void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *muhendisAd, const char *sicilNo);
void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *muhendisAd, const char *sicilNo);
void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *muhendisAd, const char *sicilNo);
void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *muhendisAd, const char*sicilNo);
void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *muhendisAd, const char *sicilNo);
void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo);
void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo);

int main(void) {
    /*Bolum 2.0 ve 3.1: 0 Aluminyum... 7 Cam sirasiyla paralel diziler*/
    const char *malzemeler[MALZEME_SAYISI] = {
         "Aluminyum","Bakýr","Demir","Gumus",
         "Altýn","Kursun","Titanyum","Cam"
    };
    const double ozgulIsi[MALZEME_SAYISI] = {
        900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0
    };
    const double ozkutle[MALZEME_SAYISI] = {
        2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0
    };
    const double uzamaKatsayisi[MALZEME_SAYISI] = {
        23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6
    };
    const double isiIletkenligi[MALZEME_SAYISI] = {
        237.0, 401.0, 429.0, 318.0, 35.0, 22.0, 1.0
    };

    char muhendisAd[100];
    char sicilNo[50];
    int secim = -1;
    int yapilanDeneySayisi = 0;

    printf("============================================================\n");
    printf("   MALZEME LABORATUVARI ISIL DENEY SIMULASYON SISTEMI\n");
    printf("============================================================\n");
    printf("Muhendis Adi Soyadi : ");
    if (fgets(muhendisAd, sizeof(muhendisAd), stdin) !=NULL) {
    *(muhendisAd + strcspn(muhendisAd, "\r\n")) = '\0';
    }

    printf("(Laboratuvar Sicil No: ");
    if (fgets(sicilNo, sizeof(sicilNo), stdin) != NULL) {
        *(sicilNo + strcspn(sicilNo, "\r\n")) = '\0';
    }

    while (1) {
        printf("\n------------------------DENEY MENUSU ----------------------\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge (Kalorimetre) Deneyi\n");
        printf("0. Cikis\n");
        printf("-------------------------------------------------------------\n");
        printf("Seciminiz (0-9):");

        if(scanf("%d", &secim) !=1) {
           printf("[UYARI] Gecersiz giris! Lutfen 0 ile 9 arasinda bir tam sayi giriniz.\n");
           tamponTemizle();
           continue;
        }
        tamponTemizle();

        if(secim == 0){
           printf("\n==============================================================\n");
           printf("OTURUM OZETI\n");
           printf("Muhendis             :%s (Sicil No: %s)\n", muhendisAd, sicilNo);
           printf("Yapilan Deney Sayisi :%d\n", yapilanDeneySayisi);
           printf("Program sonlandirildi.\n");
           printf("============================================================\n");
           break;
       }

       if(secim < 0 || secim > 9) {
          printf("[UYARI] Menu disi secim (%d)! Lutfen 0-9 arasinda bir secim yapiniz.\n", secim);
          continue;
       }

       switch (secim) {
           case 1:
               deney1_IsiMiktari(malzemeler, ozgulIsi, muhendisAd, sicilNo);
               break;
           case 2:
               deney2_SicaklikDegisimi(malzemeler, ozgulIsi, muhendisAd, sicilNo);
               break;
           case 3:
               deney3_KutleOlcumu(malzemeler, ozkutle, muhendisAd, sicilNo);
               break;
           case 4:
               deney4_IsiSigasi(malzemeler, ozkutle, ozgulIsi, muhendisAd, sicilNo);
               break;
           case 5:
               deney5_BoycaUzama(malzemeler, uzamaKatsayisi, muhendisAd, sicilNo);
               break;
           case 6:
               deney6_HacimceGenlesme(malzemeler, uzamaKatsayisi, muhendisAd, sicilNo);
               break;
           case 7:
               deney7_IsiIletimi(malzemeler, isiIletkenligi, muhendisAd, sicilNo);
               break;
           case 8:
               deney8_IsiticiSuresi(malzemeler, ozgulIsi, muhendisAd, sicilNo);
               break;
           case 9:
               deney9_IsilDenge(malzemeler, ozgulIsi, muhendisAd, sicilNo);
               break;
       }
       yapilanDeneySayisi++;
    }

    return 0;
}

void tamponTemizle(void) {
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void tutanakBaslikYazdir(const char *muhendisAd, const char *sicilNo, const char *deneyAdi) {
    printf("\n===========================================================\n");
    printf("                       DENEY TUTANAGI\n");
    printf("===========================================================\n");
    printf("Muhendis : %s\n", muhendisAd);
    printf("Sicil No : %s\n", sicilNo);
    printf("%s\n", deneyAdi);
    printf("------------------------------------------------------------\n");
}

/*Bolum 3.2: Isaretli karsilastirma, esitlik durumunda kucuk indis oncelikli */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for (i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {

        }
    }
}

void sonuclariYazdir(const char * const *malzemeler, const double *sonuclar, const char *sembol, const char *birim, int ondalik){
    int i;
    for (i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s : %s = %.*f %s\n", *(malzemeler + i), sembol, ondalik, *(sonuclar + i), birim);
    }
}

void ozetYazdir(const char * const *malzemeler, const double *sonuclar, const char *birim, int ondalik) {
    int maxIndis = 0;
    int minIndis = 0;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);
    printf("-------------------------------------------------------------\n");
    printf("En yuksek  : %s  (%.*f %s)\n", *(malzemeler + maxIndis), ondalik, *(sonuclar + maxIndis),birim);
    printf("En dusuk   : %s  (%.*f %s)\n", *(malzemeler + minIndis), ondalik, *(sonuclar + minIndis),birim);
    printf("=============================================================\n");
}

/* 1. Isi Miktari Deneyi: Q = m * c * deltaT */
void deney1_IsiMiktari(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo) {
    double m, deltaT;
    char baslik[140];
    int i;

    printf("Cismin kutlesini giriniz (m, kg): ");
    scanf("%lf", &m);
    tamponTemizle();
    m = (m < 0.0) ? -m : m;

    printf("Sicaklik degisimi giriniz (deltaT, C): ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = m * (*(c + i)) * deltaT;

    }

    sprintf(baslik, "Deney 1 : Isi Miktari (m = %.2f kg, deltaT = %.2f C)", m, deltaT);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "Q", "J", 2);

    if (deltaT < 0.0) {
        printf("Yorum       : deltaT negatif oldugu icin cisim isi verdi.\n");
    } else if (deltaT > 0.0) {
        printf("Yorum       : deltaT pozitif oldugu icin cisim isi aldi.\n");
    } else {
        printf("Yorum       : Sicaklik degisimi sifir, isi alisverisi yok.\n");
    }

    ozetYazdir(malzemeler, sonuclar, "J", 2);
    free(sonuclar);
}

/*2. Sicaklik Degisimi Deneyi: deltaT = Q / (m *c) */
void deney2_SicaklikDegisimi(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo) {
   double Q, m;
   char baslik[140];
   int i;

   printf("Cisme verilen isi miktarini giriniz (Q, J): ");
   scanf("%lf", &Q);
   tamponTemizle();

   do{
     printf("Cismin kutlesini giriniz (m, kg, 0 olamaz): ");
     scanf("%lf", &m);
     tamponTemizle();
     m = (m < 0.0) ? -m : m;
     if (m == 0.0) {
        printf("[UYARI] Kutle sifir olamaz! Lutfen kutleyi yeniden giriniz.\n");
     }
   } while (m == 0.0);

   double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
   if (sonuclar == NULL) {
       printf("[HATA] Bellek ayrilamadi!\n");
       return;
   }

   for (i = 0; i < MALZEME_SAYISI; i++){
       *(sonuclar + i) = Q / (m * (*(c + i)));
   }

   sprintf(baslik, "Deney 2 : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)", Q, m);
   tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
   sonuclariYazdir(malzemeler, sonuclar, "deltaT", "C", 2);
   printf("Yorum      : Ozgul isisi kucuk olan malzemelerde sicaklik degisimi daha buyuktur.\n");
   ozetYazdir(malzemeler, sonuclar, "c", 2);
   free(sonuclar);
}

/* 3. Kutle Olcum Deneyi: m = rho * V */
void deney3_KutleOlcumu(const char * const *malzemeler, const double *rho, const char *muhendisAd, const char *sicilNo) {
    double V;
    char baslik[140];
    int i;

    printf("Numunenin hacmini giriniz (V, m^3): ");
    scanf("%lf", &V);
    tamponTemizle();
    V = (V < 0.0) ? -V : V;

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilmadi!\n");
        return;
    }

    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * V;
    }

    sprintf(baslik, "Deney 3 : Kutle Olcum Deneyi (V = %.2f m^3)", V);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "m", "kg", 2);
    printf("Yorum      : Ayný hacimde ozkutlesi yuksek malzemenin kutlesi daha fazladir.\n");
    ozetYazdir(malzemeler, sonuclar, "kg", 2);
    free(sonuclar);
}

/*4. Isi Sigasi Deneyi: kutle = rho * V, C = kutle * c */
void deney4_IsiSigasi(const char * const *malzemeler, const double *rho, const double *c, const char *muhendisAd, const char *sicilNo) {
    double V, kutle;
    char baslik[140];
    int i;

    printf("Numunenin hacmini giriniz (V, m^3): ");
    scanf("%lf, &V");
    tamponTemizle();
    V = (V < 0.0) ? -V : V;

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadý!\n");
        return;
    }

    for ( i = 0; i < MALZEME_SAYISI; i++) {
        kutle = (*(rho + i)) * V;
        *(sonuclar + i) = kutle * (*(c + i));
    }

    sprintf(baslik, "Deney 4 : Isi Sigasi Deneyi (V = %.2f m^3)", V);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "C", "J/K", 2);
    printf("Yorum      : Numunenin sicakligini 1 K artirmak icin gereken toplam isidir.\n");
    ozetYazdir(malzemeler, sonuclar, "J/K", 2);
    free(sonuclar);
}

/* 5. Boyca Uzama Deneyi: deltaL (mm, 2 basamak, diziye yazilir), L (m, 6 basamak) */

void deney5_BoycaUzama(const char * const *malzemeler, const double *alpha, const char *muhendisAd, const char *sicilNo) {
    double L0, deltaT, deltaL_m, sonBoy_m;
    char baslik[140];
    int i;

    printf("Cubugun ilk boyunu giriniz (L0, m): ");
    scanf("%lf", &L0);
    tamponTemizle();
    L0 = (L0 < 0.0) ? -L0 : L0;

    printf("Sicaklik degisimini giriniz (deltaT, c): ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    sprintf(baslik, "Deney 5 : Boyca Uzama Deneyi (L0 = %.2f m, deltaT = %.2f C)", L0, deltaT);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);

    for(i = 0; i < MALZEME_SAYISI; i++) {
        deltaL_m = L0 * (*(alpha + i)) * deltaT;
        *(sonuclar + i) = deltaL_m * 1000.0;
        sonBoy_m = L0 + deltaL_m;
        printf("%-10s : deltaL = %.2f mm | L = %.6f m\n",
               *(malzemeler + i), *(sonuclar + i), sonBoy_m);
    }

    printf("Yorum      : Boyca uzama katsayisi buyuk olan malzemede boy degisimi daha fazladir.\n");
    ozetYazdir(malzemeler, sonuclar, "mm", 2);
    free(sonuclar);
}

/* 6. Hacimce Genlesme Deneyi: deltaV = V0 * (3 * alpha) * deltaT (cm^3) */
void deney6_HacimceGenlesme(const char * const *malzemeler, const double *alpha, const char *muhendisAd, const char *sicilNo){
    double V0, deltaT;
    char baslik[140];
    int i;

    printf("Cismin ilk hacmini giriniz (V0, m^3): ");
    scanf("%lf", &V0);
    tamponTemizle();
    V0 = ( V0 < 0.0) ? -V0 : V0;


    printf("Sicaklik degisimini giriniz (deltaT, C): ");
    scanf("%lf", &deltaT);
    tamponTemizle();

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for(i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = V0 * (3.0 * (*(alpha + i))) * deltaT * 1000000.0;
    }

    sprintf(baslik, "Deney 6 : Hacimce Genlesme Deneyi (V0 = %.2f m^3, deltaT = %.2f C)", V0, deltaT);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "deltaV", "cm^3", 2);
    printf("Yorum      : Izotrop katilarda hacimce genlesme katsayisi yaklasik 3*alpha alinir.\n");
    ozetYazdir(malzemeler, sonuclar, "cm^3", 2);
    free(sonuclar);
}

/* 7. Isi Iletimi Deneyi: P = k * A * (T1 - T2) / d (W) */
void deney7_IsiIletimi(const char * const *malzemeler, const double *k, const char *muhendisAd, const char *sicilNo) {
    double A, d, T1, T2;
    char baslik[140];
    int i;

    printf("Levhanin alanini giriniz (A, m^2): ");
    scanf("%lf, &A");
    tamponTemizle();
    A = (A < 0.0) ? -A : A;

    do {
        printf("Levhanin kalinligini giriniz (d, m, 0 olamaz): ");
        scanf("%lf", &d);
        tamponTemizle();
        d = (d < 0.0) ? -d : d;
        if (d == 0.0) {
            printf("[UYARI] Kalinlik sifir olamaz! Lutfen kalinligi yeniden giriniz.\n");
        }
    } while (d == 0.0);

    printf("Sicak tarafinda sicakligini giriniz (T1, C): ");
    scanf("%lf", &T1);
    tamponTemizle();

    printf("Soguk tarafindan sicakligini giriniz (T2, C): ");
    scanf("%lf", &T2);
    tamponTemizle();

    double *sonuclar = (double*)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    for(i = 0; i < MALZEME_SAYISI; i++){
        *(sonuclar + i) = ((*(k + i)) * A *(T1 - T2)) / d;
    }

    sprintf(baslik, "Deney 7 : Isi Iletimi Deneyi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)", A, d, T1, T2);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "p", "W", 2);
    printf("Yorum      : Isi iletkenligi yuksek malzemeler birim zamanda daha fazla isi aktarir.\n");
    ozetYazdir(malzemeler, sonuclar, "W", 2);
    free(sonuclar);
}

/* 8. Isitici Suresi Deneyi: t = (m * c * deltaT) / P (s ve dk:sn) */
void deney8_IsiticiSuresi(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo) {
    double m, deltaT, P;
    char baslik[140];
    int i, toplamSn, dk, sn;

    printf("Cismin kutlesini giriniz (m, kg): ");
    scanf("%lf", &m);
    tamponTemizle();
    m = (m < 0.0) ? -m : m;

    do {
        printf("Istenen sicaklik artisini giriniz (deltaT >= 0, C): ");
        scanf("%lf", &deltaT);
        tamponTemizle();
        if (deltaT < 0.0) {
            printf("[UYARI] Isitici sogutma yapamaz! deltaT negatif olamaz, yeniden giriniz.\n");
        }
    } while (deltaT < 0.0);

    do {
        printf("Isiticinin gucunu giriniz (P, W, 0 olamaz): ");
        scanf("%lf", &P);
        tamponTemizle();
        P = (P < 0.0) ? -P : P;
        if (P == 0.0) {
            printf("[UYARI] Guc sifir olamaz! Lutfen gucu yeniden giriniz.\n");
        }
    } while (P == 0.0);

    double *sonuclar = (double*)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi!\n");
        return;
    }

    sprintf(baslik, "Deney 8 : Isitici Suresi Deneyi (m = %.2f kg, deltaT = %.2f C, P = %.2f W)", m, deltaT, P);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);

    for(i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (m * (*(c + i)) * deltaT) / P;
        toplamSn = (int)(*(sonuclar + i) + 0.5);
        dk = toplamSn / 60;
        sn = toplamSn % 60;
        printf("%-10s : t = %.2f s (%02:%02d dk:sn)\n",
               *(malzemeler + i), *(sonuclar + i), dk, sn);
    }

    printf("Yorum      : Ozgul isisi buyuk olan malzemelerin isitilmasi daha uzun sure alinir.\n");
    ozetYazdir(malzemeler, sonuclar, "s", 2);
    free(sonuclar);
}

/* 9. Isil Denge (Kalorimetre) Deneyi */
void deney9_IsilDenge(const char * const *malzemeler, const double *c, const char *muhendisAd, const char *sicilNo) {
    double m1, T1, m2, T2;
    char baslik[140];
    int i;

    do {
        printf("Malzeme kutlesini giriniz (m1, kg): ");
        scanf("lf", &m1);
        tamponTemizle();
        m1 = (m1 < 0.0) ? -m1 : m1;

        printf("Su utlesini giriniz (m2, kg): ");
        scanf("%lf", &m2);
        tamponTemizle();
        m2 = (m2 < 0.0) ? -m2 : m2;

        if (m1 == 0.0 && m2 == 0.0) {
            printf("[UYARI] m1 ve m2 birlikte sifir olamaz! Iki degeri yeniden giriniz.\n");
        }
    } while (m1 == 0.0 && m2 == 0.0);

    printf("Malzemenin ilk sicakligini giriniz (T1, C): ");
    scanf("%lf", &T1);
    tamponTemizle();

    printf("Malzemenin ilk sicakligini giriniz (T2, C): ");
    scanf("%lf", &T2);
    tamponTemizle();

    double *sonuclar = (double *)malloc((size_t)MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("[HATA] Bellek ayrilamadi\n");
        return;
    }
    for (i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (m1 * (*(c + i)) * T1 + m2 * C_SU * T2) / (m1 * (*(c + i)) + m2 * C_SU);
    }

    sprintf(baslik, "Deney 9  : Isil Denge Deneyi (m1=%.2f kg, T1=%.2f C, m2=%.2f kg, T2=%.2f C)", m1, T1, m2, T2);
    tutanakBaslikYazdir(muhendisAd, sicilNo, baslik);
    sonuclariYazdir(malzemeler, sonuclar, "T_son", "C", 2);

    if (T1 > T2) {
        printf("Yorum      : malzeme isi verdi, su isi aldi\n");
    } else if (T1 < T2) {
        printf("Yorum      : su isi verdi, malzeme isi aldi\n");
    } else {
        printf("Yorum      : isi alisverisi olmadi\n");
    }
    ozetYazdir(malzemeler, sonuclar, "C", 2);
    free(sonuclar);
}












































