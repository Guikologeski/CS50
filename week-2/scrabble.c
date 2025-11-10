/**
 * scrabble.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 2 (Week 2 - Scrabble).
 * This program simulates a simple Scrabble game.
 * It prompts two players for their words, calculates the
 * score for each word based on letter values, and
 * declares the winner or a tie.
 */

#include <cs50.h>    // For get_string()
#include <ctype.h>   // For isupper() and islower()
#include <stdio.h>   // For printf()
#include <string.h>  // For strlen()

// Array mapping letters A-Z to their Scrabble point values
// Index 0 = 'A', Index 1 = 'B', etc.
int POINTS[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

// --- Function Prototypes ---
int compute_score(string word);

// --- Main Function (Entry Point) ---
int main(void)
{
    // 1. Get input words from both players
    string word1 = get_string("Player 1: ");
    string word2 = get_string("Player 2: ");

    // 2. Calculate the score for each word
    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    // 3. Compare scores and print the winner
    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }
    else if (score1 < score2)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        // If scores are equal
        printf("Tie!\n");
    }
}

// --- Function Implementations ---

/**
 * Function: compute_score
 * Calculates and returns the Scrabble score for a given word.
 * It handles both uppercase and lowercase letters.
 * Non-alphabetic characters are ignored (score 0).
 */
int compute_score(string word)
{
    // Initialize the total score for the word
    int score = 0;

    // Iterate over each character in the word
    // 'len' is calculated once at the start for efficiency
    for (int i = 0, len = strlen(word); i < len; i++)
    {
        // Check if the character is an uppercase letter
        if (isupper(word[i]))
        {
            // Convert the character's ASCII value to a 0-25 index
            // e.g., 'A' (ASCII 65) - 'A' (ASCII 65) = 0
            // e.g., 'B' (ASCII 66) - 'A' (ASCII 65) = 1
            // This index is used to look up the score in the POINTS array
            score += POINTS[word[i] - 'A'];
        }
        // Check if the character is a lowercase letter
        else if (islower(word[i]))
        {
            // Convert the character's ASCII value to a 0-25 index
            // e.g., 'a' (ASCII 97) - 'a' (ASCII 97) = 0
            // e.g., 'b' (ASCII 98) - 'a' (ASCII 97) = 1
            score += POINTS[word[i] - 'a'];
        }
        // If the character is not a letter (e.g., '!', '?'),
        // it is ignored, and no points are added.
    }

    // Return the final calculated score
    return score;
}