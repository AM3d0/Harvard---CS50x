#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;
const int BLOCKSIZE = 512;

int main(int argc, char *argv[])
{
    // Check for command line arguments
    if (argc != 2)
    {
        printf("Usage: ./recover filename.raw \n");
        return 1;
    }

    // Open file
    FILE *inFile = fopen(argv[1], "r");

    // Check if file pointer is actually pointing to something
    if (inFile == NULL)
    {
        printf("File could not be opened \n");
        return 2;
    }

    // Array of size 512 for one block
    BYTE buffer[BLOCKSIZE];
    char filename[8];
    int currentFileNumber = 0;
    FILE *img = NULL;
    int counter = 0;

    // Read as long as the number of elements read is 512
    while (fread(buffer, sizeof(BYTE), BLOCKSIZE, inFile) == BLOCKSIZE)
    {
        // If buffer is the starting block of a new image
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            ((buffer[3] & 0xf0) == 0xe0))
        {
            // If it's the first image
            if (currentFileNumber == 0)
            {
                sprintf(filename, "%03i.jpg",
                        currentFileNumber); // create a string with the correct file name
                img = fopen(filename, "w"); // open file
                if (img == NULL)
                {
                    printf("Could not open %s for writing\n", filename);
                    fclose(inFile);
                    return 3;
                }
                fwrite(buffer, sizeof(BYTE), BLOCKSIZE, img); // write the first block into the file
                currentFileNumber++;
                counter++;
            }
            else
            {
                // Close the previous file before starting a new one
                fclose(img);
                if (counter != 1)
                {
                    currentFileNumber++; // increment file number by 1, since it's the next image
                }
                sprintf(filename, "%03i.jpg", currentFileNumber); // create the file name
                img = fopen(filename, "w");                       // open the new file
                if (img == NULL)
                {
                    printf("Could not open %s for writing\n", filename);
                    fclose(inFile);
                    return 3;
                }
                fwrite(buffer, sizeof(BYTE), BLOCKSIZE, img); // write the first block into the file
                counter++;
            }
        }
        else
        {
            // If it's not the starting block of a new image, write the bytes in the current file
            if (img != NULL) // Make sure the file is open
            {
                fwrite(buffer, sizeof(BYTE), BLOCKSIZE, img);
            }
        }
    }

    // Close all open files
    if (img != NULL)
    {
        fclose(img); // Close the last image file
    }
    fclose(inFile); // Close the input file

    return 0;
}
