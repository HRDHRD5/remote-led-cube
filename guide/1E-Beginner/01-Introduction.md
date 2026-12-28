# A Program - Sequence of Instruktions
### Introduction to Variables
```python
# Comments are preceded by a hashtag

# to create a variable, assign a value to a variable name of your choice
zero = 0

# To show the variable on the command-line you can use the print function
print(zero)

# Text can also be stored in variables
some_text = "Hello World!"

# True and False are keywords that mark the value of just 2 possible states (true or false). These variables are called booleans (short bool)
learning_python=True
```

> **_NOTE_:** In python variables have a datatype based on theire content (This is called `Dynamic Typing`).
> Depending on the datatype the operations available for those variables vary. You can change the datatype of a value with `Type Casts`.
>
> Plain values, which can be assigned to variables or can be used in operations are called `literals`.

> **_FUNCTIONS_:** Functions capsule a lot of instructions to make them easier to access operations.
> Functions take arguments, which can be processed by the instructions of the function. Arguments are provided in round brackets, sperated by commas.
> In case of the `print`-function the argument is a variable where the value should be output on the command line.

Common Operations:
```python
# These operations yield a number as result
a = 1 + 2 # Addition
b = 1 / 3 # division
c = a - b # subtraction
a = c * b # multiplication
b = a % c # modulo operator

# These comparison operations yield a bool as result
test = a < b # lower then
test = a >= b # greater or equal then
test = a == b # equality
# In these cases test is True, if the conditions are fulfilled
```

# The Cube
In software the cube is handled like a three dimensional coordinate system. Every pixel has three coordinates (X, Y, Z).

For computers and programming it is common to start counting with `0`. As the cube as 8x8x8 LEDs the coordinates X, Y, Z can each take values from `0` to `7` - `{ 0, 1, 2, 3, 4, 5, 6, 7 }`.

The Cube always shows the last frame that has been set. The Python library has functions to manipulate the LEDs and then update the cube (Send the frame to the cube).

The required functions are as follows:
```python
# Set the LED with the Coordinates (x, y, z) on, if on is True, if it is False, set the LED off
cube.set_coord(x, y, z, on)

# set all LEDs to off
cube.off()

# send the current frame to the cube
cube.update()

# Wait for the seconds amount of time. This can also be a fraction of a second, like 0.1
cube.wait(seconds)
```

# 1-a - Blinking Pixel
Set a Pixel of your choise `on`, wait for `0.2` seconds, set it `off` again and wait for `0.2` seconds again. If you dont know which Pixel to choose, just take (0, 0, 0).

> **_HINT_:** Remember to update the cube every time you have set the LEDs to the desired states. Also remember to set all LEDs off again, if you want a clean state.

# 1-b - Pixel in Every Corner.
Light up all corner Pixels of the cube. Set them to `on`, wait for `0.2` seconds, put them `off` again and wait for `0.2` seconds again.

# 1-c - From one Corner to the next
Make each Corner Pixel light up, one after the other. Wait for `0.1` seconds in between.

Try this animation on the real cube!
