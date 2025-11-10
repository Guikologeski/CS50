/**
 * cash.c
 *
 * Author: Guilherme Kologeski 
 *
 * Implements CS50 Problem Set 1 (Week 1 - Cash).
 * This program calculates the minimum number of coins (quarters, dimes,
 * nickels, pennies) required to give a customer their change,
 * based on an amount in cents provided by the user.
 *
 * The program uses a "greedy algorithm," which, at each step,
 * takes the largest possible coin value that does not exceed
 * the remaining amount of change.
 */

#include <cs50.h>    // For the get_int() function
#include <stdio.h>   // For the printf() function

// --- Function Prototypes ---
int get_cents(void);
int calculate_quarters(int cents);
int calculate_dimes(int cents);
int calculate_nickels(int cents);
int calculate_pennies(int cents);
void print_total(int quarters, int dimes, int nickels, int pennies);

// --- Main Function (Entry Point) ---
int main(void)
{
    // 1. Get the change amount from the user
    // The get_cents() function ensures the value is >= 0
    int cents = get_cents();

    // 2. Calculate Quarters
    // Calculates how many 25-cent coins are needed
    int quarters = calculate_quarters(cents);
    // Updates the remaining cent value after using quarters
    cents -= quarters * 25;

    // 3. Calculate Dimes
    // Calculates how many 10-cent coins are needed from the *remaining* value
    int dimes = calculate_dimes(cents);
    // Updates the remaining value after using dimes
    cents -= dimes * 10;

    // 4. Calculate Nickels
    // Calculates how many 5-cent coins are needed from the *remaining* value
    int nickels = calculate_nickels(cents);
    // Updates the remaining value after using nickels
    cents -= nickels * 5;

    // 5. Calculate Pennies
    // The remaining value of 'cents' can now only be paid with pennies
    int pennies = calculate_pennies(cents);

    // 6. Print the result
    // Calls the function to sum and print the total number of coins
    print_total(quarters, dimes, nickels, pennies);
}

// --- Function Implementations ---

/**
 * Function: get_cents
 * Prompts the user for the amount of change owed.
 * It uses a do-while loop to ensure the user
 * inputs a positive value or zero.
 */
int get_cents(void)
{
    int cents;
    do
    {
        // Prompt the user for the amount
        cents = get_int("Change owed: ");
    }
    // Repeat the prompt as long as the input value is negative
    while (cents < 0);

    return cents;
}

/**
 * Function: calculate_quarters
 * Calculates the number of 25-cent coins.
 * This is the first step of the "greedy algorithm".
 */
int calculate_quarters(int cents)
{
    int quarters = 0;
    // Keep "taking" 25-cent coins as long as the
    // remaining amount is sufficient
    while (cents >= 25)
    {
        quarters++;     // Increment the coin counter
        cents -= 25;    // Subtract the coin's value from the total
    }
    return quarters;
}

/**
 * Function: calculate_dimes
 * Calculates the number of 10-cent coins (dimes)
 * from the *remaining* amount.
 */
int calculate_dimes(int cents)
{
    int dimes = 0;
    // Keep "taking" 10-cent coins
    while (cents >= 10)
    {
        dimes++;
        cents -= 10;
    }
    return dimes;
}

/**
 * Function: calculate_nickels
 * Calculates the number of 5-cent coins (nickels)
 * from the *remaining* amount.
 */
int calculate_nickels(int cents)
{
    int nickels = 0;
    // Keep "taking" 5-cent coins
    while (cents >= 5)
    {
        nickels++;
        cents -= 5;
    }
    return nickels;
}

/**
 * Function: calculate_pennies
 * Calculates the number of 1-cent coins (pennies)
 * from the *remaining* amount.
 * Since 1 is the smallest unit, this function essentially
 * returns the final value of 'cents'.
 */
int calculate_pennies(int cents)
{
    int pennies = 0;
    // Keep "taking" 1-cent coins
    while (cents >= 1)
    {
        pennies++;
        cents -= 1;
    }
    return pennies;
}

/**
 * Function: print_total
 * Sums the number of each type of coin and prints the
 * final total, followed by a newline.
 */
void print_total(int quarters, int dimes, int nickels, int pennies)
{
    // Sum the total number of coins
    int total = quarters + dimes + nickels + pennies;

    // Print the final result, as required by the problem set
    printf("%i\n", total);
}