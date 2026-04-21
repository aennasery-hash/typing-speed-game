#ifndef UTILS_H
#define UTILS_H

#include <stdbool.h>

// Difficulty levels control prompt complexity and test duration.
typedef enum Difficulty {
    DIFFICULTY_EASY = 0,
    DIFFICULTY_MEDIUM,
    DIFFICULTY_HARD
} Difficulty;

void Utils_SeedRandom(void);
const char *Utils_GetDifficultyName(Difficulty difficulty);
float Utils_GetDifficultyTimeLimit(Difficulty difficulty);
const char *Utils_GetRandomPrompt(Difficulty difficulty);

int Utils_CalculateErrors(const char *typed, const char *target, int *correctMatches);
float Utils_CalculateWPM(int correctChars, float elapsedSeconds);
float Utils_CalculateAccuracy(int correctChars, int typedChars);

int Utils_LoadHighScore(const char *path);
bool Utils_SaveHighScore(const char *path, int highScore);

#endif
