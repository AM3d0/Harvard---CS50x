#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool letterIsAlreadyUsed(char array[], int size, char letter);
int getIndex(char letter);

int main(int argc, string argv[])
{
    string key = argv[1];
    char listOfKeyChars[26];

    if (argc == 1 || argc >= 3)
    {
        printf("Usage: ./substitution key \n");
        return 1;
    }

    else if (strlen(key) != 26)
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }
    else if (argc == 2)
    {
        for (int i = 0, n = strlen(key); i < n; i++)
        {
            char currentLetter = toupper(key[i]);
            if (currentLetter < 65 || currentLetter > 90)
            {
                printf("Key must contain alphabetic characters.\n");
                return 1;
            }

            else if (letterIsAlreadyUsed(listOfKeyChars, strlen(listOfKeyChars), currentLetter))
            {
                printf("Key is not containing each letter exactly once\n");
                return 1;
            }

            listOfKeyChars[i] = currentLetter;
        }
        string plaintext = get_string("plaintext:  ");
        printf("ciphertext: ");
        for (int i = 0, n = strlen(plaintext); i < n; i++)
        {
            char currentLetterOfPlainText = toupper(plaintext[i]);
            if (currentLetterOfPlainText >= 65 && currentLetterOfPlainText <= 90)
            {
                int currentIndex = getIndex(currentLetterOfPlainText);
                if (isupper(plaintext[i]))
                {
                    printf("%c", toupper(key[currentIndex]));
                }
                else
                {
                    printf("%c", tolower(key[currentIndex]));
                }
            }
            else
            {
                printf("%c", currentLetterOfPlainText);
            }
        }
        printf("\n");
    }
    else
    {
        printf("Key must contain 26 characters.\n");
        return 1;
    }

    return 0;
}

bool letterIsAlreadyUsed(char array[], int size, char letter)
{
    for (int i = 0; i < size; i++)
    {
        if (array[i] == letter)
        {
            return true;
        }
    }
    return false;
}

int getIndex(char letter)
{
    char alphabet[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M',
                       'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

    for (int i = 0; i < 26; i++)
    {
        if (alphabet[i] == letter)
        {
            return i;
        }
    }
    return -1;
}
