#include <stdio.h>
#include <stdlib.h>
int i = 0;


typedef struct Ozellik
{
    int adet;
    float fiyat;
}Ozellik;


typedef struct Parca
{
    char ad[20];
    char model[20];
    char tip[20];
    Ozellik ozellik;
}Parca;

Parca *yeni = (Parca *)malloc(sizeof(*yeni));

void ekle();
void sil();
void yazdir();


int main()
{
    int secim;
    while(1)
    {
        switch(secim)
        {
            case 1: ekle();
            break;
            case 2: sil();
            break;
            case 3: yazdir();
            break;

        }
    }
    return 0;
}


void ekle()
{

    printf("Ad: ");
    scanf("%s", (yeni + i)->ad);
    printf("Model: ");
    scanf("%s", (yeni + i)->model);
    printf("Tip: ");
    scanf("%s", (yeni + i)->tip);
    printf("Adet: ");
    scanf("%d", &(yeni + i)->ozellik.adet);
    printf("Fiyat: ");
    scanf("%f", &(yeni + i)->ozellik.fiyat);
    i++;
}

void sil()
{
    int konum;
    yazdir();
    printf("Silmek istedi�iniz parcayi secin.\n");
    scanf("%d", &konum);
    Parca temp = (yeni[konum]);
    /// free(*yeni[konum-1]);
    (yeni[konum - 1]) = temp;
    i--;
}

void yazdir()
{
    for (int j = 0; j < i; j++)
    {
        printf("(%d)Ad: %s\tModel: %s\tTip: %s\tAdet: %d\tFiyat: %f", j + 1, (yeni + i)->ad, (yeni + i)->model, (yeni + i)->tip, (yeni + i)->ozellik.adet, (yeni + i)->ozellik.fiyat);
        printf("\n");
    }
}