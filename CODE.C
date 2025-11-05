#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void playGame(int maxNumber, int maxAttempts, char playerName[]);
void saveHighScore(char playerName[], int attempts);
int getHighScore(char bestPlayer[], int *bestAttempts);

int main() {
    int choice, difficulty;
    char playerName[50];
    int maxNumber, maxAttempts;

    printf("=====================================\n");
    printf("      🎯 ADVANCED NUMBER GUESSING GAME\n");
    printf("=====================================\n");
    printf("Enter your name: ");
    scanf("%s", playerName);

    while (1) {
        printf("\n====== MAIN MENU ======\n");
        printf("1. Play Game\n");
        printf("2. View High Score\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nSelect Difficulty Level:\n");
            printf("1. Easy (1–50)\n");
            printf("2. Medium (1–100)\n");
            printf("3. Hard (1–500)\n");
            printf("Enter your choice: ");
            scanf("%d", &difficulty);

            switch (difficulty) {
                case 1: maxNumber = 50; maxAttempts = 10; break;
                case 2: maxNumber = 100; maxAttempts = 7; break;
                case 3: maxNumber = 500; maxAttempts = 10; break;
                default: maxNumber = 100; maxAttempts = 7; break;
            }

            playGame(maxNumber, maxAttempts, playerName);
        }
        else if (choice == 2) {
            char bestPlayer[50];
            int bestAttempts;
            if (getHighScore(bestPlayer, &bestAttempts))
                printf("\n🏆 High Score: %s — %d attempts\n", bestPlayer, bestAttempts);
            else
                printf("\nNo high scores yet. Be the first to set one!\n");
        }
        else if (choice == 3) {
            printf("\nThanks for playing! Goodbye, %s 👋\n", playerName);
            break;
        }
        else {
            printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}

void playGame(int maxNumber, int maxAttempts, char playerName[]) {
    int number, guess, attempts = 0;
    srand(time(0));
    number = rand() % maxNumber + 1;
    int hintUsed = 0;

    printf("\nGuess the number between 1 and %d.\n", maxNumber);
    printf("You have %d attempts.\n", maxAttempts);

    while (attempts < maxAttempts) {
        printf("\nEnter your guess: ");
        scanf("%d", &guess);
        attempts++;

        if (guess == number) {
            printf("🎉 Congratulations %s! You guessed the number in %d attempts!\n", playerName, attempts);
            saveHighScore(playerName, attempts);
            return;
        }
        else if (guess > number) {
            printf("Too high! Try again.");
        }
        else {
            printf("Too low! Try again.");
        }

        if (!hintUsed && attempts == maxAttempts / 2) {
            char choice;
            printf("\nWould you like a hint? (y/n): ");
            scanf(" %c", &choice);
            if (choice == 'y' || choice == 'Y') {
                if (number % 2 == 0)
                    printf("Hint: The number is even.\n");
                else
                    printf("Hint: The number is odd.\n");
                hintUsed = 1;
            }
        }
    }

    printf("\n💥 Out of attempts! The correct number was %d.\n", number);
    printf("Better luck next time, %s!\n", playerName);
}

void saveHighScore(char playerName[], int attempts) {
    char bestPlayer[50];
    int bestAttempts;
    FILE *fp;

    if (getHighScore(bestPlayer, &bestAttempts)) {
        if (attempts >= bestAttempts) return; // only save if better
    }

    fp = fopen("highscore.txt", "w");
    if (fp != NULL) {
        fprintf(fp, "%s %d\n", playerName, attempts);
        fclose(fp);
        printf("\n✅ New High Score Saved!\n");
    }
}

int getHighScore(char bestPlayer[], int *bestAttempts) {
    FILE *fp = fopen("highscore.txt", "r");
    if (fp == NULL) return 0;
    fscanf(fp, "%s %d", bestPlayer, bestAttempts);
    fclose(fp);
    return 1;
}
