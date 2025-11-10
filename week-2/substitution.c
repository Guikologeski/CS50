/**
 * substitution.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 2 (Week 2 - Substitution).
 * This program encrypts a message using a substitution cipher.
 * The 26-letter substitution key must be provided as a
 * command-line argument.
 */

#include <cs50.h>    // For get_string()
#include <ctype.h>   // For isalpha(), isupper(), islower(), toupper(), tolower()
#include <stdio.h>   // For printf()
#include <stdlib.h>  // (Not strictly used here, but often paired with string.h)
#include <string.h>  // For strlen()

// --- Function Prototypes ---
bool only_alpha(string s);
bool no_repeated_characters(string s);
char encipher_char(string s, char c);

// --- Main Function (Entry Point) ---
int main(int argc, string argv[])
{
    // 1. Validate Command-Line Arguments
    // Check if exactly one argument (the key) is provided
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1; // Return error
    }

    // --- 2. Validate the Key ---

    // Check 2a: Key must contain exactly 26 characters
    if (strlen(argv[1]) != 26)
    {
        printf("Key must contain 26 characters\n");
        return 1; // Return error
    }

    // Check 2b: Key must only contain alphabetic characters
    if (!only_alpha(argv[1]))
    {
        printf("Key must only contain alphabetic characters\n");
        return 1; // Return error
    }

    // Check 2c: Key must not contain repeated characters
    if (!no_repeated_characters(argv[1]))
    {
        printf("Key must not contain repeated characters\n");
        return 1; // Return error
    }

    // --- 3. Get Plaintext ---
    // All validations passed, prompt the user for text
    string plaintext = get_string("plaintext: ");

    // --- 4. Encipher and Print ---
    printf("ciphertext: ");

    // Iterate over each character of the plaintext
    for (int i = 0, len = strlen(plaintext); i < len; i++)
    {
        // Encipher one character at a time and print it
        printf("%c", encipher_char(argv[1], plaintext[i]));
    }
    // Print the final newline
    printf("\n");

    return 0; // Success
}

// --- Function Implementations ---

/**
 * Function: only_alpha
 * Checks if a given string 's' contains only alphabetic characters.
 */
bool only_alpha(string s)
{
    for (int i = 0, len = strlen(s); i < len; i++)
    {
        // isalpha() returns false if the char is not a letter
        if (!isalpha(s[i]))
        {
            return false; // Found a non-alphabetic char
        }
    }
    return true; // All characters are alphabetic
}

/**
 * Function: no_repeated_characters
 * Checks if a string 's' contains any repeated characters (case-insensitive).
 * NOTE: This function modifies the string 's' by converting it to uppercase.
 */
bool no_repeated_characters(string s)
{
    // First, normalize the entire key to uppercase for easy comparison
    for (int i = 0, len = strlen(s); i < len; i++)
    {
        s[i] = toupper(s[i]);
    }

    // Use a nested loop to compare each character with every
    // other character that comes after it.
    for (int i = 0, len = strlen(s); i < len; i++)
    {
        // The inner loop starts from 'i + 1' to avoid self-comparison
        for (int j = i + 1; j < len; j++)
        {
            // If a match is found, a character is repeated
            if (s[i] == s[j])
            {
                return false; // Found a repeated character
            }
        }
    }

    return true; // No repeated characters were found
}

/**
 * Function: encipher_char
 * Enciphers a single character 'c' using the key 's'.
 * Preserves the original case of 'c' and ignores non-alphabetic chars.
 */
char encipher_char(string s, char c)
{
    // Check if the plaintext character is uppercase
    if (isupper(c))
    {
        // 1. (c - 'A'): Convert ASCII 'A'-'Z' to index 0-25.
        // 2. s[index]:   Get the corresponding cipher char from the key.
        // 3. toupper():  Ensure the output is uppercase, as required.
        int index = c - 'A';
        return (char) toupper(s[index]);
    }
    // Check if the plaintext character is lowercase
    else if (islower(c))
    {
        // 1. (c - 'a'): Convert ASCII 'a'-'z' to index 0-25.
        // 2. s[index]:   Get the corresponding cipher char from the key.
        // 3. tolower():  Ensure the output is lowercase, as required.
        int index = c - 'a';
        return (char) tolower(s[index]);
    }
    // If 'c' is not an alphabetic character
    else
    {
        return c; // Return the character unchanged
    }
}