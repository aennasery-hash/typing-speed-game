#include "game.h"

#include <string.h>

static void GameSession_ResetInput(GameSession *session)
{
    session->inputLength = 0;
    session->inputBuffer[0] = '\0';
}

void GameSession_Init(GameSession *session, Difficulty difficulty)
{
    if (session == NULL) {
        return;
    }

    memset(session, 0, sizeof(*session));
    session->difficulty = difficulty;
    session->timeLimit = Utils_GetDifficultyTimeLimit(difficulty);
    session->timeRemaining = session->timeLimit;
    session->currentPrompt = Utils_GetRandomPrompt(difficulty);
    GameSession_ResetInput(session);
}

void GameSession_Update(GameSession *session, float deltaTime)
{
    if (session == NULL || session->finished) {
        return;
    }

    if (deltaTime < 0.0f) {
        deltaTime = 0.0f;
    }

    session->timeRemaining -= deltaTime;
    if (session->timeRemaining < 0.0f) {
        session->timeRemaining = 0.0f;
    }

    session->stats.elapsedSeconds = session->timeLimit - session->timeRemaining;

    if (session->timeRemaining <= 0.0f) {
        session->finished = true;
        GameSession_Finalize(session);
    }
}

void GameSession_AppendChar(GameSession *session, char character)
{
    if (session == NULL || session->finished) {
        return;
    }

    if (session->inputLength >= MAX_INPUT_LENGTH - 1) {
        return;
    }

    session->inputBuffer[session->inputLength] = character;
    ++session->inputLength;
    session->inputBuffer[session->inputLength] = '\0';
}

void GameSession_Backspace(GameSession *session)
{
    if (session == NULL || session->finished || session->inputLength <= 0) {
        return;
    }

    --session->inputLength;
    session->inputBuffer[session->inputLength] = '\0';
}

void GameSession_SubmitInput(GameSession *session)
{
    int correctMatches = 0;
    int errors;

    if (session == NULL || session->finished) {
        return;
    }

    if (session->inputLength <= 0) {
        return;
    }

    errors = Utils_CalculateErrors(session->inputBuffer, session->currentPrompt, &correctMatches);

    session->stats.errors += errors;
    session->stats.correctChars += correctMatches;
    session->stats.typedChars += session->inputLength;
    session->stats.promptsCompleted += 1;

    session->currentPrompt = Utils_GetRandomPrompt(session->difficulty);
    GameSession_ResetInput(session);
}

void GameSession_Finalize(GameSession *session)
{
    if (session == NULL) {
        return;
    }

    session->stats.elapsedSeconds = session->timeLimit - session->timeRemaining;
    if (session->stats.elapsedSeconds < 0.0f) {
        session->stats.elapsedSeconds = 0.0f;
    }

    session->stats.wpm = Utils_CalculateWPM(session->stats.correctChars, session->stats.elapsedSeconds);
    session->stats.accuracy = Utils_CalculateAccuracy(session->stats.correctChars, session->stats.typedChars);
}

bool GameSession_IsFinished(const GameSession *session)
{
    return (session != NULL) && session->finished;
}

int GameSession_GetCurrentLineErrors(const GameSession *session)
{
    if (session == NULL) {
        return 0;
    }

    return Utils_CalculateErrors(session->inputBuffer, session->currentPrompt, NULL);
}

float GameSession_GetLiveWPM(const GameSession *session)
{
    if (session == NULL) {
        return 0.0f;
    }

    return Utils_CalculateWPM(session->stats.correctChars, session->stats.elapsedSeconds);
}
