#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Kitap {
    char isbn[20];
    char ad[100];
    char yazar[100];
    int stok;
    struct Kitap* sonraki; 
} Kitap;

typedef struct Kullanici {
    char id[20];
    char sifre[20];
    char rol[20]; 
} Kullanici;

Kitap* kutuphaneHafiza = NULL;
Kullanici aktifKullanici;

void dosyadanYukle();
void dosyayaKaydet();
void kitapEkle();
void kitapListele();
void kitapAra();
void kitapSil();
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
        strcpy(aktifKullanici.rol, "Yonetici");
        return 1;
    } else {
        printf("\nGiris basarisiz! (Varsayilan: admin / 123)\n");
        return 0;
    }
}

void menu() {
    int secim;
    do {
        printf("\n--- [%s Paneli] ---\n", aktifKullanici.rol);
        printf("1. Yeni Kitap Ekle\n");
        printf("2. Tüm Kitaplari Listele\n");
        printf("3. Kitap Ara (ISBN)\n");
        printf("4. Kitap Sil\n");
        printf("0. Kaydet ve Cikis\n");
        printf("Seciminiz: ");
        scanf("%d", &secim);

        switch(secim) {
            case 1: kitapEkle(); break;
            case 2: kitapListele(); break;
            case 3: kitapAra(); break;
            case 4: kitapSil(); break;
            case 0: printf("Veriler kaydediliyor...\n"); break;
            default: printf("Gecersiz secim!\n");
        }
    } while(secim != 0);
}

void kitapEkle() {
    Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
    printf("\nISBN: "); scanf("%s", yeni->isbn);
    printf("Kitap Adi: "); scanf(" %[^\n]s", yeni->ad);
    printf("Yazar: "); scanf(" %[^\n]s", yeni->yazar);
    printf("Stok: "); scanf("%d", &yeni->stok);

    yeni->sonraki = kutuphaneHafiza;
    kutuphaneHafiza = yeni;
    
    printf("Kitap basariyla envantere eklendi.\n");
}

void kitapListele() {
    Kitap* akim = kutuphaneHafiza;
    if (akim == NULL) {
        printf("\nKutuphane su an bos.\n");
        return;
    }
    printf("\n%-15s %-30s %-20s %-5s\n", "ISBN", "KITAP ADI", "YAZAR", "STOK");
    printf("----------------------------------------------------------------------\n");
    while (akim != NULL) {
        printf("%-15s %-30s %-20s %-5d\n", akim->isbn, akim->ad, akim->yazar, akim->stok);
        akim = akim->sonraki;
    }
}

void kitapAra() {
    char arananISBN[20];
    printf("\nAranacak ISBN: "); scanf("%s", arananISBN);
    
    Kitap* akim = kutuphaneHafiza;
    while (akim != NULL) {
        if (strcmp(akim->isbn, arananISBN) == 0) {
            printf("\nKITAP BULUNDU!\nAd: %s\nYazar: %s\nStok: %d\n", akim->ad, akim->yazar, akim->stok);
            return;
        }
        akim = akim->sonraki;
    }
    printf("\nBu ISBN'e sahip bir kitap bulunamadi.\n");
}

void kitapSil() {
    char silinecekISBN[20];
    printf("\nSilinecek ISBN: "); scanf("%s", silinecekISBN);

    Kitap *akim = kutuphaneHafiza, *onceki = NULL;
    while (akim != NULL) {
        if (strcmp(akim->isbn, silinecekISBN) == 0) {
            if (onceki == NULL) kutuphaneHafiza = akim->sonraki;
            else onceki->sonraki = akim->sonraki;
            
            free(akim); // Bellekten temizle
            printf("Kitap sistemden silindi.\n");
            return;
        }
        onceki = akim;
        akim = akim->sonraki;
    }
    printf("Silinecek kitap bulunamadi.\n");
}

void dosyayaKaydet() {
    FILE *dosya = fopen("kutuphane.txt", "w");
    if (dosya == NULL) return;

    Kitap* akim = kutuphaneHafiza;
    while (akim != NULL) {
        fprintf(dosya, "%s;%s;%s;%d\n", akim->isbn, akim->ad, akim->yazar, akim->stok);
        akim = akim->sonraki;
    }
    fclose(dosya);
}

void dosyadanYukle() {
    FILE *dosya = fopen("kutuphane.txt", "r");
    if (dosya == NULL) return; // Dosya yoksa sorun degil

    while (!feof(dosya)) {
        Kitap* yeni = (Kitap*)malloc(sizeof(Kitap));
        if (fscanf(dosya, " %[^;];%[^;];%[^;];%d\n", yeni->isbn, yeni->ad, yeni->yazar, &yeni->stok) == 4) {
            yeni->sonraki = kutuphaneHafiza;
            kutuphaneHafiza = yeni;
        } else {
            free(yeni);
        }
    }
    fclose(dosya);
}