/**
 * readability.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 2 (Week 2 - Readability).
 * This program takes a text as input and calculates its
 * (U.S.) grade level using the Coleman-Liau index.
 */

#include <cs50.h>    // For get_string()
#include <ctype.h>   // For isalpha()
#include <math.h>    // For round()
#include <stdio.h>   // For printf()
#include <string.h>  // For strlen()

// --- Function Prototypes ---
int count_letters(string text);
int count_words(string text);
int count_sentences(string text);
int get_reading_level(string text, int letters, int words, int sentences);
void print_reading_level(int reading_level);

// --- Main Function (Entry Point) ---
int main(void)
{
    // 1. Get text input from the user
    string text = get_string("Text: ");

    // 2. Count the number of letters, words, and sentences in the text
    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    // 3. Calculate the reading level using the counts
    int reading_level = get_reading_level(text, letters, words, sentences);

    // 4. Print the final grade level
    print_reading_level(reading_level);
}

// --- Function Implementations ---

/**
 * Function: count_letters
 * Iterates through the text and counts all alphabetic characters.
 */
int count_letters(string text)
{
    int letters = 0;
    // Iterate over each character in the string
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        // Use isalpha() to check if the char is an alphabetic letter
        if (isalpha(text[i]))
        {
            letters++;
        }
    }
    return letters;
}

/**
 * Function: count_words
 * Iterates through the text and counts words.
 * Assumes words are separated by a single space.
 */
int count_words(string text)
{
    // Initialize to 1, as a text always has at least one word
    // (based on problem set assumptions)
    int words = 1;
    // Iterate over each character
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        // Check if the character is a space
        // Each space signifies the start of a new word
        if (text[i] == ' ')
        {
            words++;
        }
    }
    return words;
}

/**
 * Function: count_sentences
 * Iterates through the text and counts sentences.
 * A sentence is defined as ending in '.', '!', or '?'.
 */
int count_sentences(string text)
{
    int sentences = 0;
    // Iterate over each character
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        // Check for sentence-ending punctuation
        if (text[i] == '.' || text[i] == '!' || text[i] == '?')
        {
            sentences++;
        }
    }
    return sentences;
}

/**
 * Function: get_reading_level
 * Calculates the Coleman-Liau index.
 * Formula: index = 0.0588 * L - 0.296 * S - 15.8
 * L = average letters per 100 words
 * S = average sentences per 100 words
 */
int get_reading_level(string text, int letters, int words, int sentences)
{
    // L: average number of letters per 100 words
    // S: average number of sentences per 100 words
    // We must cast 'words' to (float) to force floating-point
    // division, otherwise we would get 0 from integer division.
    float L = (letters / (float) words) * 100;
    float S = (sentences / (float) words) * 100;

    // Apply the Coleman-Liau formula
    float level = 0.0588 * L - 0.296 * S - 15.8;

    // Round the resulting index to the nearest integer
    int reading_level = round(level);

    return reading_level;
}

/**
 * Function: print_reading_level
 * Prints the calculated grade level according to the
 * problem set's specific output requirements.
 */
void print_reading_level(int reading_level)
{
    // Handle the special case for levels less than 1
    if (reading_level < 1)
    {
        printf("Before Grade 1\n");
    }
    // Handle the special case for levels