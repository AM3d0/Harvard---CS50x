from cs50 import get_int

while True:
    height = get_int("Height: ")
    if (9 > height > 0):
        break

col = 1
for row in range(height):
    print((height - col) * " ", end="")
    print(col * "#", end="")
    print("  ", end="")
    print(col * "#")
    col += 1
