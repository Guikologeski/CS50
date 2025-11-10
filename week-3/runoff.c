/**
 * runoff.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 3 (Week 3 - Runoff).
 * This program simulates a rank-choice (instant runoff) election.
 * It takes a list of candidates as command-line arguments,
 * prompts for voter preferences, and then simulates rounds
 * of voting, eliminating the last-place candidate until
 * a winner with a majority is found or a tie is declared.
 */

#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max voters and candidates
#define MAX_VOTERS 100
#define MAX_CANDIDATES 9

// preferences[i][j] is jth preference for voter i
int preferences[MAX_VOTERS][MAX_CANDIDATES];

// Candidates have name, vote count, eliminated status
typedef struct
{
    string name;
    int votes;
    bool eliminated;
} candidate;

// Array of candidates
candidate candidates[MAX_CANDIDATES];

// Numbers of voters and candidates
int voter_count;
int candidate_count;

// --- Function Prototypes ---
bool vote(int voter, int rank, string name);
void tabulate(void);
bool print_winner(void);
int find_min(void);
bool is_tie(int min);
void eliminate(int min);

// --- Main Function (Entry Point) ---
int main(int argc, string argv[])
{
    // Check for invalid usage (must have at least one candidate)
    if (argc < 2)
    {
        printf("Usage: runoff [candidate ...]\n");
        return 1;
    }

    // Populate array of candidates from command-line arguments
    candidate_count = argc - 1;
    if (candidate_count > MAX_CANDIDATES)
    {
        printf("Maximum number of candidates is %i\n", MAX_CANDIDATES);
        return 2;
    }
    // Initialize each candidate's struct
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i].name = argv[i + 1];
        candidates[i].votes = 0;
        candidates[i].eliminated = false;
    }

    // Get the number of voters
    voter_count = get_int("Number of voters: ");
    if (voter_count > MAX_VOTERS)
    {
        printf("Maximum number of voters is %i\n", MAX_VOTERS);
        return 3;
    }

    // Keep querying for votes from each voter
    for (int i = 0; i < voter_count; i++)
    {
        // Query for each rank (from 1st choice to last)
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            // Record vote, unless it's invalid (e.g., name not found)
            if (!vote(i, j, name))
            {
                printf("Invalid vote.\n");
                return 4;
            }
        }
        printf("\n"); // Separate each voter's ballot
    }

    // Main election loop: Keep holding runoffs until winner exists
    while (true)
    {
        // Calculate votes given remaining candidates
        tabulate();

        // Check if election has been won (candidate has > 50% vote)
        bool won = print_winner();
        if (won)
        {
            break; // Exit loop if a winner is found
        }

        // If no winner, find the minimum vote count among
        // remaining candidates
        int min = find_min();

        // Check if the election is a tie
        // (all remaining candidates have the same 'min' votes)
        bool tie = is_tie(min);

        // If tie, everyone remaining wins
        if (tie)
        {
            for (int i = 0; i < candidate_count; i++)
            {
                if (!candidates[i].eliminated)
                {
                    printf("%s\n", candidates[i].name);
                }
            }
            break; // Exit loop
        }

        // If no winner and no tie, eliminate the last-place candidate(s)
        eliminate(min);

        // Reset vote counts back to zero for the next round
        for (int i = 0; i < candidate_count; i++)
        {
            candidates[i].votes = 0;
        }
    }
    return 0; // Success
}

// --- Function Implementations (Completed by user) ---

/**
 * Function: vote
 * Records a single preference for a voter.
 * 'voter' is the index of the voter.
 * 'rank' is the preference rank (0 = 1st choice, 1 = 2nd choice, ...).
 * 'name' is the name of the candidate.
 * Returns true if the vote is valid, false if candidate name not found.
 */
bool vote(int voter, int rank, string name)
{
    // Iterate through the global 'candidates' array
    for (int i = 0; i < candidate_count; i++)
    {
        // Check if the provided name matches a candidate's name
        if (strcmp(candidates[i].name, name) == 0)
        {
            // If match found, store the *index* of the candidate
            // in the voter's preference array
            preferences[voter][rank] = i;
            return true; // Vote successfully recorded
        }
    }
    // If no match is found after checking all candidates
    return false; // Invalid vote
}

/**
 * Function: tabulate
 * Updates the 'votes' count for all non-eliminated candidates.
 * This function is called at the start of each runoff round.
 */
void tabulate(void)
{
    // Iterate through each voter
    for (int i = 0; i < voter_count; i++)
    {
        // Iterate through each voter's preferences, from highest (j=0)
        // to lowest
        for (int j = 0; j < candidate_count; j++)
        {
            // Get the index of the candidate for this preference
            int candidate_index = preferences[i][j];

            // Check if this preferred candidate has NOT been eliminated
            if (!candidates[candidate_index].eliminated)
            {
                // If the candidate is still in, add one vote to them
                candidates[candidate_index].votes++;

                // IMPORTANT: This voter's vote has been counted.
                // 'break' stops iterating through this voter's
                // lower-ranked preferences.
                break;
            }
            // If this candidate IS eliminated, the inner loop continues
            // to check the voter's next preference (j+1)
        }
    }
    return; // Function returns void
}

/**
 * Function: print_winner
 * Checks if any candidate has achieved a majority (> 50%) of the votes.
 * If so, prints their name and returns true.
 * Returns false if no winner is found.
 */
bool print_winner(void)
{
    // Iterate through all candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // Check if candidate's votes are more than half
        // (Note: integer division is used, e.g., 5 / 2 = 2)
        // A majority means > (voter_count / 2)
        if (candidates[i].votes > voter_count / 2)
        {
            // A winner is found! Print their name.
            printf("%s\n", candidates[i].name);
            return true;
        }
    }
    // No candidate has a majority
    return false;
}

/**
 * Function: find_min
 * Returns the minimum number of votes received by any candidate
 * who has NOT been eliminated.
 */
int find_min(void)
{
    // Initialize min_votes to the highest possible value
    int min_votes = voter_count;

    // Iterate through all candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // Check two conditions:
        // 1. Is this candidate's vote count lower than the current min?
        // 2. Is this candidate still in the running (not eliminated)?
        if (candidates[i].votes < min_votes && !candidates[i].eliminated)
        {
            // If yes, update min_votes to this candidate's count
            min_votes = candidates[i].votes;
        }
    }
    // Return the lowest vote count found
    return min_votes;
}

/**
 * Function: is_tie
 * Checks if all *remaining* candidates are tied with the
 * same minimum number of votes.
 * 'min' is the minimum vote count calculated by find_min().
 * Returns true if tied, false otherwise.
 */
bool is_tie(int min)
{
    // Iterate through all candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // Check two conditions:
        // 1. Is this candidate still in the running?
        // 2. AND... does this candidate have a vote count
        //    *different* from the minimum?
        if (!candidates[i].eliminated && candidates[i].votes != min)
        {
            // If we find even ONE non-eliminated candidate who
            // does NOT have the minimum votes, it is NOT a tie.
            return false;
        }
    }
    // If the loop finishes, it means all non-eliminated
    // candidates have exactly 'min' votes.
    return true;
}

/**
 * Function: eliminate
 * Eliminates all candidates who have exactly 'min' votes.
 * 'min' is the minimum vote count calculated by find_min().
 */
void eliminate(int min)
{
    // Iterate through all candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // If this candidate's vote count equals the minimum,
        // mark them as eliminated.
        if (candidates[i].votes == min)
        {
            candidates[i].eliminated = true;
        }
    }
    return; // Function returns void
}