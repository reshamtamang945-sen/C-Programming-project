\#define \_CRT\_SECURE\_NO\_WARNINGS

\#include <stdio.h>

\#include <string.h>

\#include <ctype.h>



\#define MAX\_WORDS 50

\#define MAX\_LEN 60



/\* Function Prototypes \*/

void showMenu(void);

void trimNewline(char str\[]);

void toLowerCase(char str\[]);



/\* Member 1 (Resham Tamang - 202605065): Vocabulary Management \& Lookup \*/

void displayWords(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count);

void addWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int\* count);

void searchWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count);

void deleteWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int\* count);



/\* Member 2 (Subash Kunwar - 202605085): Quiz Engine \& Missed-Word Review \*/

void startQuiz(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count);

void reviewMissedWords(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count);



int main(void) {

&#x20;   char words\[MAX\_WORDS]\[MAX\_LEN] = {

&#x20;       "algorithm",

&#x20;       "variable",

&#x20;       "compiler",

&#x20;       "function",

&#x20;       "loop",

&#x20;       "array"

&#x20;   };

&#x20;   char meanings\[MAX\_WORDS]\[MAX\_LEN] = {

&#x20;       "step by step problem solving method",

&#x20;       "named storage location in memory",

&#x20;       "program that translates code to machine language",

&#x20;       "reusable block of code",

&#x20;       "repeats a block of code",

&#x20;       "fixed size collection of same type elements"

&#x20;   };

&#x20;   int wrongCount\[MAX\_WORDS] = { 0 };

&#x20;   int wordCount = 6;

&#x20;   int choice;



&#x20;   do {

&#x20;       showMenu();

&#x20;       printf("Enter your choice: ");

&#x20;       if (scanf("%d", \&choice) != 1) {

&#x20;           printf("Invalid input! Please enter a number between 0 and 6.\\n");

&#x20;           while (getchar() != '\\n');

&#x20;           choice = -1;

&#x20;           continue;

&#x20;       }

&#x20;       while (getchar() != '\\n'); /\* Clear leftover newline \*/



&#x20;       switch (choice) {

&#x20;       case 1:

&#x20;           displayWords(words, meanings, wrongCount, wordCount);

&#x20;           break;

&#x20;       case 2:

&#x20;           addWord(words, meanings, wrongCount, \&wordCount);

&#x20;           break;

&#x20;       case 3:

&#x20;           searchWord(words, meanings, wrongCount, wordCount);

&#x20;           break;

&#x20;       case 4:

&#x20;           deleteWord(words, meanings, wrongCount, \&wordCount);

&#x20;           break;

&#x20;       case 5:

&#x20;           startQuiz(words, meanings, wrongCount, wordCount);

&#x20;           break;

&#x20;       case 6:

&#x20;           reviewMissedWords(words, meanings, wrongCount, wordCount);

&#x20;           break;

&#x20;       case 0:

&#x20;           printf("Exiting program. Good luck with your study!\\n");

&#x20;           break;

&#x20;       default:

&#x20;           printf("Please select a valid option (0-6).\\n");

&#x20;           break;

&#x20;       }

&#x20;   } while (choice != 0);



&#x20;   return 0;

}



void showMenu(void) {

&#x20;   printf("\\n==============================================\\n");

&#x20;   printf("     CS Vocabulary Learning \& Quiz App\\n");

&#x20;   printf("==============================================\\n");

&#x20;   printf("1. View All Vocabulary Words\\n");

&#x20;   printf("2. Add New Word\\n");

&#x20;   printf("3. Search Word\\n");

&#x20;   printf("4. Delete Word\\n");

&#x20;   printf("5. Take Quiz\\n");

&#x20;   printf("6. Review Missed Words\\n");

&#x20;   printf("0. Exit\\n");

&#x20;   printf("----------------------------------------------\\n");

}



void trimNewline(char str\[]) {

&#x20;   size\_t len = strlen(str);

&#x20;   if (len > 0 \&\& str\[len - 1] == '\\n') {

&#x20;       str\[len - 1] = '\\0';

&#x20;   }

}



void toLowerCase(char str\[]) {

&#x20;   for (int i = 0; str\[i] != '\\0'; i++) {

&#x20;       str\[i] = (char)tolower((unsigned char)str\[i]);

&#x20;   }

}



void displayWords(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count) {

&#x20;   if (count == 0) {

&#x20;       printf("No words stored yet.\\n");

&#x20;       return;

&#x20;   }



&#x20;   printf("\\n--- Stored Vocabulary (%d words) ---\\n", count);

&#x20;   for (int i = 0; i < count; i++) {

&#x20;       printf("%d. %s : %s (Missed: %d)\\n", i + 1, words\[i], meanings\[i], wrongCount\[i]);

&#x20;   }

}



void addWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int\* count) {

&#x20;   if (\*count >= MAX\_WORDS) {

&#x20;       printf("Vocabulary list is full (max %d words).\\n", MAX\_WORDS);

&#x20;       return;

&#x20;   }



&#x20;   printf("Enter new word/term: ");

&#x20;   fgets(words\[\*count], MAX\_LEN, stdin);

&#x20;   trimNewline(words\[\*count]);



&#x20;   printf("Enter meaning/definition: ");

&#x20;   fgets(meanings\[\*count], MAX\_LEN, stdin);

&#x20;   trimNewline(meanings\[\*count]);



&#x20;   if (strlen(words\[\*count]) == 0 || strlen(meanings\[\*count]) == 0) {

&#x20;       printf("Word and meaning cannot be empty!\\n");

&#x20;       return;

&#x20;   }



&#x20;   wrongCount\[\*count] = 0;

&#x20;   (\*count)++;

&#x20;   printf("Word added successfully! Total words: %d\\n", \*count);

}



void searchWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count) {

&#x20;   char query\[MAX\_LEN];

&#x20;   char tempWord\[MAX\_LEN];

&#x20;   int found = 0;



&#x20;   printf("Enter word to search: ");

&#x20;   fgets(query, MAX\_LEN, stdin);

&#x20;   trimNewline(query);

&#x20;   toLowerCase(query);



&#x20;   for (int i = 0; i < count; i++) {

&#x20;       strcpy(tempWord, words\[i]);

&#x20;       toLowerCase(tempWord);



&#x20;       if (strcmp(tempWord, query) == 0) {

&#x20;           printf("Found: %s -> %s (Missed %d time(s))\\n", words\[i], meanings\[i], wrongCount\[i]);

&#x20;           found = 1;

&#x20;           break;

&#x20;       }

&#x20;   }



&#x20;   if (!found) {

&#x20;       printf("'%s' was not found in your vocabulary list.\\n", query);

&#x20;   }

}



void deleteWord(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int\* count) {

&#x20;   if (\*count == 0) {

&#x20;       printf("No words available to delete.\\n");

&#x20;       return;

&#x20;   }



&#x20;   char target\[MAX\_LEN];

&#x20;   char tempWord\[MAX\_LEN];

&#x20;   int foundIndex = -1;



&#x20;   printf("Enter word to delete: ");

&#x20;   fgets(target, MAX\_LEN, stdin);

&#x20;   trimNewline(target);

&#x20;   toLowerCase(target);



&#x20;   for (int i = 0; i < \*count; i++) {

&#x20;       strcpy(tempWord, words\[i]);

&#x20;       toLowerCase(tempWord);

&#x20;       if (strcmp(tempWord, target) == 0) {

&#x20;           foundIndex = i;

&#x20;           break;

&#x20;       }

&#x20;   }



&#x20;   if (foundIndex == -1) {

&#x20;       printf("'%s' was not found.\\n", target);

&#x20;       return;

&#x20;   }



&#x20;   for (int i = foundIndex; i < (\*count) - 1; i++) {

&#x20;       strcpy(words\[i], words\[i + 1]);

&#x20;       strcpy(meanings\[i], meanings\[i + 1]);

&#x20;       wrongCount\[i] = wrongCount\[i + 1];

&#x20;   }



&#x20;   (\*count)--;

&#x20;   printf("Deleted successfully! Remaining words: %d\\n", \*count);

}



void startQuiz(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count) {

&#x20;   if (count == 0) {

&#x20;       printf("Add at least one word before starting the quiz.\\n");

&#x20;       return;

&#x20;   }



&#x20;   char answer\[MAX\_LEN];

&#x20;   char expected\[MAX\_LEN];

&#x20;   int score = 0;



&#x20;   printf("\\n--- Vocabulary Quiz Start ---\\n");

&#x20;   for (int i = 0; i < count; i++) {

&#x20;       printf("Q%d/%d: What is the meaning of '%s'?\\n> ", i + 1, count, words\[i]);

&#x20;       fgets(answer, MAX\_LEN, stdin);

&#x20;       trimNewline(answer);

&#x20;       toLowerCase(answer);



&#x20;       strcpy(expected, meanings\[i]);

&#x20;       toLowerCase(expected);



&#x20;       if (strcmp(answer, expected) == 0) {

&#x20;           printf("Correct!\\n");

&#x20;           score++;

&#x20;       }

&#x20;       else {

&#x20;           printf("Wrong! Expected: %s\\n", meanings\[i]);

&#x20;           wrongCount\[i]++;

&#x20;       }

&#x20;   }



&#x20;   double percent = ((double)score / count) \* 100.0;

&#x20;   printf("\\nQuiz Finished! Score: %d / %d (%.1f%%)\\n", score, count, percent);

}



void reviewMissedWords(char words\[]\[MAX\_LEN], char meanings\[]\[MAX\_LEN], int wrongCount\[], int count) {

&#x20;   int found = 0;

&#x20;   printf("\\n--- Words to Review ---\\n");

&#x20;   for (int i = 0; i < count; i++) {

&#x20;       if (wrongCount\[i] > 0) {

&#x20;           printf("- %s : %s (Missed %d time(s))\\n", words\[i], meanings\[i], wrongCount\[i]);

&#x20;           found = 1;

&#x20;       }

&#x20;   }



&#x20;   if (!found) {

&#x20;       printf("Great job! You haven't missed any words yet.\\n");

&#x20;   }

}



