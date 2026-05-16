#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DOSYA_YOLU "kutuphane.txt"

typedef struct Kitap {
    char isbn[20];
    char ad[100];
    char yazar[100];
    char yayinevi[50];
    int yayinyili;
    int stok;
    char konum[20];
    int oduncSayisi;
    struct Kitap* sonraki; 
} Kitap;

typedef struct Odunc {
    char isbn[20];
    char kullaniciId[20];
    char iadeTarihi[15];
    int gecikmeGun;
    struct Odunc* sonraki;
} Odunc;

typedef struct Kullanici {
    char id[20];
    char sifre[20];
    char rol[20]; 
} Kullanici;

Kitap* kutuphaneHafiza = NULL;
Odunc* oduncListesi = NULL;
Kullanici aktifKullanici;

void dosyadanYukle();
void dosyayaKaydet();
void kitapEkle();
void kitapGuncelle();
void kitapSil();
void kitapListele();
void kitapAraGelismiş();
void oduncAl();
void iadeEt();
void raporlama();
int girisYap();
void menu();

int main() {
    dosyadanYukle();
    if (girisYap()) {
        menu();
    }
    dosyayaKaydet();
    return 0;
}

int girisYap() {
    char id[20], sifre[20];
    printf("=== KUTUPHANE SISTEMI GIRIS ===\n");
    printf("Kullanici ID: "); scanf("%s", id);
    printf("Sifre: "); scanf("%s", sifre);

    if (strcmp(id, "admin") == 0 && strcmp(sifre, "123") == 0) {
        strcpy(aktifKullanici.id, id);
        strcpy(aktifKullanici.rol, "Yonetici");
        return 1;
    } else if (strcmp(id, "personel") == 0 && strcmp(sifre, "456") == 0) {
        strcpy(aktifKullanici.id, id);
        strcpy(aktifKullanici.rol, "Personel");
        return 1;
    } else if (strcmp(id, "ogrenci") == 0 && strcmp(sifre, "789") == 0) {
        strcpy(aktifKullanici.id, id);
        strcpy(aktifKullanici.rol, "Ogrenci");
        return 1;
    } else {
        printf("\nGiris basarisiz! (Yonetici: admin/123, Personel: personel/456, Ogrenci: ogrenci/789)\n");
        return 0;
    }
}

void menu() {
    int secim;
    do {
        printf("\n--- [%s Paneli - ID: %s] ---\n", aktifKullanici.rol, aktifKullanici.id);
        
        if (strcmp(aktifKullanici.rol, "Yonetici") == 0) {
            printf("1. Yeni Kitap Ekle\n");
            printf("2. Kitap Guncelle (Stok/Konum)\n");
            printf("3. Kitap Sil\n");
            printf("4. Tum Kitaplari Listele\n");
            printf("5. Gelismis Kitap Ara ve Filtrele\n");
            printf("6. Kitap Odunc Al\n");
            printf("7. Kitap Iade Et\n");
            printf("8. Raporlama ve Istatistikler\n");
        } else if (strcmp(aktifKullanici.rol, "Personel") == 0) {
            printf("1. Yeni Kitap Ekle\n");
            printf("2. Kitap Guncelle (Stok/Konum)\n");
            printf("4. Tum Kitaplari Listele\n");
            printf("5. Gelismis Kitap Ara ve Filtrele\n");
            printf("6. Kitap Odunc Al\n");
            printf("7. Kitap Iade Et\n");
        } else if (strcmp(aktifKullanici.rol, "Ogrenci") == 0) {
            printf("4. Tum Kitaplari Listele\n");
            printf("5. Gelismis Kitap Ara ve Filtrele\n");
            printf("6. Kitap Odunc Al\n");
            printf("7. Kitap Iade Et\n");
        }
        printf("0. Kaydet ve Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        if (strcmp(aktifKullanici.rol, "Ogrenci") == 0 && (secim == 1 || secim == 2 || secim == 3 || secim == 8)) {
            printf("\nbu islem icin yetkiniz yok!\n");
            continue;
        }
        if (strcmp(aktifKullanici.rol, "Personel") == 0 && (secim == 3 || secim == 8)) {
            printf("\nbu islem icin yetkiniz yok!\n");
            continue;
        }

        switch(secim) {
            case 1: kitapEkle(); break;
            case 2: kitapGuncelle(); break;
            case 3: kitapSil(); break;
            case 4: kitapListele(); break;
            case 5: kitapAraGelismiş(); break;
            case 6: oduncAl(); break;
            case 7: iadeEt(); break;
            case 8: raporlama(); break;
            case 0: printf("Veriler guncelleniyor...\n"); break;
            default: printf("Gecersiz secim!\n");
        }
    } while(secim != 0);
}

void kitapEkle() {
    Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
    printf("\nISBN: "); scanf("%s", yeni->isbn);
    printf("Kitap Adi: "); scanf(" %[^\n]s", yeni->ad);
    printf("Yazar: "); scanf(" %[^\n]s", yeni->yazar);
    printf("Yayinevi: "); scanf(" %[^\n]s", yeni->yayinevi);
    printf("Yayin Yili: "); scanf("%d", &yeni->yayinyili);
    printf("Stok: "); scanf("%d", &yeni->stok);
    printf("Konum (Raf No): "); scanf("%s", yeni->konum);
    yeni->oduncSayisi = 0;

    yeni->sonraki = kutuphaneHafiza;
    kutuphaneHafiza = yeni;
    printf("Kitap basariyla envantere eklendi.\n");
}

void kitapGuncelle() {
    char guncelISBN[20];
    printf("\nGuncellenecek Kitap ISBN: "); scanf("%s", guncelISBN);
    Kitap* akim = kutuphaneHafiza;
    while (akim != NULL) {
        if (strcmp(akim->isbn, guncelISBN) == 0) {
            printf("Yeni Stok Adedi: "); scanf("%d", &akim->stok);
            printf("Yeni Konum: "); scanf("%s", akim->konum);
            printf("Kitap bilgileri guncellendi.\n");
            return;
        }
        akim = akim->sonraki;
    }
    printf("Kitap bulunamadi.\n");
}

void kitapSil() {
    char silinecekISBN[20];
    printf("\nSilinecek ISBN: "); scanf("%s", silinecekISBN);
    Kitap *akim = kutuphaneHafiza, *onceki = NULL;
    while (akim != NULL) {
        if (strcmp(akim->isbn, silinecekISBN) == 0) {
            if (onceki == NULL) kutuphaneHafiza = akim->sonraki;
            else onceki->sonraki = akim->sonraki;
            free(akim);
            printf("Kitap sistemden tamamen silindi.\n");
            return;
        }
        onceki = akim;
        akim = akim->sonraki;
    }
    printf("Silinecek kitap bulunamadi.\n");
}

void kitapListele() {
    Kitap* akim = kutuphaneHafiza;
    if (akim == NULL) {
        printf("\nKutuphane envanteri bos.\n");
        return;
    }
    printf("\n%-15s %-25s %-20s %-15s %-6s %-5s %-10s\n", "ISBN", "KITAP ADI", "YAZAR", "YAYINEVI", "YIL", "STOK", "KONUM");
    printf("------------------------------------------------------------------------------------------------------\n");
    while (akim != NULL) {
        printf("%-15s %-25s %-20s %-15s %-6d %-5d %-10s\n", akim->isbn, akim->ad, akim->yazar, akim->yayinevi, akim->yayinyili, akim->stok, akim->konum);
        akim = akim->sonraki;
    }
}

void kitapAraGelismiş() {
    int tur;
    char aranan[100];
    printf("\n1. ISBN ile ara\n2. Kitap Adi ile filtrele\n3. Yazar ile filtrele\nSecim: ");
    scanf("%d", &tur);
    printf("Aranacak ifade: ");
    scanf(" %[^\n]s", aranan);

    Kitap* akim = kutuphaneHafiza;
    int bulundu = 0;
    while (akim != NULL) {
        if ((tur == 1 && strcmp(akim->isbn, aranan) == 0) ||
            (tur == 2 && strstr(akim->ad, aranan) != NULL) ||
            (tur == 3 && strstr(akim->yazar, aranan) != NULL)) {
            printf("\n[ESLESME]: %s - %s (Stok: %d, Konum: %s)", akim->ad, akim->yazar, akim->stok, akim->konum);
            bulundu = 1;
        }
        akim = akim->sonraki;
    }
    if (!bulundu) printf("\nKriterlere uygun kayit bulunamadi.\n");
}

void oduncAl() {
    char targetISBN[20];
    printf("\nOdunc almak istediginiz Kitap ISBN: "); scanf("%s", targetISBN);
    Kitap* akim = kutuphaneHafiza;
    while (akim != NULL) {
        if (strcmp(akim->isbn, targetISBN) == 0) {
            if (akim->stok > 0) {
                akim->stok--;
                akim->oduncSayisi++;
                Odunc* yeniOdunc = (Odunc*)malloc(sizeof(Odunc));
                strcpy(yeniOdunc->isbn, targetISBN);
                strcpy(yeniOdunc->kullaniciId, aktifKullanici.id);
                printf("Iade tarihi (GG.AA.YYYY): "); scanf("%s", yeniOdunc->iadeTarihi);
                yeniOdunc->gecikmeGun = 0;
                yeniOdunc->sonraki = oduncListesi;
                oduncListesi = yeniOdunc;
                printf("Kitap adiniza odunc verildi.\n");
                return;
            } else {
                printf("Bu kitabin stogu tukenmis durumda.\n");
                return;
            }
        }
        akim = akim->sonraki;
    }
    printf("Kitap bulunamadi.\n");
}

void iadeEt() {
    char targetISBN[20];
    int gecikme;
    printf("\nIade edilecek Kitap ISBN: "); scanf("%s", targetISBN);
    
    Odunc* akim = oduncListesi;
    Odunc* onceki = NULL;
    while (akim != NULL) {
        if (strcmp(akim->isbn, targetISBN) == 0 && strcmp(akim->kullaniciId, aktifKullanici.id) == 0) {
            printf("Kac gun geciktirildi (Gecikme yoksa 0): "); scanf("%d", &gecikme);
            Kitap* k = kutuphaneHafiza;
            while (k != NULL) {
                if (strcmp(k->isbn, targetISBN) == 0) {
                    k->stok++;
                    break;
                }
                k = k->sonraki;
            }
            if (gecikme > 0) {
                printf("Gecikme mevcut! Gun basina ceza uygulandi.\n");
            }
            if (onceki == NULL) oduncListesi = akim->sonraki;
            else onceki->sonraki = akim->sonraki;
            free(akim);
            printf("Iade islemi basariyla gerceklestirildi.\n");
            return;
        }
        onceki = akim;
        akim = akim->sonraki;
    }
    printf("Adiniza kayitli boyle bir odunc islemi bulunamadi.\n");
}

void raporlama() {
    printf("\n=== KUTUPHANE RAPORLAMA VE ISTATISTIK ===\n");
    Kitap* akim = kutuphaneHafiza;
    Kitap* enPopuler = NULL;
    int maxOdunc = -1;
    int toplamEnvanter = 0;
    while (akim != NULL) {
        toplamEnvanter += akim->stok;
        if (akim->oduncSayisi > maxOdunc) {
            maxOdunc = akim->oduncSayisi;
            enPopuler = akim;
        }
        akim = akim->sonraki;
    }
    printf("Sistemdeki Toplam Kitap Stogu: %d\n", toplamEnvanter);
    if (enPopuler != NULL && maxOdunc > 0) {
        printf("En Populer Kitap: %s (Yazar: %s, %d kez odunc alindi)\n", enPopuler->ad, enPopuler->yazar, enPopuler->oduncSayisi);
    } else {
        printf("Henuz yeterli odunc alma verisi yok.\n");
    }
}

void dosyayaKaydet() {
    FILE *dosya = fopen(DOSYA_YOLU, "w"); 
    if (dosya == NULL) {
        return;
    }
    Kitap* akim = kutuphaneHafiza;
    while (akim != NULL) {
        if (strlen(akim->isbn) > 0 && strlen(akim->ad) > 0) {
            fprintf(dosya, "%s;%s;%s;%s;%d;%d;%s;%d\n", akim->isbn, akim->ad, akim->yazar, akim->yayinevi, akim->yayinyili, akim->stok, akim->konum, akim->oduncSayisi);
        }
        akim = akim->sonraki;
    }
    fclose(dosya);

    FILE *dosyaOdunc = fopen("odunc_kayitlari.txt", "w");
    if (dosyaOdunc == NULL) {
        return;
    }
    Odunc* oAkim = oduncListesi;
    while (oAkim != NULL) {
        fprintf(dosyaOdunc, "%s;%s;%s;%d\n", oAkim->isbn, oAkim->kullaniciId, oAkim->iadeTarihi, oAkim->gecikmeGun);
        oAkim = oAkim->sonraki;
    }
    fclose(dosyaOdunc);
}

void dosyadanYukle() {
    FILE *dosya = fopen(DOSYA_YOLU, "r");
    if (dosya == NULL) {
        dosya = fopen(DOSYA_YOLU, "w");
        if (dosya != NULL) fclose(dosya);
    } else {
        char satir[400];
        while (fgets(satir, sizeof(satir), dosya) != NULL) {
            if (satir[0] == '\n' || satir[0] == '\r' || strlen(satir) < 10) continue;
            Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
            if (yeni == NULL) continue;
            int okunan = sscanf(satir, " %19[^;];%99[^;];%99[^;];%49[^;];%d;%d;%19[^;];%d", yeni->isbn, yeni->ad, yeni->yazar, yeni->yayinevi, &yeni->yayinyili, &yeni->stok, yeni->konum, &yeni->oduncSayisi);
            if (okunan == 8) {
                yeni->sonraki = kutuphaneHafiza;
                kutuphaneHafiza = yeni;
            } else {
                free(yeni);
            }
        }
        fclose(dosya);
    }

    FILE *dosyaOdunc = fopen("odunc_kayitlari.txt", "r");
    if (dosyaOdunc == NULL) {
        dosyaOdunc = fopen("odunc_kayitlari.txt", "w");
        if (dosyaOdunc != NULL) fclose(dosyaOdunc);
    } else {
        char satir[400];
        while (fgets(satir, sizeof(satir), dosyaOdunc) != NULL) {
            if (satir[0] == '\n' || satir[0] == '\r' || strlen(satir) < 5) continue;
            Odunc* yeniOdunc = (Odunc*)malloc(sizeof(Odunc));
            if (yeniOdunc == NULL) continue;
            int okunan = sscanf(satir, " %19[^;];%19[^;];%14[^;];%d", yeniOdunc->isbn, yeniOdunc->kullaniciId, yeniOdunc->iadeTarihi, &yeniOdunc->gecikmeGun);
            if (okunan == 4) {
                yeniOdunc->sonraki = oduncListesi;
                oduncListesi = yeniOdunc;
            } else {
                free(yeniOdunc);
            }
        }
        fclose(dosyaOdunc);
    }
}