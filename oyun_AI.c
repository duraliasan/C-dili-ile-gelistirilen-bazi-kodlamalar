#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 647

void generateUniqueNumbers(int *numbers)
{
    int index = 0;
    for (int i = 100; i <= 999; i++)
    {
        int hundreds = i / 100;
        int tens = (i / 10) % 10;
        int units = i % 10;
        if (hundreds != tens && hundreds != units && tens != units)
        {
            numbers[index++] = i;
        }
    }
}

void shuffleNumbers(int *numbers, int size)
{
    for (int i = 0; i < size; i++)
    {
        int j = rand() % size;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}

int getRandomNumber(int *numbers, int size)
{
    return numbers[rand() % size];
}

int isValidGuess(int guess)
{
    if (guess < 100 || guess > 999)
    {
        return 0;
    }
    int hundreds = guess / 100;
    int tens = (guess / 10) % 10;
    int units = guess % 10;
    return hundreds != tens && hundreds != units && tens != units;
}

void evaluateGuess(int guess, int number, int *point, int *won)
{
    int guessDigits[3] = {guess / 100, (guess / 10) % 10, guess % 10};
    int numberDigits[3] = {number / 100, (number / 10) % 10, number % 10};

    *point -= 5;
    *won = (guess == number);

    if (*won)
    {
        printf("+1 +1 +1\n");
        printf("YOU WON! POINT: %d\n", *point);
        return;
    }

    int i, j;
    for (i = 0; i < 3; i++)
    {
        int match = 0;
        for (j = 0; j < 3; j++)
        {
            if (guessDigits[i] == numberDigits[j])
            {
                match = (i == j) ? 1 : -1;
                break;
            }
        }
        if (match == 1)
        {
            printf("+1 ");
        }
        else if (match == -1)
        {
            printf("-1 ");
        }
    }

    if (guessDigits[0] != numberDigits[0] && guessDigits[1] != numberDigits[1] &&
        guessDigits[2] != numberDigits[2] && guessDigits[0] != numberDigits[1] &&
        guessDigits[1] != numberDigits[0] && guessDigits[2] != numberDigits[0] &&
        guessDigits[0] != numberDigits[2] && guessDigits[1] != numberDigits[2] &&
        guessDigits[2] != numberDigits[1])
    {
        printf("0");
    }
    printf("\n");
}

int main()
{
    srand(time(NULL));

    int requestedNumbers[MAX_NUMBERS];
    generateUniqueNumbers(requestedNumbers);
    shuffleNumbers(requestedNumbers, MAX_NUMBERS);

    int numberOfComputers = getRandomNumber(requestedNumbers, MAX_NUMBERS);
    int point = 105;
    int won = 0;

    while (!won)
    {
        int theGuess;
        printf("Guess!\n");
        scanf("%d", &theGuess);

        if (!isValidGuess(theGuess))
        {
            printf("You entered the wrong number. Please enter a 3-digit number with different digits.\n");
            continue;
        }

        evaluateGuess(theGuess, numberOfComputers, &point, &won);
    }

    printf("%d\n", numberOfComputers);
    return 0;
}
