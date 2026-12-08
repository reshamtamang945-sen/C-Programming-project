#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 50
#define MAX_LEN 60

/* Function Prototypes */
void showMenu(void);
void trimNewline(char str[]);
void toLowerCase(char str[]);

/* Member 1 (Resham Tamang - 202605065): Vocabulary Management & Lookup */
void displayWords(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count);
void addWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int* count);
void searchWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count);
void deleteWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int* count);

/* Member 2 (Subash Kunwar - 202605085): Quiz Engine & Missed-Word Review */
void startQuiz(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count);
void reviewMissedWords(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count);

int main(void) {
    char words[MAX_WORDS][MAX_LEN] = {
        "algorithm",
        "variable",
        "compiler",
        "function",
        "loop",
        "array"
    };
    char meanings[MAX_WORDS][MAX_LEN] = {
        "step by step problem solving method",
        "named storage location in memory",
        "program that translates code to machine language",
        "reusable block of code",
        "repeats a block of code",
        "fixed size collection of same type elements"
    };
    int wrongCount[MAX_WORDS] = { 0 };
    int wordCount = 6;
    int choice;

    do {
        showMenu();
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number between 0 and 6.\n");
            while (getchar() != '\n');
            choice = -1;
            continue;
        }
        while (getchar() != '\n'); /* Clear leftover newline */

        switch (choice) {
        case 1:
            displayWords(words, meanings, wrongCount, wordCount);
            break;
        case 2:
            addWord(words, meanings, wrongCount, &wordCount);
            break;
        case 3:
            searchWord(words, meanings, wrongCount, wordCount);
            break;
        case 4:
            deleteWord(words, meanings, wrongCount, &wordCount);
            break;
        case 5:
            startQuiz(words, meanings, wrongCount, wordCount);
            break;
        case 6:
            reviewMissedWords(words, meanings, wrongCount, wordCount);
            break;
        case 0:
            printf("Exiting program. Good luck with your study!\n");
            break;
        default:
            printf("Please select a valid option (0-6).\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

void showMenu(void) {
    printf("\n==============================================\n");
    printf("     CS Vocabulary Learning & Quiz App\n");
    printf("==============================================\n");
    printf("1. View All Vocabulary Words\n");
    printf("2. Add New Word\n");
    printf("3. Search Word\n");
    printf("4. Delete Word\n");
    printf("5. Take Quiz\n");
    printf("6. Review Missed Words\n");
    printf("0. Exit\n");
    printf("----------------------------------------------\n");
}

void trimNewline(char str[]) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void toLowerCase(char str[]) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = (char)tolower((unsigned char)str[i]);
    }
}

void displayWords(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count) {
    if (count == 0) {
        printf("No words stored yet.\n");
        return;
    }

    printf("\n--- Stored Vocabulary (%d words) ---\n", count);
    for (int i = 0; i < count; i++) {
        printf("%d. %s : %s (Missed: %d)\n", i + 1, words[i], meanings[i], wrongCount[i]);
    }
}

void addWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int* count) {
    if (*count >= MAX_WORDS) {
        printf("Vocabulary list is full (max %d words).\n", MAX_WORDS);
        return;
    }

    printf("Enter new word/term: ");
    fgets(words[*count], MAX_LEN, stdin);
    trimNewline(words[*count]);

    printf("Enter meaning/definition: ");
    fgets(meanings[*count], MAX_LEN, stdin);
    trimNewline(meanings[*count]);

    if (strlen(words[*count]) == 0 || strlen(meanings[*count]) == 0) {
        printf("Word and meaning cannot be empty!\n");
        return;
    }

    wrongCount[*count] = 0;
    (*count)++;
    printf("Word added successfully! Total words: %d\n", *count);
}

void searchWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count) {
    char query[MAX_LEN];
    char tempWord[MAX_LEN];
    int found = 0;

    printf("Enter word to search: ");
    fgets(query, MAX_LEN, stdin);
    trimNewline(query);
    toLowerCase(query);

    for (int i = 0; i < count; i++) {
        strcpy(tempWord, words[i]);
        toLowerCase(tempWord);

        if (strcmp(tempWord, query) == 0) {
            printf("Found: %s -> %s (Missed %d time(s))\n", words[i], meanings[i], wrongCount[i]);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("'%s' was not found in your vocabulary list.\n", query);
    }
}

void deleteWord(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int* count) {
    if (*count == 0) {
        printf("No words available to delete.\n");
        return;
    }

    char target[MAX_LEN];
    char tempWord[MAX_LEN];
    int foundIndex = -1;

    printf("Enter word to delete: ");
    fgets(target, MAX_LEN, stdin);
    trimNewline(target);
    toLowerCase(target);

    for (int i = 0; i < *count; i++) {
        strcpy(tempWord, words[i]);
        toLowerCase(tempWord);
        if (strcmp(tempWord, target) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("'%s' was not found.\n", target);
        return;
    }

    for (int i = foundIndex; i < (*count) - 1; i++) {
        strcpy(words[i], words[i + 1]);
        strcpy(meanings[i], meanings[i + 1]);
        wrongCount[i] = wrongCount[i + 1];
    }

    (*count)--;
    printf("Deleted successfully! Remaining words: %d\n", *count);
}

void startQuiz(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count) {
    if (count == 0) {
        printf("Add at least one word before starting the quiz.\n");
        return;
    }

    char answer[MAX_LEN];
    char expected[MAX_LEN];
    int score = 0;

    printf("\n--- Vocabulary Quiz Start ---\n");
    for (int i = 0; i < count; i++) {
        printf("Q%d/%d: What is the meaning of '%s'?\n> ", i + 1, count, words[i]);
        fgets(answer, MAX_LEN, stdin);
        trimNewline(answer);
        toLowerCase(answer);

        strcpy(expected, meanings[i]);
        toLowerCase(expected);

        if (strcmp(answer, expected) == 0) {
            printf("Correct!\n");
            score++;
        }
        else {
            printf("Wrong! Expected: %s\n", meanings[i]);
            wrongCount[i]++;
        }
    }

    double percent = ((double)score / count) * 100.0;
    printf("\nQuiz Finished! Score: %d / %d (%.1f%%)\n", score, count, percent);
}

void reviewMissedWords(char words[][MAX_LEN], char meanings[][MAX_LEN], int wrongCount[], int count) {
    int found = 0;
    printf("\n--- Words to Review ---\n");
    for (int i = 0; i < count; i++) {
        if (wrongCount[i] > 0) {
            printf("- %s : %s (Missed %d time(s))\n", words[i], meanings[i], wrongCount[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Great job! You haven't missed any words yet.\n");
    }
}
