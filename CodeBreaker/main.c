#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h> // allows for case in-sensitivity
#include "DiffChk.h"
#include "CodeGen.h"

int main(void) {
     // Seed for code generation
        srand(time(NULL));

        // User Difficulty Selection
        int code_length = DiffChk();

        // Set space for storing secret code in mem
        char sec_code[code_length + 1];

        // Generate Secret Code
        CodeGen(code_length, sec_code);

        // Secret Code Gen Debug
        //printf("Secret Code: %s\n", sec_code);

        // Guessing Loop
        char guess[20];
        int max_attempts = 1 + (int)ceil(code_length * log2(26));
        int attempt;

        for (attempt = 1; attempt <= max_attempts; attempt++) {
            printf("Attempt %d/%d > ", attempt, max_attempts);
            scanf("%s", guess);

            // Convert user input to uppercase letters
            for (int i = 0; guess[i]; i++) {
                guess[i] = toupper(guess[i]);
            }

            // Length Validation
            while (strlen(guess) != code_length) {
                printf(" Must be exactly %d characters! Try again > ", code_length);
                scanf("%s", guess);
                for (int i = 0; guess[i]; i++) guess[i] = toupper(guess[i]);
            }

            // Letter Validation
            int valid = 1;
            for ( int i = 0; i < code_length; i++) {
                if (!isalpha(guess[i])) {
                    valid = 0;
                    break;
                }
            }
            while (!valid) {
                printf("  Only letters allowed! A-Z, try again >  ");
                scanf("%s", guess);
                for (int i = 0; guess[i]; i++) guess[i] = toupper(guess[i]);
                valid = 1;
                for (int i = 0; i < code_length; i++) {
                    if (!isalpha(guess[i])) valid = 0;
                }
            }

            // Player Feedback
            // I needed LLM Help here, I had trouble finding a good way to give the player the proper
            // hints as they progressed, eventually settling on a Mastermind-like method. I had a bug I needed help
            // squashing (It would take too long to type out). ChatGPT helped me by suggesting a for loop in my  checks
            // for whether the given character is used multiple times or not.
            printf("\n\e[1;92mGREEN\e[0m = Character is Correct, and in Right Spot.\n");
            printf("\e[1;38;5;208mORANGE\e[0m = Character is Correct, but Wrong Spot.\n");
            printf("\e[1;97m_\e[0m = Character does not exist.\n");
            printf("  \n\e[1;96mPrevious Attempt:\e[0m ");

            // Track which letters in secret code have been matched
            int used[code_length];
            for (int i = 0; i < code_length; i++) used[i] = 0;

            // Array to hold output characters
            char output[code_length + 1];
            for (int i = 0; i < code_length; i++) output[i] = '_';
            output[code_length] = '\0';

            // First pass: exact matches (GREEN)
            for (int i = 0; i < code_length; i++) {
                if (guess[i] == sec_code[i]) {
                    output[i] = guess[i]; // temporarily store the letter
                    used[i] = 1;          // mark as used
                }
            }

            // Second pass: correct letters in wrong positions (ORANGE)
            for (int i = 0; i < code_length; i++) {
                if (guess[i] == sec_code[i]) continue; // skip greens

                for (int j = 0; j < code_length; j++) {
                    if (!used[j] && guess[i] == sec_code[j]) {
                        output[i] = guess[i]; // mark orange
                        used[j] = 1;          // mark as used
                        break;
                    }
                }
            }

            // Print out user pattern w/ color codes
            for (int i = 0; i < code_length; i++) {
                if (guess[i] == sec_code[i]) {
                    printf("\e[1;92m%c\e[0m", output[i]); // Green
                } else if (output[i] != '_') {
                    printf("\e[1;38;5;208m%c\e[0m", output[i]); // Orange
                } else {
                    printf("\e[1;97m_\e[0m"); // Not in code
                }
            }

            printf("\n");


            // Win Condition
            if (strcmp(guess, sec_code) == 0) {
                printf("\nCONGRATULATIONS! You cracked the code in %d attempt%s!\n", attempt, attempt == 1 ? "" : "s");
                printf("The Secret Code was > \e[1;91m%s\e[0m\n", sec_code);
                return 0;

            }
        }
    // Game Over/Loss
    printf("\n\e[1;91mGAME OVER!\e[0m The Secret Code was > \e[1;91m%s\e[0m", sec_code);
    printf("\nThanks for playing!");
    return 0;
}