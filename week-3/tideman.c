/**
 * tideman.c
 *
 * Author: Guilherme Kologeski
 *
 * Implements CS50 Problem Set 3 (Week 3 - Tideman).
 * This program simulates a Tideman (or "ranked pairs") election.
 * It determines the Condorcet winner by:
 * 1. Tallying pairwise preferences (record_preferences).
 * 2. Creating and sorting pairs by margin of victory (add_pairs, sort_pairs).
 * 3. Locking pairs into a directed graph, skipping any that
 * would create a cycle (lock_pairs).
 * 4. Finding the source of the graph (print_winner).
 */

#include <cs50.h>
#include <stdio.h>
#include <string.h>

// Max number of candidates
#define MAX 9

// preferences[i][j] is number of voters who prefer i over j
int preferences[MAX][MAX];

// locked[i][j] means i is locked in over j (a directed edge)
bool locked[MAX][MAX];

// Each pair has a winner, loser
typedef struct
{
    int winner;
    int loser;
} pair;

// Array of candidates
string candidates[MAX];
pair pairs[MAX * (MAX - 1) / 2]; // Max pairs is nC2 = n*(n-1)/2

int pair_count;
int candidate_count;

// --- Function Prototypes ---
bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
bool check_cycle(int start, int end);
void lock_pairs(void);
void print_winner(void);

// --- Main Function (Entry Point) ---
int main(int argc, string argv[])
{
    // Check for invalid usage
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    // --- 1. Populate array of candidates ---
    candidate_count = argc - 1;
    if (candidate_count > MAX)
    {
        printf("Maximum number of candidates is %i\n", MAX);
        return 2;
    }
    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    // Clear graph of locked in pairs (initialize to all false)
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    // --- 2. Query for votes ---
    for (int i = 0; i < voter_count; i++)
    {
        // ranks[i] is voter's ith preference
        int ranks[candidate_count];

        // Query for each rank
        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 3;
            }
        }

        // --- 3. Tally Preferences ---
        // (This is the first part of the Tideman algorithm)
        record_preferences(ranks);

        printf("\n");
    }

    // --- 4. Run Tideman Algorithm Steps ---
    add_pairs();    // Tally: Create pairs of winners/losers
    sort_pairs();   // Sort: Sort pairs by margin of victory
    lock_pairs();   // Lock: Lock pairs without creating cycles
    print_winner(); // Print the source of the graph
    return 0;
}

// --- Function Implementations (Completed by user) ---

/**
 * Function: vote
 * Called for each rank preference of a single voter.
 * Finds the candidate 'name' and updates the 'ranks' array
 * with the candidate's *index* at the given 'rank'.
 * Returns true on success, false if 'name' is not a valid candidate.
 */
bool vote(int rank, string name, int ranks[])
{
    // Iterate through all candidates
    for (int i = 0; i < candidate_count; i++)
    {
        // If the name matches a candidate...
        if (strcmp(candidates[i], name) == 0)
        {
            // ...store the candidate's *index* in the ranks array
            // e.g., ranks[0] = 2 (meaning 1st choice is candidate index 2)
            ranks[rank] = i;
            return true; // Vote recorded
        }
    }
    // No candidate found with that name
    return false;
}

/**
 * Function: record_preferences
 * Called once per voter, after all their ranks are collected.
 * Updates the global 'preferences' 2D array.
 * preferences[i][j] stores the *count* of voters who
 * prefer candidate 'i' over candidate 'j'.
 */
void record_preferences(int ranks[])
{
    // Iterate through the ranks to create pairs
    // 'i' represents the preferred candidate
    for (int i = 0; i < candidate_count; i++)
    {
        // 'j' represents the less-preferred candidate
        // 'j = i + 1' ensures we only compare pairs once (e.g., A over B)
        // and not with themselves.
        for (int j = i + 1; j < candidate_count; j++)
        {
            // 'ranks[i]' is the *index* of the i-th ranked candidate
            // 'ranks[j]' is the *index* of the j-th ranked candidate
            // Since 'i' comes before 'j' in ranks, ranks[i] is
            // preferred over ranks[j]
            preferences[ranks[i]][ranks[j]]++;
        }
    }
    return;
}

/**
 * Function: add_pairs
 * Iterates through all head-to-head matchups in the 'preferences' array.
 * If one candidate is preferred over another (no ties),
 * adds that {winner, loser} pair to the global 'pairs' array
 * and increments 'pair_count'.
 */
void add_pairs(void)
{
    // Iterate through all unique combinations of candidates
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            // Check if 'i' is preferred over 'j'
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
            // Check if 'j' is preferred over 'i'
            else if (preferences[i][j] < preferences[j][i])
            {
                pairs[pair_count].winner = j;
                pairs[pair_count].loser = i;
                pair_count++;
            }
            // If preferences[i][j] == preferences[j][i], it's a tie,
            // and the pair is not added.
        }
    }
    return;
}

/**
 * Function: sort_pairs
 * Sorts the global 'pairs' array in-place.
 * Sorts in descending order based on the "strength of victory."
 * Strength = margin of victory (e.g., preference[winner] - preference[loser])
 * (Note: This implementation uses Bubble Sort)
 */
void sort_pairs(void)
{
    int size = pair_count;
    bool swapped;

    // Standard Bubble Sort implementation
    do
    {
        swapped = false;
        // Iterate up to the 'size - 1' (last sorted element)
        for (int i = 0; i < size - 1; i++)
        {
            // Get the strength (margin) for the current pair 'i'
            int strength_i = preferences[pairs[i].winner][pairs[i].loser];
            // Get the strength for the next pair 'i + 1'
            int strength_j = preferences[pairs[i + 1].winner][pairs[i + 1].loser];

            // If the current pair's strength is *less than* the next one,
            // they are out of order (for descending sort)
            if (strength_i < strength_j)
            {
                // Swap the two 'pair' structs
                pair temp = pairs[i];
                pairs[i] = pairs[i + 1];
                pairs[i + 1] = temp;

                swapped = true; // Mark that a swap occurred
            }
        }
        // Reduce the size of the unsorted portion
        size--;
    }
    while (swapped); // Repeat until no swaps are made in a full pass

    return;
}

/**
 * Function: check_cycle (Recursive Helper)
 * Checks if adding an edge from 'end' -> 'start' would create a cycle.
 * It does this by recursively checking if a path already
 * exists from 'start' -> 'end' in the 'locked' graph.
 * (This is a Depth-First Search)
 *
 * 'start' is the starting node (the 'loser' of the pair being checked).
 * 'end' is the target node (the 'winner' of the pair being checked).
 *
 * Returns 'true' if a path is found (a cycle would be created).
 * Returns 'false' if no path is found (it is safe to lock).
 */
bool check_cycle(int start, int end)
{
    // Base Case: If we have followed a path and 'start' has
    // now become 'end', it means a path exists.
    // e.g., A -> B -> C. We check C -> A.
    // Path: check_cycle(A, C)
    //  - checks locked[A][B] -> calls check_cycle(B, C)
    //    - checks locked[B][C] -> calls check_cycle(C, C)
    //      - BASE CASE HIT! Returns true.
    if (start == end)
    {
        return true;
    }

    // Recursive Step: Check all neighbors of 'start'
    for (int i = 0; i < candidate_count; i++)
    {
        // If there is a locked edge from 'start' to 'i'...
        if (locked[start][i] == true)
        {
            // ...recursively check if there's a path from 'i' to 'end'
            if (check_cycle(i, end) == true)
            {
                // If the recursive call finds a path,
                // then a full path from 'start' to 'end' exists.
                return true;
            }
        }
    }

    // If the loop finishes, no path from 'start' to 'end' was found
    return false;
}

/**
 * Function: lock_pairs
 * Iterates through the (now sorted) 'pairs' array.
 * For each pair, it "locks" the edge (winner -> loser) by
 * setting 'locked[winner][loser] = true', *unless*
 * doing so would create a cycle in the graph.
 */
void lock_pairs(void)
{
    // Iterate through all pairs in order of decreasing strength
    for (int i = 0; i < pair_count; i++)
    {
        int winner = pairs[i].winner;
        int loser = pairs[i].loser;

        // Check if adding this edge (winner -> loser) would
        // create a cycle. We do this by checking if a path
        // already exists from (loser -> winner).
        // If check_cycle returns 'false' (no path exists),
        // it is safe to lock the pair.
        if (check_cycle(loser, winner) == false)
        {
            // Lock the edge
            locked[winner][loser] = true;
        }
        // If check_cycle returns 'true', a path *does* exist,
        // so we *skip* this pair to avoid a cycle.
    }
    return;
}

/**
 * Function: print_winner
 * Finds and prints the "source" of the 'locked' graph.
 * The source is the candidate who has no edges (arrows)
 * pointing *to* them (i.e., 'locked[j][i]' is false for all 'j').
 */
void print_winner(void)
{
    // Iterate through each candidate 'i' (as a potential winner)
    for (int i = 0; i < candidate_count; i++)
    {
        // Assume this candidate 'i' is the winner
        bool is_winner = true;

        // Check all other candidates 'j' to see if any
        // of them have a locked edge pointing *to* 'i'
        for (int j = 0; j < candidate_count; j++)
        {
            // If an edge 'j -> i' is found...
            if (locked[j][i] == true)
            {
                // ...then 'i' is not the source (not the winner).
                is_winner = false;
                // No need to check other 'j's, break inner loop
                break;
            }
        }

        // If, after checking all 'j's, 'is_winner' is still true...
        if (is_winner)
        {
            // ...then 'i' is the source. Print their name and return.
            // (The problem assumes there is only one winner).
            printf("%s\n", candidates[i]);
            break;
        }
    }
    return;
}