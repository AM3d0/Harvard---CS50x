from cs50 import get_string
from builtins import sum
import re

numbers = get_string("Number: ")
sumOfDigits = 0
counter = 1
for number in numbers[::-1]:
    num = int(number)
    if counter % 2 == 0:
        num *= 2
        sumOfDigits += sum(int(digit) for digit in str(num))
    else:
        sumOfDigits += num
    counter += 1

if sumOfDigits % 10 == 0:
    amexPattern1 = r"^34\d{13}$"
    amexPattern2 = r"^37\d{13}$"
    masterPattern1 = r"^51\d{14}$"
    masterPattern2 = r"^52\d{14}$"
    masterPattern3 = r"^53\d{14}$"
    masterPattern4 = r"^54\d{14}$"
    masterPattern5 = r"^55\d{14}$"
    visaPattern1 = r"^4\d{12}$"
    visaPattern2 = r"^4\d{15}$"
    if re.fullmatch(amexPattern1, numbers) or re.fullmatch(amexPattern2, numbers):
        print("AMEX")
    elif re.fullmatch(masterPattern1, numbers) or re.fullmatch(masterPattern2, numbers) or re.fullmatch(masterPattern3, numbers) or re.fullmatch(masterPattern4, numbers) or re.fullmatch(masterPattern5, numbers):
        print("MASTERCARD")
    elif re.fullmatch(visaPattern1, numbers) or re.fullmatch(visaPattern2, numbers):
        print("VISA")
    else:
        print("INVALID")
else:
    print("INVALID")
