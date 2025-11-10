/**
 * mario.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 1 (Week 1 - Mario More).
 * This program recreates the adjacent pyramids from Super Mario Brothers.
 * It prompts the user for a height (between 1 and 8) and
 * prints the pyramids using hash symbols (#).
 */

#include <cs50.h>    // For the get_int() function
#include <stdio.h>   // For the printf() function

// --- Function Prototypes ---
int get_height(void);
void print_pyramids(int height);

// --- Main Function (Entry Point) ---
int main(void)
{
    // 1. Get pyramid height from the user
    // The get_height() function ensures the value is between 1 and 8
    int height = get_height();

    // 2. Print the pyramids
    // Calls the function to print the structure based on the height
    print_pyramids(height);
}

// --- Function Implementations ---

/**
 * Function: get_height
 * Prompts the user for the pyramid height.
 * It uses a do-while loop to ensure the user
 * inputs an integer between 1 and 8, inclusive.
 */
int get_height(void)
{
    int height;
    do
    {
        // Prompt the user for the height
        height = get_int("Height: ");
    }
    // Repeat the prompt if the value is not in the valid range [1, 8]
    while (height <= 0 || height > 8);

    return height;
}

/**
 * Function: print_pyramids
 * Prints the double pyramids of the specified height.
 * This function uses nested loops to build the structure.
 */
void print_pyramids(int height)
{
    // Main loop: iterates through each row (from 1 to height)
    // 'i' represents the current row number (and also the number of hashes)
    for (int i = 1; i <= height; i++)
    {
        // --- Left Pyramid ---

        // 1. Print spaces for alignment
        // The number of spaces is (height - current_row)
        for (int j = 0; j < height - i; j++)
        {
            printf(" ");
        }

        // 2. Print hashes for the left pyramid
        // The number of hashes is equal to the current row number ('i')
        for (int k = 0; k < i; k++)
        {
            printf("#");
        }

        // --- Gutter ---
        // 3. Print the gap between pyramids (always 2 spaces)
        printf("  ");

        // --- Right Pyramid ---
        // 4. Print hashes for the right pyramid
        // This loop is identical to the left pyramid's hash loop
        for (int k = 0; k < i; k++)
        {
            printf("#");
        }

        // --- End of Row ---
        // 5. Move to the next line to start the next row
        printf("\n");
    }
}