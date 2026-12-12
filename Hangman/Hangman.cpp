#include "Hangman.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <random>

Hangman::Hangman(const std::string& fileName)
    : incorrectGuesses(0), wins(0), losses(0), scoreFileName(fileName)
{
    possibleWords = {
        "PROGRAM",
        "VECTOR",
        "FUNCTION",
        "CLASS",
        "COMPUTER",
        "LOOP",
        "VARIABLE",
        "INHERITANCE"
    };

    loadScore();
}

void Hangman::loadScore()
{
    std::ifstream input(scoreFileName);

    if (input.is_open())
    {
        // A valid score file contains two integers: wins and losses.
        if (!(input >> wins >> losses))
        {
            wins = 0;
            losses = 0;
            std::cout << "Warning: The score file was invalid. Scores were reset.\n";
        }
    }
    // If the file does not exist yet, wins and losses remain at zero.
}

void Hangman::saveScore() const
{
    std::ofstream output(scoreFileName);

    if (!output)
    {
        std::cout << "Error: Could not save the score file.\n";
        return;
    }

    output << wins << " " << losses;
}

void Hangman::chooseWord()
{
    std::random_device randomDevice;
    std::mt19937 generator(randomDevice());
    std::uniform_int_distribution<std::size_t> distribution(
        0, possibleWords.size() - 1);

    word = possibleWords[distribution(generator)];
    displayedWord = std::string(word.length(), '_');
}

void Hangman::displayGame() const
{
    std::cout << "\nWord: ";

    // A for loop displays each letter or underscore.
    for (char letter : displayedWord)
    {
        std::cout << letter << ' ';
    }

    std::cout << "\nIncorrect guesses: " << incorrectGuesses << "/6";
    std::cout << "\nGuessed letters: ";

    for (char letter : guessedLetters)
    {
        std::cout << letter << ' ';
    }

    std::cout << '\n';
    displayHangman();
}

void Hangman::displayHangman() const
{
    // Each vector element is one stage of the Hangman picture.
    std::vector<std::string> stages = {
        "  +---+\n  |   |\n      |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n      |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n  |   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|   |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n      |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n /    |\n      |\n=========\n",
        "  +---+\n  |   |\n  O   |\n /|\\  |\n / \\  |\n      |\n=========\n"
    };

    std::cout << stages[incorrectGuesses];
}

bool Hangman::wasGuessed(char letter) const
{
    // Search the vector of letters already guessed by the player.
    for (char guessedLetter : guessedLetters)
    {
        if (guessedLetter == letter)
        {
            return true;
        }
    }

    return false;
}

void Hangman::processGuess(char letter)
{
    guessedLetters.push_back(letter);
    bool correctGuess = false;

    // Check every position in the word for the guessed letter.
    for (std::size_t i = 0; i < word.length(); ++i)
    {
        if (word[i] == letter)
        {
            displayedWord[i] = letter;
            correctGuess = true;
        }
    }

    if (correctGuess)
    {
        std::cout << "Correct guess!\n";
    }
    else
    {
        ++incorrectGuesses;
        std::cout << "Incorrect guess.\n";
    }
}

bool Hangman::hasWon() const
{
    return displayedWord == word;
}

bool Hangman::hasLost() const
{
    return incorrectGuesses >= 6;
}

void Hangman::playGame()
{
    chooseWord();
    incorrectGuesses = 0;
    guessedLetters.clear();

    while (!hasWon() && !hasLost())
    {
        displayGame();

        std::cout << "Enter one letter: ";
        std::string input;
        std::getline(std::cin, input);

        if (input.length() != 1)
        {
            std::cout << "Invalid input. Enter exactly one letter.\n";
        }
        else
        {
            char letter = static_cast<char>(
                std::toupper(static_cast<unsigned char>(input[0])));

            if (!std::isalpha(static_cast<unsigned char>(letter)))
            {
                std::cout << "Invalid input. Enter a letter from A to Z.\n";
            }
            else if (wasGuessed(letter))
            {
                std::cout << "You already guessed that letter.\n";
            }
            else
            {
                processGuess(letter);
            }
        }
    }

    displayGame();

    if (hasWon())
    {
        ++wins;
        std::cout << "\nYou won! The word was " << word << ".\n";
    }
    else
    {
        ++losses;
        std::cout << "\nYou lost. The correct word was " << word << ".\n";
    }

    saveScore();
    displayScore();
}

void Hangman::displayScore() const
{
    std::cout << "Score: " << wins << " win(s), " << losses << " loss(es).\n";
}
