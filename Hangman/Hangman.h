#ifndef HANGMAN_H
#define HANGMAN_H

#include <string>
#include <vector>

class Hangman
{
private:
    std::string word;
    std::string displayedWord;
    std::vector<char> guessedLetters;
    std::vector<std::string> possibleWords;
    int incorrectGuesses;
    int wins;
    int losses;
    std::string scoreFileName;

    void loadScore();
    void saveScore() const;
    void chooseWord();
    void displayGame() const;
    void displayHangman() const;
    bool wasGuessed(char letter) const;
    void processGuess(char letter);
    bool hasWon() const;
    bool hasLost() const;

public:
    Hangman(const std::string& fileName);

    void playGame();
    void displayScore() const;
};

#endif
