/**
 * credit.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 1 (Week 1 - Credit).
 * This program validates a credit card number using Luhn's Algorithm.
 * It then checks if the number corresponds to American Express,
 * MasterCard, or Visa, or if it's invalid.
 */

#include <cs50.h>    // For get_long()
#include <stdio.h>   // For printf()

// --- Function Prototypes ---
int check_number(long card);
int get_first_digits(long card);
int get_length(long card);
void check_card(int sum, int first_digits, int length);

// --- Main Function (Entry Point) ---
int main(void)
{
    // 1. Prompt user for the credit card number
    long card = get_long("Number: ");

    // 2. Validate the checksum using Luhn's Algorithm
    int sum = check_number(card);

    // 3. Get the first two digits to identify the card issuer
    int first_digits = get_first_digits(card);

    // 4. Get the total length of the card number
    int length = get_length(card);

    // 5. Check all conditions and print the final result
    check_card(sum, first_digits, length);
}

// --- Function Implementations ---

/**
 * Function: check_number
 * Implements Luhn's Algorithm to validate the card's checksum.
 * Iterates through the number from right to left.
 */
int check_number(long card)
{
    int pos = 0;  // Position of the digit (0 = rightmost)
    int sum = 0;  // The final sum for Luhn's algorithm

    // Loop through the card number digit by digit
    while (card > 0)
    {
        // Get the last digit
        int digit = card % 10;

        // Check if the digit is in an "even" or "odd" position
        if (pos % 2 == 0)
        {
            // "Even" position (0th, 2nd, 4th from right)
            // These digits are added directly to the sum
            sum += digit;
        }
        else
        {
            // "Odd" position (1st, 3rd, 5th from right)
            // These digits are multiplied by 2
            int product = digit * 2;

            if (product < 10)
            {
                // If product is a single digit (e.g., 3*2=6), add it
                sum += product;
            }
            else
            {
                // If product is two digits (e.g., 7*2=14),
                // add the *digits* of the product (1 + 4)
                sum += (product / 10) + (product % 10);
            }
        }

        card /= 10; // Move to the next digit (integer division)
        pos++;      // Increment the position
    }

    return sum; // Return the final checksum
}

/**
 * Function: get_first_digits
 * Isolates the first two digits of the card number.
 * Keeps dividing by 10 until only two digits remain.
 */
int get_first_digits(long card)
{
    // Reduce the number until it is less than 100
    while (card > 100)
    {
        card /= 10;
    }

    int first_digits = card;
    return first_digits;
}

/**
 * Function: get_length
 * Calculates the total number of digits in the card number.
 */
int get_length(long card)
{
    int length = 0;

    // Count digits by repeatedly dividing by 10
    while (card > 0)
    {
        card /= 10;
        length++;
    }

    return length;
}

/**
 * Function: check_card
 * Determines and prints the card type (AMEX, MASTERCARD, VISA)
 * or INVALID based on the checksum, first digits, and length.
 */
void check_card(int sum, int first_digits, int length)
{
    // First, check if the checksum is valid (must end in 0)
    if (sum % 10 == 0)
    {
        // Checksum is valid. Now identify the card type.

        // MASTERCARD: 16 digits, starts with 51-55
        if ((first_digits >= 51 && first_digits <= 55) && length == 16)
        {
            printf("MASTERCARD\n");
        }
        // VISA: 13 or 16 digits, starts with 4
        // (first_digits / 10 == 4 checks the very first digit)
        else if (first_digits / 10 == 4 && (length == 13 || length == 16))
        {
            printf("VISA\n");
        }
        // AMEX: 15 digits, starts with 34 or 37
        else if ((first_digits == 34 || first_digits == 37) && length == 15)
        {
            printf("AMEX\n");
        }
        else
        {
            // Valid checksum, but does not match known types
            printf("INVALID\n");
        }
    }
    else
    {
        // Checksum failed
        printf("INVALID\n");
    }
}