#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    int getValueOfLetter(char letter);
    void printOutGameResults(int pointsOfPlayerOne, int pointsOfPlayerTwo);

    string PlayerOne = get_string("Player 1: ");
    string PlayerTwo = get_string("Player 2: ");

    int totalPointsForPlayerOne = 0;
    int totalPointsForPlayerTwo = 0;

    for (int i = 0, n = strlen(PlayerOne); i < n; i++)
    {
        char currentLetter = toupper(PlayerOne[i]);
        totalPointsForPlayerOne += getValueOfLetter(currentLetter);
    }

    for (int i = 0, n = strlen(PlayerTwo); i < n; i++)
    {
        char currentLetter = toupper(PlayerTwo[i]);
        totalPointsForPlayerTwo += getValueOfLetter(currentLetter);
    }
    printOutGameResults(totalPointsForPlayerOne, totalPointsForPlayerTwo);
}

int getValueOfLetter(char letter)
{
    if (letter < 65 || letter > 90)
    {
        return 0;
    }

    if (letter == 'Q' || letter == 'Z')
    {
        return 10;
    }
    else if (letter == 'J' || letter == 'X')
    {
        return 8;
    }
    else if (letter == 'K')
    {
        return 5;
    }
    else if (letter == 'F' || letter == 'H' || letter == 'V' || letter == 'W' || letter == 'Y')
    {
        return 4;
    }
    else if (letter == 'B' || letter == 'C' || letter == 'M' || letter == 'P')
    {
        return 3;
    }
    else if (letter == 'D' || letter == 'G')
    {
        return 2;
    }
    else
    {
        return 1;
    }
}

void printOutGameResults(int pointsOfPlayerOne, int pointsOfPlayerTwo)
{
    if (pointsOfPlayerOne > pointsOfPlayerTwo)
    {
        printf("Player 1 wins! \n");
    }

    else if (pointsOfPlayerOne < pointsOfPlayerTwo)
    {
        printf("Player 2 wins!\n");
    }

    else
    {
        printf("Tie!\n");
    }
}
