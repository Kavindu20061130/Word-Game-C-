// Name:Wijekumara Kavindu Akash
// Student Number:10687621

/* This file is provided to you as a starting point for the C program of Assignment 2
 of Programming Fundamentals in Semester 1, 2026.  It mainly provides you with a suitable list of words.
 Please use this file as the basis for your assignment work.  You are not required to reference it. */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define WORDS 30      // total words in the candidate list
#define WORD_LENGTH 25    // max length of each word
#define TEST_SIZE 5   //default number of words per test

/* This function receives an integer value greater than 1 as a parameter
 * and returns a randomly generated integer between 1 and the given value
 * (inclusive). Call this function in the main program.
 */
int random_sample(int value) {
    if (value <= 1) {
        return 1;   // fallback for invalid input
    }

    return rand() % value + 1;
}

/* This function counts how many vowels are in a word
   It goes through each letter and checks if it is A, E, I, O, or U */
int countVowels(char word[]) {

    int count = 0;
    // This keeps track of how many vowels we find in the word

    for (int i = 0; word[i] != '\0'; i++) {
        // This loop goes through every letter in the word one by one

        char ch = toupper((unsigned char)word[i]);
        // This converts the letter to uppercase so comparison is easier

        if (ch == 'A' || ch == 'E' || ch == 'I' || ch == 'O' || ch == 'U') {
            // This checks if the letter is a vowel

            count++;
            // If it is a vowel, we increase the count by 1
        }
    }

    return count;
    // Finally we return the total number of vowels found
}


/* This function returns correct ordinal suffix like st, nd, rd, th
   So it helps to display numbers like 1st, 2nd, 3rd, 4th properly */
const char *getOrdinalSuffix(int number) {

    int mod100 = number % 100;
    // This gets last two digits to handle special cases like 11, 12, 13

    if (mod100 == 11 || mod100 == 12 || mod100 == 13) {
        // These numbers always use "th" even if they end in 1,2,3
        return "th";
    }

    switch (number % 10) {
        // This checks the last digit of the number

        case 1: return "st";  // Example: 1st, 21st
        case 2: return "nd";  // Example: 2nd, 22nd
        case 3: return "rd";  // Example: 3rd, 23rd
        default: return "th"; // All other numbers like 4th, 5th, 6th
    }
}


/* This function handles all questions and checks if user answer is correct
   It returns 1 if correct and 0 if wrong */
int askQuestion(char word[], int questionNum) {

    int wordLen = (int)strlen(word);
    // This stores how many letters are in the word

    if (questionNum == 1) {

        // This question asks how many letters are in the word
        int userAnswer;

        printf("How many letters does the word contain?\n> ");
        scanf("%d", &userAnswer);
        // Taking user input

        int correct = wordLen;
        // Correct answer is just the length of the word

        if (userAnswer == correct) {
            printf("Correct!\n\n");
            return 1;
        } else {
            printf("Incorrect! Correct answer was %d.\n\n", correct);
            return 0;
        }
    }

    else if (questionNum == 2) {

        // This question asks how many vowels are in the word
        int userAnswer;

        printf("How many vowels does the word contain?\n> ");
        scanf("%d", &userAnswer);
        // Getting user answer

        int correct = countVowels(word);
        // We call the vowel counting function here

        if (userAnswer == correct) {
            printf("Correct!\n\n");
            return 1;
        } else {
            printf("Incorrect! Correct answer was %d.\n\n", correct);
            return 0;
        }
    }

    else if (questionNum == 3) {

        // This question asks how many consonants are in the word
        int userAnswer;

        printf("How many consonants does the word contain?\n> ");
        scanf("%d", &userAnswer);
        // Taking user input

        int correct = wordLen - countVowels(word);
        // Consonants = total letters minus vowels

        if (userAnswer == correct) {
            printf("Correct!\n\n");
            return 1;
        } else {
            printf("Incorrect! Correct answer was %d.\n\n", correct);
            return 0;
        }
    }

    else {

        // This question asks for a specific letter in the word
        int pos = random_sample(wordLen);
        // Picking a random position in the word

        const char *suffix = getOrdinalSuffix(pos);
        // Getting suffix like st, nd, rd, th

        printf("What is the %d%s letter of the word?\n> ", pos, suffix);

        char userAnswer[WORD_LENGTH];
        scanf("%s", userAnswer);
        // Taking user input

        for (int i = 0; userAnswer[i] != '\0'; i++) {
            userAnswer[i] = (char)toupper((unsigned char)userAnswer[i]);
        }
        // Converting input to uppercase for easy comparison

        char correctLetter = word[pos - 1];
        // Getting correct letter from the word

        if (userAnswer[0] == correctLetter && strlen(userAnswer) == 1) {
            // Checking if user typed only one correct letter

            printf("Correct!\n\n");
            return 1;
        } else {
            printf("Incorrect! Correct answer was %c.\n\n", correctLetter);
            return 0;
        }
    }
}


/* This function runs the whole game
   It selects random words, asks questions, and keeps score */
void playGame(char candidateWords[WORDS][WORD_LENGTH], int numWords) {

    char wordList[numWords][WORD_LENGTH];
    // This stores the random words selected for the game

    int usedIndex[WORDS] = {0};
    // This keeps track of words already used so no repetition happens

    for (int i = 0; i < numWords; i++) {

        int idx;

        do {
            idx = random_sample(WORDS) - 1;
            // Picking a random word index
        } while (usedIndex[idx]);

        usedIndex[idx] = 1;
        // Marking this word as used

        strcpy(wordList[i], candidateWords[idx]);
        // Copying selected word into game list
    }

    int questions[numWords];
    // This stores question types for each word

    if (numWords >= 4) {

        int base[4] = {1, 2, 3, 4};
        // Making sure all 4 question types are included

        for (int i = 3; i > 0; i--) {
            int j = random_sample(i + 1) - 1;
            int temp = base[i];
            base[i] = base[j];
            base[j] = temp;
        }
        // Shuffling question types so order is random

        for (int i = 0; i < 4; i++) {
            questions[i] = base[i];
        }

        for (int i = 4; i < numWords; i++) {
            questions[i] = random_sample(4);
        }
        // Filling remaining questions randomly

        for (int i = numWords - 1; i > 0; i--) {
            int j = random_sample(i + 1) - 1;
            int temp = questions[i];
            questions[i] = questions[j];
            questions[j] = temp;
        }
        // Final shuffle so questions appear in random order
    }

    else {
        for (int i = 0; i < numWords; i++) {
            questions[i] = random_sample(4);
        }
        // If words are less than 4, just assign random questions
    }

    int score = 0;
    // This stores the user's score

    for (int i = 0; i < numWords; i++) {

        printf("Word %d/%d: %s\n", i + 1, numWords, wordList[i]);
        // Showing each word to the user

        score += askQuestion(wordList[i], questions[i]);
        // Asking question and updating score
    }

    printf("Game Over. Your score is %d/%d.\n", score, numWords);
    // Showing final score at the end
}


int main() {

	// A list of words to choose from for the test.
    char candidateWords[WORDS][WORD_LENGTH] = {
        "HELLO", "GOODBYE", "NAME", "DAY", "NIGHT", "HOUR", "POTATO", "BIG", "SMALL", "GOOD", "BAD", "YES", "NO", "HOUSE", "QUESTION", "BALLOON", "CAT", "DUCK", "PIGEON", "POSTER", "TELEVISION", "SPY", "RIPPLE", "SUBSTANTIAL", "SNOW", "MAGNET", "TOWEL", "WALKING", "SPEAKER", "UNCHARACTERISTICALLY"
    };
srand(time(NULL));

printf("Welcome to English Tester Pro!\n\n");
// Showing welcome message when the program starts

char playAgain;

do {

    int numWords = 0;

    while (numWords < 1 || numWords > WORDS) {
        // Asking user to enter how many words they want in the test

        printf("How many words would you like in the test? (1-%d)\n> ", WORDS);
        scanf("%d", &numWords);
        // Reading user input

        if (numWords < 1 || numWords > WORDS) {
            // Checking if input is not valid

            printf("Please enter a number between 1 and %d.\n", WORDS);
            // Showing error message if input is wrong
        }
    }

    playGame(candidateWords, numWords);
    // Starting the game with selected number of words

    printf("\nWould you like to play again? (Y/N)\n> ");
    scanf(" %c", &playAgain);
    // Asking user if they want to play again

    printf("\n");
    // Adding space for better readability

} while (playAgain == 'Y' || playAgain == 'y');
// Repeating the game if user chooses Y or y

printf("Thanks for playing! Goodbye.\n");
// Showing exit message when user stops playing

return 0;
// Ending the program
}
