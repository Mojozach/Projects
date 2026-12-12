#include "Hangman.h"

#include <iostream>
#include <string>

bool wantsToPlayAgain()
{
    while (true)
    {
        std::cout << "Would you like to play again? (y/n): ";
        std::string answer;
        std::getline(std::cin, answer);

        if (answer == "y" || answer == "Y")
        {
            return true;
        }
        else if (answer == "n" || answer == "N")
        {
            return false;
        }
        else
        {
            std::cout << "Invalid answer. Please enter y or n.\n";
        }
    }
}

int main()
{
    // The constructor reads the saved score from this file.
    Hangman game("hangman_score.txt");

    bool playAgain = true;

    do
    {
        game.playGame();
        playAgain = wantsToPlayAgain();
    }
    while (playAgain);

    std::cout << "\nThanks for playing Hangman!\n";
    game.displayScore();

    return 0;
}
