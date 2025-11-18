1. Project Title 
Sudoku 4x4

2. Description: What does your project do? 

This project is a simple, interactive 4x4 Sudoku game developed using the C programming language. It's designed to practice logic building, puzzle generation, and user interaction.  
Key Features
Difficulty Selection (Easy, Medium, Hard) determines the number of pre-filled cells (8, 6, or 4, respectively).  
Unique Puzzle Generation through randomization of a base 4x4 Sudoku solution. 

3. Features:
   List the main features of your project  Input Validation that prevents editing fixed clues and checks for valid coordinates/numbers (1–4).  
Game Constraints: Tracks a maximum of 5 mistakes and enforces a 60-second time limit per move.  
Ending Conditions for solving the puzzle, exceeding the mistake/time limits, or manual quitting ('q').  

4. Technologies Used: Programming language, libraries, etc.
 The program is written in C and utilizes fundamental programming concepts from the course, including:  
Data Structures: 2D Arrays (for the board, solution, and fixed cells).
Modularity: Functions (randomize, printBoard, removeCells, etc.).
Control Flow: Loops and Conditional statements (if/else).
Utilities: Random number generation (rand(), srand()), Time handling (time(), difftime()), and Character processing (isdigit(), tolower()).

5. How to Run (User Interaction)
The game operates via a Command Line Interface (CLI).  
Start Program: The user would execute the compiled C program.
Select Difficulty: Choose 1, 2, or 3 from the menu for Easy, Medium, or Hard.  
Enter Move: In the game loop, the user enters their move by typing the row, column, and number sequentially (e.g., 1 3 2).  
Quit: The user can type 'q' at any time to quit the game and see the full solution.

6. Author
Sabeerah Sabih
CT-122
