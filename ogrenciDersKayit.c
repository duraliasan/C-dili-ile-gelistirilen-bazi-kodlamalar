#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define MAX_DERS 10

/// Dersler struct
struct Dersler {
    char dersAdi[MAX_LEN];
    char dersKodu[MAX_LEN];
    double dersNotu;
};

/// Öðrenci struct
struct Ogrenci {
    int ogrenciNo;
    char ogrenciAdi[MAX_LEN];
    char ogrenciSoyadi[MAX_LEN];
    struct Dersler aldigiDersler[MAX_DERS];
    int dersSayisi;
};

/// Fonksiyon prototipleri
void VerileriOku(struct Ogrenci ogrenciler[], int *ogrenciSayisi);
void Listele(struct Ogrenci ogrenciler[], int ogrenciSayisi);
void Silme(struct Ogrenci ogrenciler[], int *ogrenciSayisi, char soyad[]);
void OrtalamaPuanHesapla(struct Ogrenci ogrenciler[], int ogrenciSayisi);
void Arama(struct Ogrenci ogrenciler[], int ogrenciSayisi, char dersKodu[]);

int main() {
    struct Ogrenci ogrenciler[MAX_LEN];
    int ogrenciSayisi = 0;
    VerileriOku(ogrenciler, &ogrenciSayisi);

    OrtalamaPuanHesapla(ogrenciler, ogrenciSayisi);

    while (1) {
        int secim;
        char soyad[MAX_LEN];
        char dersKodu[MAX_LEN];

        printf("Menü:\n");
        printf("1. Tüm verileri listele\n");
        printf("2. Öðrenci sil\n");
        printf("3. Ders ara\n");
        printf("4. Çýkýþ\n");
        printf("Seçiminizi girin: ");
        scanf("%d", &secim);

        switch (secim) {
            case 1:
                Listele(ogrenciler, ogrenciSayisi);
                break;
            case 2:
                printf("Silmek istediðiniz öðrencinin soyadýný girin: ");
                scanf("%s", soyad);
                Silme(ogrenciler, &ogrenciSayisi, soyad);
                break;
            case 3:
                printf("Aramak istediðiniz ders kodunu girin: ");
                scanf("%s", dersKodu);
                Arama(ogrenciler, ogrenciSayisi, dersKodu);
                break;
            case 4:
                exit(0);
            default:
                printf("Geçersiz seçim. Tekrar deneyin.\n");
        }
    }

    return 0;
}

// .txt dosyasýndan verileri oku ve struct yapýsýna kaydet
void VerileriOku(struct Ogrenci ogrenciler[], int *ogrenciSayisi) {
    FILE *dosya = fopen("veriler.txt", "r");
    if (dosya == NULL) {
        perror("Dosya açýlamadý");
        return;
    }

    while (fscanf(dosya, "%d %s %s", &ogrenciler[*ogrenciSayisi].ogrenciNo,
                   ogrenciler[*ogrenciSayisi].ogrenciAdi,
                   ogrenciler[*ogrenciSayisi].ogrenciSoyadi) != EOF) {
        ogrenciler[*ogrenciSayisi].dersSayisi = 0;

        while (fscanf(dosya, "%s %s %lf", ogrenciler[*ogrenciSayisi].aldigiDersler[ogrenciler[*ogrenciSayisi].dersSayisi].dersAdi,
                       ogrenciler[*ogrenciSayisi].aldigiDersler[ogrenciler[*ogrenciSayisi].dersSayisi].dersKodu,
                       &ogrenciler[*ogrenciSayisi].aldigiDersler[ogrenciler[*ogrenciSayisi].dersSayisi].dersNotu) != EOF) {
            ogrenciler[*ogrenciSayisi].dersSayisi++;
        }

        (*ogrenciSayisi)++;
    }

    fclose(dosya);
}

// Tüm verileri listele
void Listele(struct Ogrenci ogrenciler[], int ogrenciSayisi) {
    for (int i = 0; i < ogrenciSayisi; i++) {
        printf("Öðrenci No: %d\n", ogrenciler[i].ogrenciNo);
        printf("Öðrenci Adý: %s\n", ogrenciler[i].ogrenciAdi);
        printf("Öðrenci Soyadý: %s\n", ogrenciler[i].ogrenciSoyadi);
        printf("Aldýðý Dersler ve Notlarý:\n");
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++) {
            printf("Ders Adý: %s\n", ogrenciler[i].aldigiDersler[j].dersAdi);
            printf("Ders Kodu: %s\n", ogrenciler[i].aldigiDersler[j].dersKodu);
            printf("Ders Notu: %.2lf\n", ogrenciler[i].aldigiDersler[j].dersNotu);
        }
        printf("------------------------\n");
    }
}

// Öðrenci soyadýna göre silme iþlemi
void Silme(struct Ogrenci ogrenciler[], int *ogrenciSayisi, char soyad[]) {
    for (int i = 0; i < *ogrenciSayisi; i++) {
        if (strcmp(ogrenciler[i].ogrenciSoyadi, soyad) == 0) {
            for (int j = i; j < *ogrenciSayisi - 1; j++) {
                ogrenciler[j] = ogrenciler[j + 1];
            }
            (*ogrenciSayisi)--;
            printf("%s soyadýna sahip öðrenciler silindi.\n", soyad);
            return;
        }
    }
    printf("Aradýðýnýz soyada sahip öðrenci bulunamadý.\n");
}

// Öðrenci notlarýnýn ortalamasýný hesapla
void OrtalamaPuanHesapla(struct Ogrenci ogrenciler[], int ogrenciSayisi) {
    for (int i = 0; i < ogrenciSayisi; i++) {
        double toplamNot = 0.0;
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++) {
            toplamNot += ogrenciler[i].aldigiDersler[j].dersNotu;
        }
        if (ogrenciler[i].dersSayisi > 0) {
            ogrenciler[i].aldigiDersler[0].dersNotu = toplamNot / ogrenciler[i].dersSayisi;
        }
    }
}

// Ders koduna göre öðrenci arama
void Arama(struct Ogrenci ogrenciler[], int ogrenciSayisi, char dersKodu[]) {
    for (int i = 0; i < ogrenciSayisi; i++) {
        for (int j = 0; j < ogrenciler[i].dersSayisi; j++) {
            if (strcmp(ogrenciler[i].aldigiDersler[j].dersKodu, dersKodu) == 0) {
                printf("Öðrenci No: %d\n", ogrenciler[i].ogrenciNo);
                printf("Öðrenci Adý: %s\n", ogrenciler[i].ogrenciAdi);
                printf("Öðrenci Soyadý: %s\n", ogrenciler[i].ogrenciSoyadi);
                printf("Ders Adý: %s\n", ogrenciler[i].aldigiDersler[j].dersAdi);
                printf("Ders Kodu: %s\n", ogrenciler[i].aldigiDersler[j].dersKodu);
                printf("Ders Notu: %.2lf\n", ogrenciler[i].aldigiDersler[j].dersNotu);
                printf("------------------------\n");
            }
        }
    }
}
