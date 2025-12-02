#include <stdio.h>
#include <stdlib.h>

int ornek(int *ornek1,int boyut)
{
    int toplam=0;
    for(int j=0;j<boyut;j++) toplam += ornek1[j];
    return toplam;
}

int main()
{
    int boyut,i=0,kontrol = 1,yeni = 0;
    printf("LUTFEN ELEMAN SAYISINI GIRINIZ:");
    scanf("%d",&boyut);
    int *dizi;
    dizi = malloc(boyut*sizeof(int));
    while(kontrol == 1)
    {
            for( ;i<boyut;i++)
        {
            printf("\nLUTFEN %d. ELEMANI GIR: ",i+1);
            scanf("%d",&dizi[i]);
        }
        printf("%d\n",ornek(dizi, boyut));
        printf("Devam etmek istiyor musunuz ? (1/0)\n");
        scanf("%d",&kontrol);
        if(kontrol != 1) break;
        else
        {
            printf("Kac eleman daha girmek istiyorsunuz ? \n");
            scanf("%d",&yeni);
            boyut = boyut + yeni;
            dizi = realloc(dizi , boyut * sizeof(int));
        }
    }
    return 0;
}
