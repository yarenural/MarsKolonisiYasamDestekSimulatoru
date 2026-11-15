
 // MARS KOLONISI YASAM DESTEK SIMULATORU

#include <stdio.h>
#include <stdlib.h>   /* rand(), srand() */
#include <time.h>     /* time() */
#include <ctype.h>    /* toupper() yani büyük harf, küçük harf farký*/

int main(void)
{
    /*  DURUM DEGISKENLERI  */
    int saglik = 100;        /* 0-100 */
    int enerji = 100;        /* 0-100 */
    int oksijen = 100;       /* 0-100 */
    int su;                  /* birim */
    int parca;               /* yedek parça sayýsý */
    int modulHasari;         /* 0-100 */
    int kilitMuhurlu = 0;    /* hava kilidi: 0 = açýk, 1 = mühürlü */
    int gun = 1;             /* oyun 1. günden baþlar */
    int tur = 0;             /* komut (tur) sayacý */

    /*  ZORLUGA BAGLI DEGERLER  */
    int firtinaTur;          /* fýrtýna kac tur sürecek */
    int firtinaHasar;        /* fýrtýnanýn bir turdaki temel hasarý */

    /*  YARDIMCI DEGISKENLER  */
    char zorluk, komut;
    int zorlukTamam;         /* zorluk doðru girildi mi? */
    int gecerli;             /* 1 ise komut çalýþtý ve tur harcandý */
    int bitti = 0;           /* 0=devam, 1=kazandi, 2=kaybetti, 3=cikis */
    int zar, esik;           /* rastgele sayý ve karþýlaþtýrýlan eþik */
    int miktar, artik, uretilen;                 /* oksijen üretimi */
    int gerekenParca, onarilan;                  /* tamir */
    int t, hasar, canEsik, hasarliTur;           /* kum fýrtýnasý */
    int baslangicSaglik, baslangicOksijen;
    char sifre, giris;                           /* hava kilidi */
    int deneme;
    int hayattaGun;

    /* Her çalýþtýrmada farklý rastgele sayýlar için */
    srand(time(NULL));

    printf("=== MARS KOLONISI YASAM DESTEK SIMULATORU ===\n");
    printf("Hedef: Kurtarma ekibi gelene kadar 15 gun hayatta kal!\n\n");

    /*  ZORLUK SEÇÝMÝ (switch-case)  */
    do {
        zorlukTamam = 1;
        printf("Zorluk seciniz (K: Kolay, N: Normal, Z: Zor): ");
        zorluk = 'K';                 /* girdi sonu gelirse Kolay seçilir */
        scanf(" %c", &zorluk);

        switch (zorluk) {
        case 'k': case 'K':           /* kolay= kaynak bol, fýrtýna hafif */
            su = 40; parca = 4; modulHasari = 0;
            firtinaTur = 3; firtinaHasar = 4;
            break;
        case 'n': case 'N':           /* normal */
            su = 30; parca = 3; modulHasari = 10;
            firtinaTur = 5; firtinaHasar = 6;
            break;
        case 'z': case 'Z':           /* zor= az su, aðýr fýrtýna */
            su = 20; parca = 2; modulHasari = 20;
            firtinaTur = 7; firtinaHasar = 9;
            break;
        default:
            printf("Gecersiz zorluk seviyesi! Tekrar deneyin.\n");
            zorlukTamam = 0;          /* döngü baþa döner */
        }
    } while (zorlukTamam == 0);

    printf("\nKomutlar: G:Kesif O:Oksijen uret T:Tamir D:Durum U:Uyu K:Kum firtinasi H:Hava kilidi Q:Cikis\n");

    /*  ANA OYUN DÖNGÜSÜ (do-while)  */
    do {
        gecerli = 0;   /* her turun baþýnda "tur harcanmadi" kabul edilir */

        printf("\n[Gun %d/15 | Tur %d | Saglik %d | Enerji %d | Oksijen %d | Su %d | Parca %d | Hasar %d]\n",
               gun, tur, saglik, enerji, oksijen, su, parca, modulHasari);
        printf("Komut > ");
        komut = 'Q';                  /* girdi sonu gelirse çýkýþ yapýlýr */
        scanf(" %c", &komut);

        /*  KOMUT SÝSTEMÝ (switch-case, fall-through)  */
        switch (komut) {

        /*  G: KEÞÝF  */
        case 'g': case 'G':
            if (enerji < 15) {
                printf("Yetersiz enerji! Kesif icin 15 enerji gerekir. Komut iptal.\n");
            } else {
                enerji -= 15;
                oksijen -= 10;
                printf("Kesfe ciktin. Enerji -15, Oksijen -10\n");

                /* 1) Yaralanma kontrolü: zar < 10 VEYA hasar > 70 */
                zar = rand() % 100;
                printf("Yaralanma kontrolu -> Zar: %d / Esik: 10\n", zar);
                if (zar < 10 || modulHasari > 70) {
                    saglik -= 10;
                    printf("Yaralandin! Saglik -10\n");
                }

                /* 2) Eþik: enerji VE oksijen iyiyse yüksek, deðilse düþük */
                if (enerji > 40 && oksijen > 30) {
                    esik = 50;
                } else {
                    esik = 25;
                }

                /* 3) Sonuç: su / yedek parça / eli boþ (3 farkli sonuc) */
                zar = rand() % 100;
                if (zar < esik) {
                    su += 10;
                    printf("Zar: %d / Esik: %d -> BASARILI. Buzul buldun! Su +10\n", zar, esik);
                } else if (zar < esik + 20) {
                    parca += 1;
                    printf("Zar: %d / Esik: %d -> BASARISIZ (su yok) ama enkazdan yedek parca buldun! Parca +1\n", zar, esik);
                } else {
                    printf("Zar: %d / Esik: %d -> BASARISIZ. Eli bos dondun.\n", zar, esik);
                }
                gecerli = 1;
            }
            break;

        /*  O: OKSIJEN ÜRET  */
        case 'o': case 'O':
            if (enerji < 10) {
                printf("Yetersiz enerji! Oksijen uretimi icin 10 enerji gerekir. Komut iptal.\n");
            } else if (su < 2) {
                printf("Yeterli su yok! En az 2 birim gerekir. Komut iptal.\n");
            } else {
                printf("Elinde %d su var. Kac birim su kullanilsin? ", su);
                miktar = 0;
                scanf("%d", &miktar);

                if (miktar < 2 || miktar > su) {
                    printf("Gecersiz miktar! (2 ile %d arasinda olmali.) Komut iptal.\n", su);
                } else {
                    artik = miktar % 2;               /* tek sayýysa 1 su artar */
                    uretilen = (miktar - artik) / 2 * 3;   /* 2 su -> 3 oksijen */
                    su -= (miktar - artik);
                    oksijen += uretilen;
                    enerji -= 10;
                    printf("%d oksijen uretildi. Enerji -10. Artik su: %d\n", uretilen, artik);
                    gecerli = 1;
                }
            }
            break;

        /*  T: TAMÝR  */
        case 't': case 'T':
            if (parca < 1) {
                printf("Yedek parca yok, tamir yapilamaz!\n");
            } else if (modulHasari == 0) {
                printf("Modulde hasar yok, tamire gerek yok.\n");
            } else if (enerji < 10) {
                printf("Yetersiz enerji! Tamir icin 10 enerji gerekir. Komut iptal.\n");
            } else {
                /* Hasar seviyesine göre 3 kademe */
                if (modulHasari <= 30) {
                    printf("Hasar HAFIF. ");
                    gerekenParca = 1;
                    onarilan = 15;
                } else if (modulHasari <= 70) {
                    printf("Hasar ORTA. ");
                    gerekenParca = 2;
                    onarilan = 30;
                } else {
                    printf("Hasar AGIR. ");
                    gerekenParca = 3;
                    onarilan = 45;
                }
                /* Parça yetmiyorsa elindeki kadarla, orantýlý onarým yapýlýr */
                if (parca < gerekenParca) {
                    onarilan = onarilan * parca / gerekenParca;
                    gerekenParca = parca;
                }
                parca -= gerekenParca;
                modulHasari -= onarilan;
                enerji -= 10;
                printf("%d parca harcandi, hasar -%d, enerji -10\n", gerekenParca, onarilan);
                gecerli = 1;
            }
            break;

        /*  D: DURUM RAPORU (tur harcamaz)  */
        case 'd': case 'D':
            printf("\n--- DURUM RAPORU ---\n");
            printf("Gun: %d/15   Tur: %d\n", gun, tur);
            printf("Saglik: %d   Enerji: %d   Oksijen: %d\n", saglik, enerji, oksijen);
            printf("Su: %d   Yedek parca: %d   Modul hasari: %d\n", su, parca, modulHasari);
            printf("Hava kilidi: %s\n", kilitMuhurlu == 1 ? "MUHURLU" : "ACIK");
            /* Kritik degerler icin ayri ayri uyari */
            if (oksijen < 25) {
                printf("UYARI: Oksijen kritik seviyede!\n");
            }
            if (saglik < 30) {
                printf("UYARI: Saglik kritik seviyede!\n");
            }
            if (enerji < 20) {
                printf("UYARI: Enerji kritik seviyede!\n");
            }
            if (modulHasari > 70) {
                printf("UYARI: Modul hasari kritik seviyede!\n");
            }
            /* Hepsi güvenliyse tek koþulda (&&) normal mesaji */
            if (oksijen >= 25 && saglik >= 30 && enerji >= 20 && modulHasari <= 70) {
                printf("TUM SISTEMLER NORMAL\n");
            }
            break;

        /*  U: UYU / DÝNLEN  */
        case 'u': case 'U':
            enerji += 20;
            oksijen -= 3;             /* dinlenirken de oksijen harcanýr */
            if (oksijen < 20) {
                /* oksijen az= saglik artmaz, azalir */
                saglik -= 5;
                printf("Oksijen cok dusuk! Nefes alamiyorsun. Enerji +20, Oksijen -3, Saglik -5\n");
            } else {
                saglik += 10;
                printf("Dinlendin. Enerji +20, Oksijen -3, Saglik +10\n");
                if (enerji > 100) {   /* ic ice if */
                    printf("(Enerji deposu doldu.)\n");
                }
            }
            gecerli = 1;
            break;

        /*  K: KUM FIRTINASI (for dongusu)  */
        case 'k': case 'K':
            if (enerji < 10) {
                printf("Yetersiz enerji! Siginmak icin 10 enerji gerekir. Komut iptal.\n");
            } else {
                enerji -= 10;
                baslangicSaglik = saglik;
                baslangicOksijen = oksijen;
                hasarliTur = 0;
                printf("KUM FIRTINASI basladi! (%d tur, enerji -10)\n", firtinaTur);

                for (t = 1; t <= firtinaTur; t++) {
                    zar = rand() % 100;

                    /* Çift numaralý turlarda rüzgar þiddetlenir: hasar 2 kat */
                    hasar = firtinaHasar;
                    if (t % 2 == 0) {
                        hasar = hasar * 2;
                    }

                    /* Oyuncu zayýfsa can kaybý ihtimali artar */
                    canEsik = 25;
                    if (enerji < 30 || modulHasari > 50) {
                        canEsik = 35;
                    }

                    printf("Tur %d | Zar: %d / Esik: %d -> ", t, zar, canEsik);

                    if (zar < canEsik) {
                        saglik -= hasar;
                        hasarliTur++;
                        printf("Savruldun! Saglik -%d\n", hasar);
                    } else if (zar < 50) {
                        /* Oksijen sýzýntýsý: kilit muhurluyse bu tur atlanir */
                        if (kilitMuhurlu == 1) {
                            printf("Oksijen sizintisi, ama hava kilidi muhurlu. Atlandi.\n");
                            continue;
                        }
                        oksijen -= hasar;
                        hasarliTur++;
                        printf("Oksijen sizintisi! Oksijen -%d\n", hasar);
                    } else if (zar < 70) {
                        modulHasari += hasar;
                        hasarliTur++;
                        printf("Modul hasar gordu! Hasar +%d\n", hasar);
                    } else {
                        printf("Siginakta korundun, zarar yok.\n");
                    }

                    /* Saðlýk veya oksijen bittiyse fýrtýna anýnda durur */
                    if (saglik <= 0 || oksijen <= 0) {
                        printf("Kritik seviye! Firtina sirasinda hayati degerler bitti.\n");
                        break;
                    }
                }

                /* Fýrtýna özeti (0'in altina inmiþ deðerleri düzelt) */
                if (saglik < 0) {
                    saglik = 0;
                }
                if (oksijen < 0) {
                    oksijen = 0;
                }
                printf("--- Firtina ozeti: %d turda hasar alindi, %d saglik ve %d oksijen kaybedildi ---\n",
                       hasarliTur, baslangicSaglik - saglik, baslangicOksijen - oksijen);
                gecerli = 1;
            }
            break;

        /*  H: HAVA KÝLÝDÝ ÞÝFRESÝ (do-while)  */
        case 'h': case 'H':
            if (kilitMuhurlu == 1) {
                printf("Hava kilidi zaten muhurlu.\n");
            } else if (enerji < 5) {
                printf("Yetersiz enerji! Komut iptal.\n");
            } else {
                /* Þifre sabit degil, gün sayýsýndan türetilir (gun 1 ise 'B') */
                sifre = 'A' + (gun % 26);
                deneme = 0;
                printf("Ipucu: Sifre, alfabede A harfinden bugunun gun sayisi kadar ilerideki harftir.\n");

                do {
                    printf("Sifre harfi (en fazla 3 deneme): ");
                    giris = '?';
                    scanf(" %c", &giris);
                    giris = toupper(giris);       /* küçük harf de kabul */
                    deneme++;

                    if (giris != sifre) {
                        enerji -= 5;
                        if (giris < sifre) {
                            printf("Yanlis! Ileri git. Enerji -5\n");
                        } else {
                            printf("Yanlis! Geri git. Enerji -5\n");
                        }
                    }
                } while (giris != sifre && deneme < 3);   /* yanlýþ VE hak var */

                if (giris == sifre) {
                    kilitMuhurlu = 1;
                    printf("Sifre dogru! Hava kilidi muhurlendi.\n");
                } else {
                    modulHasari += 20;
                    printf("3 deneme basarisiz! Kilit zarar gordu. Modul hasari +20\n");
                }
                gecerli = 1;
            }
            break;

        /*  Q= ÇIKIÞ  */
        case 'q': case 'Q':
            bitti = 3;
            break;

        /*  TANIMSIZ KOMUT: tur harcanmaz  */
        default:
            printf("Tanimsiz komut! (G, O, T, D, U, K, H, Q) Tur harcanmadi.\n");
        }

        /* DEGERLERI 0-100 ARALIGINDA TUTMA */
        if (saglik < 0)      saglik = 0;
        if (saglik > 100)    saglik = 100;
        if (enerji < 0)      enerji = 0;
        if (enerji > 100)    enerji = 100;
        if (oksijen < 0)     oksijen = 0;
        if (oksijen > 100)   oksijen = 100;
        if (modulHasari < 0)   modulHasari = 0;
        if (modulHasari > 100) modulHasari = 100;

        /*  ZAMAN  */
        if (gecerli == 1) {
            tur++;
            if (tur % 3 == 0) {               /* her 3 turda bir yeni gün */
                gun++;
                oksijen -= 8;
                printf(">>> Yeni gun basladi: Gun %d. Oksijen -8.", gun);
                if (modulHasari > 70) {
                    saglik -= 5;
                    printf(" Modul hasari yuksek, Saglik -5.");
                }
                printf("\n");
                if (saglik < 0)  saglik = 0;
                if (oksijen < 0) oksijen = 0;
            }
        }

        /*  OYUN SONU KONTROLÜ  */
        if (bitti == 0) {
            if (saglik <= 0 || oksijen <= 0) {
                bitti = 2;                    /* kaybetti */
            } else if (gun > 15) {
                bitti = 1;                    /* 15 gün tamamlandý= kazandý */
            }
        }

    } while (bitti == 0);

    /*  SONUÇ RAPORU  */
    hayattaGun = gun - 1;                     /* tamamlanan gün sayýsý */

    printf("\n< SONUC RAPORU >\n");
    if (bitti == 1) {
        printf("Kurtarma ekibi geldi! OYUNU KAZANDIN!\n");
    } else if (bitti == 2) {
        printf("Hayatta kalamadin. OYUNU KAYBETTIN.\n");
    } else {
        printf("Simulasyondan cikildi.\n");
    }
    printf("Zorluk            : %c\n", toupper(zorluk));
    printf("Hayatta kalinan   : %d gun\n", hayattaGun);
    printf("Toplam tur        : %d\n", tur);
    printf("Saglik            : %d\n", saglik);
    printf("Enerji            : %d\n", enerji);
    printf("Oksijen           : %d\n", oksijen);
    printf("Su                : %d\n", su);
    printf("Yedek parca       : %d\n", parca);
    printf("Modul hasari      : %d\n", modulHasari);
    printf("PUAN = (gun x 100) + saglik + oksijen - hasar = %d\n",
           hayattaGun * 100 + saglik + oksijen - modulHasari);

    return 0;
}
