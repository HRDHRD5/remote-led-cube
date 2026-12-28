# Loops and Branches
To remove the redundency of writing the same code over and over again, loops and branches exist. In Python a section that is Part of loop or a branch is ragged to the right by the `tab`-key on the keyboard.
A loop always has a condition, that holds a boolean value. As long as this value is `True` the loop will start again from the beginning, when it reached the end of its content.
```python
# this loop will run indefinitly
while True:
    print("Test")

# This loop will run 10 times:
x = 0
while x < 10:
    print(x)
    x = x + 1

# This is a speciallized loop, that iterates 10 times:
for x in range(10):
    print(x)
```

Branches enable descicions based on variable values. Its content is only executed, when the condition of the `if`-statement is `True`. At the end of and `if`-statement an `else` can be placed. It is executed, if the preceding condition is `False`.
```python
# Print even or odd from 0 to 10
for i in range(10):
    if i % 2 == 0:
        print("even")
    else:
        print("odd")
```

# 2-a - Moving Pixel
Make a pixel move in a straight line. Start at a coordinate of you choice. When the pixel reaches the border of the cube make it appear at the end of the cube again.

> **_HINT_:** The modulo operator calculates the rest of a division operation. So `x % 10` will always give the the last digit of the number in base 10.

# 2-b - Pixel Moving back in forth
Make a Pixel move from one border to the oposite side. When it reaches the border at the other side make it turn around and come back. When its at the starting position start all over again.

# 2-c - Up and down
Make the pixel move from one bottom corner up diagonally to another corner. When that corner is reached, make the pixel wrap arout (continue at the top corner above the start) and make it move diagonally down from there.

# 2-d - Pixel Jitter
Start at a coordinate of your choice. Let your pixel move into a random direction with every step. If you have that add as many pixel as you like (20 for example) and let them all move into random direction at every frame.

> **_HINT_:** In Python you can get a random number with the `random.randint(min, max)` function. The function gives you a random number between (inclusive) `min` and `max`.

Try this animation on the real cube!
