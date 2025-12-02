#include <stdio.h>

int usalma(int a)
{
    if(a == 0) return 1;
    return 2 * usalma(--a);
}

int fibonacci(int a)
{
    if (a <= 1) return a;
    return fibonacci(a - 1) + fibonacci(a - 2);
}

int faktoriyel(int a)
{
    if(a == 0) return 1;
    return a * faktoriyel(a - 1);
}

int isPalindrome(char* str, int boyut)
{
    if(boyut <= 1) return 1;
    if(str[0] != str[boyut-1]) return 0;
    return isPalindrome(str + 1, boyut - 2);
}

int binary2decimal(char* binary)
{
    if(binary[0] == "\0") return 0;
    return 2 * binary[0] + binary2decimal(binary + 1);
}

char* decimal2binary(int decimal)
{
    char temp[1000];
    if(decimal == 0) return "0";
    if(decimal == 1) return "1";
    return ("%s%d", decimal2binary(decimal / 2), decimal % 2);
}

int main(){
    int sayi = 9;
    char kelime[] = "abcdedcba", binary[] = "0101";
    printf("2 ^ %d = %d\n", sayi, usalma(sayi));
    printf("Fibonaccinin %d. sayisi: %d\n", sayi, fibonacci(sayi));
    printf("%d! = %d\n", sayi, faktoriyel(sayi));
    printf("%s palindrom mu: %d\n", kelime, isPalindrome(kelime, sayi));
    //printf("%s -> bin2dec -> %d", binary, binary2decimal(binary));
    printf("%d -> dec2bin -> %s", sayi, decimal2binary(sayi));
    return 1;
}