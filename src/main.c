#include <stdbool.h>

#include "raylib.h"

#include "audio.h"
#include "game.h"
#include "ui.h"
#include "utils.h"

typedef enum AppScreen {
    SCREEN_MENU = 0,
    SCREEN_PLAYING,
    SCREEN_RESULTS
} AppScreen;

int main(void)
{
    const int screenWidth = 1100;
    const int screenHeight = 700;
    const char *highScorePath = "highscore.txt";

    AppScreen currentScreen = SCREEN_MENU;
    Difficulty selectedDifficulty = DIFFICULTY_EASY;
    GameSession session;
    int highScore;
    bool isNewHighScore = false;
    bool exitRequested = false;
    float animationTime = 0.0f;

    InitWindow(screenWidth, screenHeight, "Typing Speed Game");
    SetTargetFPS(60);
    Audio_Init();

    Utils_SeedRandom();
    highScore = Utils_LoadHighScore(highScorePath);

    while (!WindowShouldClose() && !exitRequested) {
        float deltaTime = GetFrameTime();
        animationTime += deltaTime;

        BeginDrawing();

        if (currentScreen == SCREEN_MENU) {
            MenuAction action = UI_DrawMenu(selectedDifficulty, highScore, animationTime);
            selectedDifficulty = action.selectedDifficulty;

            if (action.startGame) {
                GameSession_Init(&session, selectedDifficulty);
                isNewHighScore = false;
                currentScreen = SCREEN_PLAYING;
            }
            if (action.exitGame) {
                exitRequested = true;
            }
        } else if (currentScreen == SCREEN_PLAYING) {
            if (!GameSession_IsFinished(&session)) {
                int key = GetCharPressed();

                while (key > 0) {
                    if (key >= 32 && key <= 126) {
                        GameSession_AppendChar(&session, (char)key);
                    }
                    key = GetCharPressed();
                }

                if (IsKeyPressed(KEY_BACKSPACE)) {
                    GameSession_Backspace(&session);
                }
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
                    if (session.inputLength > 0) {
                        GameSession_SubmitInput(&session);
                        Audio_PlaySubmit();
                    }
                }
            }

            GameSession_Update(&session, deltaTime);
            UI_DrawGameplay(&session, highScore, animationTime);

            if (GameSession_IsFinished(&session)) {
                int roundedWpm = (int)(session.stats.wpm + 0.5f);

                if (roundedWpm > highScore) {
                    highScore = roundedWpm;
                    Utils_SaveHighScore(highScorePath, highScore);
                    isNewHighScore = true;
                } else {
                    isNewHighScore = false;
                }

                Audio_PlayFinish();
                currentScreen = SCREEN_RESULTS;
            }
        } else {
            ResultAction action = UI_DrawResults(&session, highScore, isNewHighScore, animationTime);

            if (action.replay) {
                GameSession_Init(&session, selectedDifficulty);
                isNewHighScore = false;
                currentScreen = SCREEN_PLAYING;
            }
            if (action.backToMenu) {
                currentScreen = SCREEN_MENU;
            }
            if (action.exitGame) {
                exitRequested = true;
            }
        }

        EndDrawing();
    }

    Audio_Shutdown();
    CloseWindow();
    return 0;
}
