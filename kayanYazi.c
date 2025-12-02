#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void delay(int milli_seconds)
{
    clock_t start_time = clock();
    while (clock() < start_time + milli_seconds);
}
int main()
{
    char dizi[] = "ASAN ELECTRONIC SHOP";
    int b = strlen(dizi);
    for(int i = 0; i <= b; i++)
    {
        for(int j = b - i; j < b; j++)
            printf("%c", dizi[j]);
            delay(30);
            system("cls");
    }
    for(int i = 0; i < b; i++)
        printf("%c",dizi[i]);
    return 0;
}
