# C++ Hangman Game

A simple Hangman word-guessing game created using C++ for a college programming assignment. The program randomly selects a word from a list of programming-related terms, and the player tries to guess the word one letter at a time.

The game allows up to six incorrect guesses before the player loses. It includes input validation, duplicate-letter detection, Hangman ASCII art, and a win/loss score system. The player's scores are saved to a text file so they can be loaded again the next time the program runs.

## Instructions for Build and Use

### Steps to build and/or run the software:

1. Install a C++ compiler, such as GCC through MSYS2.
2. Open the project folder in Visual Studio Code:
   `C:\college\C++\Projects\Hangman`
3. Open the VS Code terminal and compile the program using:

   ```powershell
   g++ -std=c++17 -Wall -Wextra -pedantic main.cpp Hangman.cpp -o Hangman.exe
   ```

4. Run the compiled program using:

   ```powershell
   .\Hangman.exe
   ```

### Instructions for using the software:

1. Start the program. A random programming-related word will be selected and displayed as underscores.
2. Enter one letter at a time to guess the hidden word. Lowercase letters are accepted and converted to uppercase.
3. Try to guess the word before making six incorrect guesses.
4. Correct guesses reveal matching letters. Incorrect guesses advance the Hangman drawing.
5. After winning or losing, the program updates and saves the score in `hangman_score.txt`.
6. Choose `Y` to play again or `N` to exit the game. The final win/loss score is displayed when exiting.

## Development Environment

To recreate the development environment, you need the following software and/or libraries with the specified versions:

* **Programming Language:** C++
* **C++ Standard:** C++17
* **Compiler:** GCC 16.2.0 (MSYS2 UCRT64)
* **Code Editor:** Visual Studio Code
* **Operating System:** Windows
* **Libraries:** C++ Standard Library only; no external libraries required.
* **Headers Used:** `<cctype>`, `<fstream>`, `<iostream>`, `<random>`, `<string>`, and `<vector>`.

## Useful Websites to Learn More

I found these websites useful in developing this software:

* [W3Schools - C++ Tutorial](https://www.w3schools.com/cpp/)
* [cplusplus.com - C++ Reference](https://cplusplus.com/reference/)
* [Microsoft Learn - Visual Studio Code C++](https://code.visualstudio.com/docs/languages/cpp)
* [MSYS2 - Installation and Documentation](https://www.msys2.org/)

## Future Work

The following items I plan to fix, improve, and/or add to this project in the future:

* [ ] Add more words to the possible word list to make the game more challenging.
* [ ] Add difficulty levels with different numbers of allowed incorrect guesses.
* [ ] Improve the game interface and add more visual features.
* [ ] Add categories for different types of words, such as programming, technology, and general knowledge.
* [ ] Improve input handling to account for unexpected user input.
* [ ] Add a feature to display the player's win percentage.
