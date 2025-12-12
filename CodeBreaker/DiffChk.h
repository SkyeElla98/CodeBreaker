//
// Created by skye on 12/11/25.
//

#ifndef CODEBREAKER_DIFFCHK_H
#define CODEBREAKER_DIFFCHK_H

// Difficulty Check and Code Length Designation
int DiffChk(void) {
    int difficulty;

    printf("\n\e[0;94m  Difficulty Scale:\e[0m\n");
    printf("~~~~~~~~~~~~~~~~~~~~~~\n");
    printf("\e[0;94m1:\e[0m 3 Character Code\n");
    printf("\e[0;94m2:\e[0m 4 Character Code\n");
    printf("\e[0;94m3:\e[0m 5 Character Code\n");
    printf("\e[0;94m4:\e[0m 6 Character Code\n");
    printf("\e[0;94m5:\e[0m 7 Character Code\n");
    printf("\e[0;94m6:\e[0m 8 Character Code\n");

    printf("\nSelect your Difficulty (1-6) > ");
    scanf("%d", &difficulty);
    while (difficulty < 1 || difficulty > 6) {
        printf("\n\e[1;91mInvalid Difficulty.\e[0m \e[1;97mPlease try again: \e[0m");
        scanf("%d", &difficulty);
        printf("\n");
    }

    // Code Length Check
    printf("\e[0;94mYou chose Difficulty:\e[0m \e[1;97m%d\e[0m\n", difficulty);

    int code_length = difficulty + 2; // 1 = 3, 2 = 4, etc...

    printf("The \e[1;91mSecret Code\e[0m will have \e[1;97m%d\e[0m characters.\n", code_length);

    return code_length;
}


#endif //CODEBREAKER_DIFFCHK_H