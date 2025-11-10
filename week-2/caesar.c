/**
 * caesar.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 2 (Week 2 - Caesar).
 * This program encrypts a user-provided message using the
 * Caesar cipher, which shifts each letter by a key 'k'.
 * The key 'k' must be provided as a command-line argument.
 */

#include <cs50.h>    // For get_string()
#include <ctype.h>   // For isdigit(), isupper(), islower()
#include <stdio.h>   // For printf()
#include <stdlib.h>  // For atoi() (convert string to int)
#include <string.h>  // For strlen()

// --- Function Prototypes ---
bool only_digits(string s);
char rotate(char c, int k);

// --- Main Function (Entry Point) ---
// 'argc' is the argument count (number of strings in argv)
// 'argv' is the argument vector (an array of strings)
int main(int argc, string argv[])
{
    // 1. Validate Command-Line Arguments
    // Check if exactly two arguments are present:
    // argv[0] is the program name (e.g., ./caesar)
    // argv[1] should be the key
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        // Return 1 to indicate an error occurred
        return 1;
    }

    // Check if the key (argv[1]) contains only digits
    if (!only_digits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    // 2. Process the Key
    // Convert the key from a string to an integer
    int key = atoi(argv[1]);

    // 3. Get Plaintext
    // Prompt the user for the text to encrypt
    string plaintext = get_string("plaintext: ");

    // 4. Encrypt and Print Ciphertext
    printf("ciphertext: ");

    // Iterate over each character in the plaintext
    for (int i = 0, len = strlen(plaintext); i < len; i++)
    {
        // Rotate the character and print it immediately
        printf("%c", rotate(plaintext[i], key));
    }
    // Print a newline after the ciphertext is complete
    printf("\n");

    // Return 0 to indicate successful execution
    return 0;
}

// --- Function Implementations ---

/**
 * Function: only_digits
 * Checks if a given string 's' contains only digit characters.
 * Used to validate the command-line key.
 */
bool only_digits(string s)
{
    // Iterate over each character in the string
    for (int i = 0, len = strlen(s); i < len; i++)
    {
        // isdigit() returns false if the char is not 0-9
        if (!isdigit(s[i]))
        {
            return false; // Found a non-digit, key is invalid
        }
    }
    return true; // All characters were digits, key is valid
}

/**
 * Function: rotate
 * Rotates a single character 'c' by 'k' positions.
 * Preserves case (upper/lower) and ignores non-alphabetic chars.
 */
char rotate(char c, int k)
{
    // Check if the character is an uppercase letter
    if (isupper(c))
    {
        // 1. (c - 'A'): Convert ASCII 'A'-'Z' to 0-25 index.
        // 2. (+ k):      Add the key (shift).
        // 3. (% 26):     Wrap around the alphabet (e.g., Z+1 becomes A).
        // 4. (+ 'A'):    Convert 0-25 index back to ASCII 'A'-'Z'.
        return (char) ((((c - 'A') + k) % 26) + 'A');
    }
    // Check if the character is a lowercase letter
    else if (islower(c))
    {
        // Same logic as uppercase, but with 'a' as the base
        // 1. (c - 'a'): Convert ASCII 'a'-'z' to 0-25.
        // 2. (+ k):      Add the key.
        // 3. (% 26):     Wrap around.
        // 4. (+ 'a'):    Convert 0-25 back to ASCII 'a'-'z'.
        return (char) ((((c - 'a') + k) % 26) + 'a');
    }
    // If the character is not alphabetic (e.g., '!', ' ', '5')
    else
    {
        // Return the character unchanged
        return c;
    }
}