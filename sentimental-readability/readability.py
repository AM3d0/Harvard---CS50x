from cs50 import get_string
import math

text = get_string("Text: ")

sentences = 0
sentences += text.count(".")
sentences += text.count("?")
sentences += text.count("!")

words = len(text.split())

letters = 0
for char in text:
    if char.isalpha():
        letters += 1

L = letters / words * 100
S = sentences / words * 100

index = 0.0588 * L - 0.296 * S - 15.8

index = math.floor(index + 0.5)

if index <= 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {index}")
