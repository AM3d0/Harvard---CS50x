#include "helpers.h"

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    float getBlueByte;
    float getGreenByte;
    float getRedByte;
    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            getBlueByte = (float) image[row][col].rgbtBlue;
            getGreenByte = (float) image[row][col].rgbtGreen;
            getRedByte = (float) image[row][col].rgbtRed;

            float average = (getBlueByte + getGreenByte + getRedByte) / 3.0;
            BYTE roundedAverage = (BYTE) (average + 0.5);

            image[row][col].rgbtBlue = roundedAverage;
            image[row][col].rgbtGreen = roundedAverage;
            image[row][col].rgbtRed = roundedAverage;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            float getOriginalBlueByte = (float) image[row][col].rgbtBlue;
            float getOriginalGreenByte = (float) image[row][col].rgbtGreen;
            float getOriginalRedByte = (float) image[row][col].rgbtRed;

            float getSepiaRedByte = (0.393 * getOriginalRedByte) + (0.769 * getOriginalGreenByte) +
                                    (0.189 * getOriginalBlueByte);
            if (getSepiaRedByte > 255)
            {
                getSepiaRedByte = 255;
            }

            float getSepiaGreenByte = (0.349 * getOriginalRedByte) +
                                      (0.686 * getOriginalGreenByte) +
                                      (0.168 * getOriginalBlueByte);
            if (getSepiaGreenByte > 255)
            {
                getSepiaGreenByte = 255;
            }

            float getSepiaBlueByte = (0.272 * getOriginalRedByte) + (0.534 * getOriginalGreenByte) +
                                     (0.131 * getOriginalBlueByte);
            if (getSepiaBlueByte > 255)
            {
                getSepiaBlueByte = 255;
            }

            image[row][col].rgbtBlue = (BYTE) (getSepiaBlueByte + 0.5);
            image[row][col].rgbtGreen = (BYTE) (getSepiaGreenByte + 0.5);
            image[row][col].rgbtRed = (BYTE) (getSepiaRedByte + 0.5);
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{

    for (int row = 0; row < height; row++)
    {
        int i = 1;
        for (int col = 0; col < width; col++)
        {
            if (i <= width / 2)
            {
                RGBTRIPLE temp = image[row][col];
                image[row][col] = image[row][width - i];
                ;
                image[row][width - i] = temp;
                i++;
            }
        }
    }
}

// Blur image
// RGBTRIPLE setBlurColor(int row, int col, int height, int width, RGBTRIPLE image[height][width]);
RGBTRIPLE setBlurColor(int row, int col, int height, int width, RGBTRIPLE image[height][width])
{
    float red = 0;
    float green = 0;
    float blue = 0;

    RGBTRIPLE blurPixel;
    float pixelCount = 0;
    for (int currentRow = row - 1; currentRow <= row + 1; currentRow++)
    {
        for (int currentCol = col - 1; currentCol <= col + 1; currentCol++)
        {
            if (currentRow >= 0 && currentRow <= height - 1 && currentCol >= 0 &&
                currentCol <= width - 1)
            {
                red += (float) image[currentRow][currentCol].rgbtRed;
                green += (float) image[currentRow][currentCol].rgbtGreen;
                blue += (float) image[currentRow][currentCol].rgbtBlue;
                pixelCount++;
            }
        }
    }

    float redAverage = red / pixelCount;
    float greenAverage = green / pixelCount;
    float blueAverage = blue / pixelCount;

    BYTE roundedRedAverage = (BYTE) (redAverage + 0.5);
    BYTE roundedGreenAverage = (BYTE) (greenAverage + 0.5);
    BYTE roundedBlueAverage = (BYTE) (blueAverage + 0.5);

    blurPixel.rgbtRed = roundedRedAverage;
    blurPixel.rgbtGreen = roundedGreenAverage;
    blurPixel.rgbtBlue = roundedBlueAverage;

    return blurPixel;
}

void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            copy[row][col] = setBlurColor(row, col, height, width, image);
        }
    }

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            image[row][col] = copy[row][col];
        }
    }
    return;
}
