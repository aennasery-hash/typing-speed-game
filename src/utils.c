#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static const char *EASY_PROMPTS[] = {
    "apple",
    "banana",
    "keyboard",
    "window",
    "screen",
    "planet",
    "school",
    "garden",
    "orange",
    "purple",
    "coffee",
    "teacher",
    "student",
    "simple",
    "camera",
    "market",
    "flower",
    "winter",
    "summer",
    "spring",
    "number",
    "future",
    "energy",
    "pencil",
    "yellow",
    "shadow",
    "forest",
    "freedom",
    "library",
    "village"
};

static const char *MEDIUM_PROMPTS[] = {
    "practice makes progress every day",
    "typing quickly needs calm focus",
    "small steps build strong habits",
    "consistency beats motivation over time",
    "accuracy is better than rushing",
    "keep your wrists relaxed and steady",
    "good posture helps you type longer",
    "read the full sentence before typing",
    "mistakes are part of learning",
    "speed grows when rhythm improves",
    "train your eyes to scan ahead",
    "focus on smooth finger movement",
    "breathing slowly can reduce tension",
    "discipline creates better performance",
    "clear goals improve every session"
};

static const char *HARD_PROMPTS[] = {
    "A focused typist balances speed, accuracy, and steady breathing.",
    "Fast progress rarely happens overnight; it comes from deliberate practice.",
    "When pressure rises, keep your posture stable and your movements precise.",
    "Professional programmers type confidently, but they also review every detail.",
    "In difficult rounds, punctuation, numbers, and capital letters test discipline.",
    "Consistent training sessions create reliable muscle memory for each finger.",
    "Performance improves when you reduce panic and trust your typing rhythm.",
    "A strong result is measured by both words per minute and low error count.",
    "Careful attention to accuracy often leads to higher long term typing speed.",
    "During exams, managing time effectively is as important as raw typing speed."
};

void Utils_SeedRandom(void)
{
    srand((unsigned int)time(NULL));
}

const char *Utils_GetDifficultyName(Difficulty difficulty)
{
    switch (difficulty) {
        case DIFFICULTY_EASY:
            return "Easy";
        case DIFFICULTY_MEDIUM:
            return "Medium";
        case DIFFICULTY_HARD:
            return "Hard";
        default:
            return "Unknown";
    }
}

float Utils_GetDifficultyTimeLimit(Difficulty difficulty)
{
    switch (difficulty) {
        case DIFFICULTY_EASY:
            return 60.0f;
        case DIFFICULTY_MEDIUM:
            return 75.0f;
        case DIFFICULTY_HARD:
            return 90.0f;
        default:
            return 60.0f;
    }
}

const char *Utils_GetRandomPrompt(Difficulty difficulty)
{
    int index = 0;

    switch (difficulty) {
        case DIFFICULTY_EASY:
            index = rand() % (int)(sizeof(EASY_PROMPTS) / sizeof(EASY_PROMPTS[0]));
            return EASY_PROMPTS[index];
        case DIFFICULTY_MEDIUM:
            index = rand() % (int)(sizeof(MEDIUM_PROMPTS) / sizeof(MEDIUM_PROMPTS[0]));
            return MEDIUM_PROMPTS[index];
        case DIFFICULTY_HARD:
            index = rand() % (int)(sizeof(HARD_PROMPTS) / sizeof(HARD_PROMPTS[0]));
            return HARD_PROMPTS[index];
        default:
            return EASY_PROMPTS[0];
    }
}

int Utils_CalculateErrors(const char *typed, const char *target, int *correctMatches)
{
    int typedLen;
    int targetLen;
    int commonLen;
    int errors = 0;
    int correct = 0;
    int i;

    if (typed == NULL) {
        typed = "";
    }
    if (target == NULL) {
        target = "";
    }

    typedLen = (int)strlen(typed);
    targetLen = (int)strlen(target);
    commonLen = (typedLen < targetLen) ? typedLen : targetLen;

    for (i = 0; i < commonLen; ++i) {
        if (typed[i] == target[i]) {
            ++correct;
        } else {
            ++errors;
        }
    }

    if (typedLen > targetLen) {
        errors += typedLen - targetLen;
    } else {
        errors += targetLen - typedLen;
    }

    if (correctMatches != NULL) {
        *correctMatches = correct;
    }

    return errors;
}

float Utils_CalculateWPM(int correctChars, float elapsedSeconds)
{
    float minutes;

    if (correctChars <= 0 || elapsedSeconds <= 0.0f) {
        return 0.0f;
    }

    minutes = elapsedSeconds / 60.0f;
    if (minutes <= 0.0f) {
        return 0.0f;
    }

    return (correctChars / 5.0f) / minutes;
}

float Utils_CalculateAccuracy(int correctChars, int typedChars)
{
    float accuracy;

    if (typedChars <= 0) {
        return 0.0f;
    }

    accuracy = (correctChars * 100.0f) / (float)typedChars;

    if (accuracy < 0.0f) {
        return 0.0f;
    }
    if (accuracy > 100.0f) {
        return 100.0f;
    }

    return accuracy;
}

int Utils_LoadHighScore(const char *path)
{
    FILE *file;
    int highScore = 0;

    if (path == NULL) {
        return 0;
    }

    file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }

    if (fscanf(file, "%d", &highScore) != 1) {
        highScore = 0;
    }

    fclose(file);

    if (highScore < 0) {
        highScore = 0;
    }

    return highScore;
}

bool Utils_SaveHighScore(const char *path, int highScore)
{
    FILE *file;

    if (path == NULL || highScore < 0) {
        return false;
    }

    file = fopen(path, "w");
    if (file == NULL) {
        return false;
    }

    fprintf(file, "%d\n", highScore);
    fclose(file);

    return true;
}
