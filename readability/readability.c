#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    int numberOfLetters = 0;
    int numberOfWords = 0;
    int numberOfSentences = 0;

    int l = 0;
    int s = 0;
    float grade = 0;

    string Text = get_string("Text: ");

    for (int i = 0, n = strlen(Text); i < n; i++)
    {
        char currentLetter = toupper(Text[i]);
        char nextLetter = toupper(Text[i + 1]);
        char previousLetter = toupper(Text[i - 1]);
        if (currentLetter >= 65 && currentLetter <= 90)
        {
            numberOfLetters++;
        }

        if (currentLetter == ' ' || (currentLetter == 39 && nextLetter != 'S'))
        {
            numberOfWords++;
        }

        if (currentLetter == '.' || currentLetter == '?' || currentLetter == '!')
        {
            numberOfSentences++;
        }
    }

    numberOfWords += 1;
    l = ((float) numberOfLetters / numberOfWords) * 100;
    s = ((float) numberOfSentences / numberOfWords) * 100;
    ;
    grade = (0.0588 * l) - (0.296 * s) - 15.8;

    int roundedGrade = round(grade);

    // printf("%i\n", numberOfLetters);
    // printf("%i\n", numberOfWords);
    // printf("%i\n", numberOfSentences);
    if (roundedGrade >= 16)
    {
        printf("Grade 16+\n");
    }

    else if (roundedGrade <= 1)
    {
        printf("Before Grade 1\n");
    }

    else
    {
        printf("Grade %d\n", roundedGrade);
    }
}
