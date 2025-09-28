#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int lengthOfCard;
    int currentNumber = 0; // numberOfCard is cutting down after getting its last digit
    long numberOfCard;

    int sumOfNumbersMultipliedByTwo = 0;
    int sumOfNumbersNotMultipliedByTwo = 0;
    int totalSum;

    int currentPlaceOfCardNumber =
        1; // Used for checking, whether we are at odd number of digit or not

    int getFirstNumber;
    int getSecondNumberForAmEx;
    int getSecondNumberForMaster;

    bool askAgain = true;

    do
    {
        numberOfCard = get_long("Number: ");
        askAgain = false;
    }
    while (askAgain);

    while (numberOfCard != 0)
    {
        if (numberOfCard != 0 && numberOfCard % 10 != 0)
        {
            getFirstNumber = numberOfCard;
        }

        if (currentPlaceOfCardNumber == 14)
        {
            getSecondNumberForAmEx = numberOfCard % 10;
        }

        if (currentPlaceOfCardNumber == 15)
        {
            getSecondNumberForMaster = numberOfCard % 10;
        }

        if (currentPlaceOfCardNumber % 2 == 0) // Check, if we are at every other digit
        {
            currentNumber =
                (numberOfCard % 10); // Current Number is the last Digit of the Credit Number
            currentNumber *= 2;
            int firstDigitOfCurrentNumber =
                currentNumber % 10; // If the number after multipling it is a two digit number,
                                    // then store the first digit
            int secondDigitOfCurrentNumber = (currentNumber / 10) % 10; // and store the second one

            sumOfNumbersMultipliedByTwo +=
                (firstDigitOfCurrentNumber + secondDigitOfCurrentNumber); // add both digits
            numberOfCard /= 10; // get rid of the last digit of the Credit Number
            currentPlaceOfCardNumber++;
        }

        else
        {
            sumOfNumbersNotMultipliedByTwo += (numberOfCard % 10);
            numberOfCard /= 10;
            currentPlaceOfCardNumber++;
        }
    }
    totalSum = sumOfNumbersMultipliedByTwo + sumOfNumbersNotMultipliedByTwo;
    lengthOfCard = currentPlaceOfCardNumber - 1;

    if (lengthOfCard == 15 && totalSum % 10 == 0 && getFirstNumber == 3 &&
        (getSecondNumberForAmEx == 3 || getSecondNumberForAmEx == 7))
    {
        printf("AMEX\n");
    }

    else if (((lengthOfCard == 16 && getFirstNumber == 4) ||
              (lengthOfCard == 13 && getFirstNumber == 4)) &&
             totalSum % 10 == 0)
    {
        printf("VISA\n");
    }

    else if (lengthOfCard == 16 && getFirstNumber == 5 && totalSum % 10 == 0 &&
             (getSecondNumberForMaster >= 1 && getSecondNumberForMaster <= 5))
    {
        printf("MASTERCARD\n");
    }

    else
    {
        printf("INVALID\n");
    }
}
