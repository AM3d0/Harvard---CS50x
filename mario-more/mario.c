#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int getHeight;                       // stores the height of pyramide
    int maxLengthPerRowForLeftBlock = 1; // Starting number of hashes for left Block. First Row = 1.
                                         // Increases every Row by 1 until reaching max
    int maxLengthPerRowForRightBlock = 1; // Same as above but for right block

    // Keeps asking for Height of Pyramide until a number is given between 1 and 8
    do
    {
        getHeight = get_int("Height: ");
    }
    while (!(getHeight >= 1 && getHeight <= 8));

    int maxLengthOfGaps = getHeight - 1;
    // Iterating through every Row and printing the expected structure of the pyramide
    // In every Iteration, the left side is printed first, then the gaps between left and right side
    // and finally the right side is printed
    for (int height = 0; height < getHeight; height++)
    {
        // the left side has eventually gaps before hashes depending on the row it is in.

        for (int gaps = 0; gaps < maxLengthOfGaps; gaps++)
        {
            printf(" ");
        }
        maxLengthOfGaps--;

        // Left side of pyramide
        for (int rowLength = 1; rowLength <= maxLengthPerRowForLeftBlock; rowLength++)
        {
            printf("#");
        }
        maxLengthPerRowForLeftBlock++;

        // Gaps between two sides
        printf("  ");

        // Right side of pyramide
        for (int rowLength = 1; rowLength <= maxLengthPerRowForRightBlock; rowLength++)
        {
            printf("#");
        }

        // Jumping to next row after finishing the current row
        printf("\n");

        maxLengthPerRowForRightBlock++;
    }
}
