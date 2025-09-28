# TETRIS
#### Video Demo:  <https://www.youtube.com/watch?v=Dbx7CTFID_g>
#### Description:
I am happy to present you Tetris. A game, almost everyone played before. For programming Tetris, I used C / C++ in Ubuntu.
I programmed Tetris object-oriented by additionally creating several files where every file is respondsible for a certain task.
To maintain a clean overview over the code, there are .h and .cpp files. The .h files contains all the function declaration
and the .cpp files contains the implementation of these functions.
I have the following files: TerminalManager (.h & .cpp), TetrisMain (.cpp), Tetromino (.h & .cpp) and Tetris (.h & .cpp).
I used ncurses for drawing on the terminal and for controls.
I am using an 1D - Field for the coordinates of all the pixels drawn on the terminal window.

Each file, as already stated, has its own functionality and responsibily.
Terminal Manager: Here and only here, all the ncurses stuff belongs to. We intialise ncurses, some colors and some important functions like: drawPixel (responsible for drawing a singular pixel with a certain color), drawStrings (for drawing Text like current Level), getUserInput (for catching inputs)

Tetromino: Here we are initialising all the different types of Tetrominos with their starting position and colors. Also contains some functions for keeping track of the current Position of the Tetromino.

Tetris: Here I have all the logic for the behaviour of the tetrominos.
For instance:
Checking if window is big enough. When the terminal is very small and one try to start Tetris, than the game is unplayable. Therefore, this is important.

Generating a random Tetromino: For a good Variety.

Drawing the border of the game: The borders should be visible, so the player knows, how far he can go to the right or to the left.

A function which iterates through the field and draw all the pixels with their position and color: The field is a 1D array.

Moving the pixels (either down, left or right): By default, the pixels (or tetrominos) are moving with a certain speed down. The player can either speed up the moving down event
through pressing the down key or through hard drop by pressing the space key.

Speed of the pixels for the downfall: Depending on the current level, the speed is either higher or lower.

Deleting a full row: In every update cycle, there is a check if there is a full row (10 pixels in one row). When this condition is true, this row is deleted.

Shifting the upper rows down: After removing a certain row, the upper rows need to shift down.

Rotations (clock and anticlockwise): One can rotate the tetromino either clock wise or anticlock wise. The rotation keys are by default "a" and "s". These are changeable in the command line though.

Hard drops: By pressing space, the current Tetromino is dropped to the lowest possible row.

Ghost tetromino to visualise where the tetromino is currently falling.

Statistics: To the left side of the game, there are statistics of every tetromino spawned and placed in the game.

Drawing of the next incoming tetromino.

Play function gathering all the functions and logic together.

TetrisMain: Initialising all the colors, handling the command line (user is able to choose starting level, and to modify the keybinds),
calls the play function to start the game.

(I wrote comments for every the function in the files, but in German. Sorry for that.)
(The game looks a bit buggy on video, but once u downloaded it urself, it should urn fluently.)
I hope you like the Idea :)


