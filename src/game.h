#ifndef GAME_H
#define GAME_H

#include <stdbool.h>

#include "utils.h"

#define MAX_INPUT_LENGTH 256

typedef struct GameStats {
    int promptsCompleted;
    int typedChars;
    int correctChars;
    int errors;
    float elapsedSeconds;
    float wpm;
    float accuracy;
} GameStats;

typedef struct GameSession {
    Difficulty difficulty;
    const char *currentPrompt;
    char inputBuffer[MAX_INPUT_LENGTH];
    int inputLength;
    float timeLimit;
    float timeRemaining;
    bool finished;
    GameStats stats;
} GameSession;

void GameSession_Init(GameSession *session, Difficulty difficulty);
void GameSession_Update(GameSession *session, float deltaTime);

void GameSession_AppendChar(GameSession *session, char character);
void GameSession_Backspace(GameSession *session);
void GameSession_SubmitInput(GameSession *session);

void GameSession_Finalize(GameSession *session);
bool GameSession_IsFinished(const GameSession *session);

int GameSession_GetCurrentLineErrors(const GameSession *session);
float GameSession_GetLiveWPM(const GameSession *session);

#endif
