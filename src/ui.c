#include "ui.h"

#include <math.h>
#include <stdio.h>

#include "raylib.h"

#if !defined(MOUSE_BUTTON_LEFT) && defined(MOUSE_LEFT_BUTTON)
#define MOUSE_BUTTON_LEFT MOUSE_LEFT_BUTTON
#endif

#ifndef MOUSE_BUTTON_LEFT
#define MOUSE_BUTTON_LEFT 0
#endif

static void UI_DrawBackground(float animationTime)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    int i;

    DrawRectangleGradientV(0, 0, width, height, (Color){24, 46, 74, 255}, (Color){9, 18, 31, 255});

    // Soft moving circles create a lightweight animated background.
    for (i = 0; i < 6; ++i) {
        float x = fmodf((float)(i * 220) + animationTime * (12.0f + 6.0f * i), (float)(width + 260)) - 130.0f;
        float y = 80.0f + (float)i * 100.0f + sinf(animationTime + (float)i) * 24.0f;
        DrawCircleV((Vector2){x, y}, 70.0f, ColorAlpha(WHITE, 0.05f));
    }
}

static bool UI_Button(Rectangle bounds, const char *label, int fontSize, Color normal, Color hovered)
{
    Vector2 mouse = GetMousePosition();
    bool isHovered = CheckCollisionPointRec(mouse, bounds);
    Color fill = isHovered ? hovered : normal;
    int textWidth = MeasureText(label, fontSize);

    DrawRectangleRec(bounds, fill);
    DrawRectangleLinesEx(bounds, 2.0f, ColorAlpha(WHITE, isHovered ? 0.9f : 0.5f));
    DrawText(label,
             (int)(bounds.x + (bounds.width - (float)textWidth) * 0.5f),
             (int)(bounds.y + (bounds.height - (float)fontSize) * 0.5f),
             fontSize,
             WHITE);

    return isHovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT);
}

static int UI_FitTextSize(const char *text, int preferred, int minimum, int maxWidth)
{
    int fontSize = preferred;

    while (fontSize > minimum && MeasureText(text, fontSize) > maxWidth) {
        --fontSize;
    }

    return fontSize;
}

static void UI_DrawStatCard(Rectangle bounds, const char *label, const char *value, Color accent)
{
    int labelSize = 22;
    int valueSize = 36;
    int labelWidth = MeasureText(label, labelSize);
    int valueWidth = MeasureText(value, valueSize);

    DrawRectangleRec(bounds, ColorAlpha(BLACK, 0.25f));
    DrawRectangleLinesEx(bounds, 2.0f, ColorAlpha(accent, 0.8f));

    DrawText(label,
             (int)(bounds.x + (bounds.width - (float)labelWidth) * 0.5f),
             (int)bounds.y + 20,
             labelSize,
             ColorAlpha(WHITE, 0.85f));

    DrawText(value,
             (int)(bounds.x + (bounds.width - (float)valueWidth) * 0.5f),
             (int)bounds.y + 52,
             valueSize,
             accent);
}

MenuAction UI_DrawMenu(Difficulty selectedDifficulty, int highScore, float animationTime)
{
    MenuAction action;
    int width = GetScreenWidth();
    int titleSize = 62;
    int titleWidth = MeasureText("Typing Speed Game", titleSize);
    int subtitleSize = 24;
    int subtitleWidth = MeasureText("Type fast, stay accurate, beat your best WPM", subtitleSize);
    Rectangle startButton;
    Rectangle exitButton;
    float cardWidth = 220.0f;
    float cardHeight = 120.0f;
    float spacing = 28.0f;
    float totalWidth = cardWidth * 3.0f + spacing * 2.0f;
    float startX = ((float)width - totalWidth) * 0.5f;
    int i;

    action.selectedDifficulty = selectedDifficulty;
    action.startGame = false;
    action.exitGame = false;

    UI_DrawBackground(animationTime);

    DrawText("Typing Speed Game",
             (width - titleWidth) / 2,
             60 + (int)(sinf(animationTime * 2.0f) * 8.0f),
             titleSize,
             (Color){255, 235, 170, 255});

    DrawText("Type fast, stay accurate, beat your best WPM",
             (width - subtitleWidth) / 2,
             135,
             subtitleSize,
             ColorAlpha(WHITE, 0.92f));

    DrawText("Select Difficulty", (width - MeasureText("Select Difficulty", 30)) / 2, 185, 30, WHITE);

    for (i = 0; i < 3; ++i) {
        Difficulty difficulty = (Difficulty)i;
        Rectangle card = {startX + (float)i * (cardWidth + spacing), 230.0f, cardWidth, cardHeight};
        bool isSelected = (difficulty == action.selectedDifficulty);
        bool hovered = CheckCollisionPointRec(GetMousePosition(), card);
        Color fill = isSelected ? (Color){71, 164, 255, 255} : (Color){35, 66, 105, 210};
        Color border = hovered ? WHITE : ColorAlpha(WHITE, 0.5f);
        char details[64];

        if (hovered && IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
            action.selectedDifficulty = difficulty;
            isSelected = true;
            fill = (Color){71, 164, 255, 255};
        }

        DrawRectangleRec(card, fill);
        DrawRectangleLinesEx(card, 2.0f, border);

        DrawText(Utils_GetDifficultyName(difficulty),
                 (int)(card.x + (card.width - (float)MeasureText(Utils_GetDifficultyName(difficulty), 30)) * 0.5f),
                 (int)card.y + 18,
                 30,
                 WHITE);

        snprintf(details, sizeof(details), "%.0f sec", Utils_GetDifficultyTimeLimit(difficulty));
        DrawText(details,
                 (int)(card.x + (card.width - (float)MeasureText(details, 25)) * 0.5f),
                 (int)card.y + 66,
                 25,
                 ColorAlpha(WHITE, 0.9f));
    }

    if (IsKeyPressed(KEY_ONE)) {
        action.selectedDifficulty = DIFFICULTY_EASY;
    }
    if (IsKeyPressed(KEY_TWO)) {
        action.selectedDifficulty = DIFFICULTY_MEDIUM;
    }
    if (IsKeyPressed(KEY_THREE)) {
        action.selectedDifficulty = DIFFICULTY_HARD;
    }

    startButton = (Rectangle){(float)width * 0.5f - 165.0f, 405.0f, 330.0f, 68.0f};
    exitButton = (Rectangle){(float)width * 0.5f - 165.0f, 492.0f, 330.0f, 58.0f};

    if (UI_Button(startButton, "Start Game", 32, (Color){41, 148, 71, 255}, (Color){58, 180, 89, 255})) {
        action.startGame = true;
    }
    if (UI_Button(exitButton, "Exit", 28, (Color){146, 52, 52, 255}, (Color){173, 66, 66, 255})) {
        action.exitGame = true;
    }

    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) {
        action.startGame = true;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        action.exitGame = true;
    }

    DrawText("Keyboard: [1] Easy  [2] Medium  [3] Hard  [Enter] Start",
             (width - MeasureText("Keyboard: [1] Easy  [2] Medium  [3] Hard  [Enter] Start", 20)) / 2,
             580,
             20,
             ColorAlpha(WHITE, 0.82f));

    {
        char highScoreText[64];
        snprintf(highScoreText, sizeof(highScoreText), "Best WPM: %d", highScore);
        DrawText(highScoreText, width - MeasureText(highScoreText, 26) - 28, 24, 26, (Color){255, 215, 120, 255});
    }

    return action;
}

void UI_DrawGameplay(const GameSession *session, int highScore, float animationTime)
{
    int width;
    Rectangle promptBox;
    Rectangle inputBox;
    char buffer[128];
    char info[128];
    int promptFontSize;
    int inputFontSize;
    float liveWpm;
    Color timerColor;

    if (session == NULL) {
        return;
    }

    width = GetScreenWidth();
    promptBox = (Rectangle){70.0f, 185.0f, (float)width - 140.0f, 130.0f};
    inputBox = (Rectangle){70.0f, 355.0f, (float)width - 140.0f, 135.0f};

    UI_DrawBackground(animationTime);

    timerColor = (session->timeRemaining <= 10.0f) ? (Color){255, 99, 99, 255} : WHITE;
    snprintf(buffer, sizeof(buffer), "Time Left: %.1f s", session->timeRemaining);
    DrawText(buffer, 70, 26, 38, timerColor);

    liveWpm = GameSession_GetLiveWPM(session);
    snprintf(buffer, sizeof(buffer), "Live WPM: %.1f", liveWpm);
    DrawText(buffer, 70, 78, 30, (Color){173, 230, 255, 255});

    snprintf(buffer, sizeof(buffer), "Total Errors: %d", session->stats.errors);
    DrawText(buffer, 340, 78, 30, (Color){255, 188, 163, 255});

    snprintf(buffer, sizeof(buffer), "Difficulty: %s", Utils_GetDifficultyName(session->difficulty));
    DrawText(buffer, width - MeasureText(buffer, 27) - 70, 36, 27, ColorAlpha(WHITE, 0.95f));

    snprintf(buffer, sizeof(buffer), "Best WPM: %d", highScore);
    DrawText(buffer, width - MeasureText(buffer, 24) - 70, 78, 24, (Color){255, 214, 119, 255});

    DrawRectangleRec(promptBox, ColorAlpha(BLACK, 0.25f));
    DrawRectangleLinesEx(promptBox, 2.0f, ColorAlpha(WHITE, 0.7f));
    DrawText("Prompt", (int)promptBox.x + 16, (int)promptBox.y + 14, 26, ColorAlpha(WHITE, 0.9f));

    promptFontSize = UI_FitTextSize(session->currentPrompt, 33, 20, (int)promptBox.width - 34);
    DrawText(session->currentPrompt,
             (int)promptBox.x + 16,
             (int)promptBox.y + 58,
             promptFontSize,
             (Color){255, 246, 216, 255});

    DrawRectangleRec(inputBox, ColorAlpha(BLACK, 0.30f));
    DrawRectangleLinesEx(inputBox, 2.0f, (Color){106, 218, 255, 255});
    DrawText("Your Input", (int)inputBox.x + 16, (int)inputBox.y + 14, 26, ColorAlpha(WHITE, 0.9f));

    inputFontSize = 33;
    if (session->inputLength == 0) {
        DrawText("Start typing here...",
                 (int)inputBox.x + 16,
                 (int)inputBox.y + 64,
                 30,
                 ColorAlpha(WHITE, 0.45f));
    } else {
        DrawText(session->inputBuffer,
                 (int)inputBox.x + 16,
                 (int)inputBox.y + 64,
                 inputFontSize,
                 WHITE);
    }

    if (!session->finished && ((int)(animationTime * 2.5f) % 2 == 0)) {
        int caretX = (int)inputBox.x + 18 + MeasureText(session->inputBuffer, inputFontSize);
        int maxCaretX = (int)(inputBox.x + inputBox.width - 12.0f);

        if (caretX > maxCaretX) {
            caretX = maxCaretX;
        }

        DrawRectangle(caretX, (int)inputBox.y + 66, 3, 37, WHITE);
    }

    snprintf(info, sizeof(info), "Current line errors: %d", GameSession_GetCurrentLineErrors(session));
    DrawText(info, 70, 520, 26, ColorAlpha(WHITE, 0.88f));

    snprintf(info, sizeof(info), "Completed prompts: %d", session->stats.promptsCompleted);
    DrawText(info, 390, 520, 26, ColorAlpha(WHITE, 0.88f));

    snprintf(info, sizeof(info), "Accuracy so far: %.1f%%", Utils_CalculateAccuracy(session->stats.correctChars, session->stats.typedChars));
    DrawText(info, 750, 520, 26, ColorAlpha(WHITE, 0.88f));

    DrawText("Press [Enter] to submit line, [Backspace] to correct text.",
             (width - MeasureText("Press [Enter] to submit line, [Backspace] to correct text.", 20)) / 2,
             620,
             20,
             ColorAlpha(WHITE, 0.82f));
}

ResultAction UI_DrawResults(const GameSession *session, int highScore, bool isNewHighScore, float animationTime)
{
    ResultAction action;
    int width;
    char value[64];
    Rectangle replayButton;
    Rectangle menuButton;
    Rectangle exitButton;

    action.replay = false;
    action.backToMenu = false;
    action.exitGame = false;

    if (session == NULL) {
        return action;
    }

    width = GetScreenWidth();

    UI_DrawBackground(animationTime);

    DrawText("Session Complete",
             (width - MeasureText("Session Complete", 64)) / 2,
             56,
             64,
             (Color){255, 236, 170, 255});

    if (isNewHighScore) {
        int pulseSize = 34 + (int)(sinf(animationTime * 4.0f) * 3.0f);
        DrawText("NEW HIGH SCORE!",
                 (width - MeasureText("NEW HIGH SCORE!", pulseSize)) / 2,
                 132,
                 pulseSize,
                 (Color){255, 130, 110, 255});
    }

    UI_DrawStatCard((Rectangle){120.0f, 210.0f, 260.0f, 140.0f}, "WPM", TextFormat("%.1f", session->stats.wpm), (Color){130, 224, 255, 255});

    snprintf(value, sizeof(value), "%d", session->stats.errors);
    UI_DrawStatCard((Rectangle){420.0f, 210.0f, 260.0f, 140.0f}, "Errors", value, (Color){255, 173, 144, 255});

    snprintf(value, sizeof(value), "%.1f%%", session->stats.accuracy);
    UI_DrawStatCard((Rectangle){720.0f, 210.0f, 260.0f, 140.0f}, "Accuracy", value, (Color){171, 255, 181, 255});

    snprintf(value, sizeof(value), "%d", session->stats.promptsCompleted);
    UI_DrawStatCard((Rectangle){270.0f, 380.0f, 260.0f, 130.0f}, "Prompts", value, (Color){255, 231, 161, 255});

    snprintf(value, sizeof(value), "%d", highScore);
    UI_DrawStatCard((Rectangle){570.0f, 380.0f, 260.0f, 130.0f}, "Best WPM", value, (Color){227, 191, 255, 255});

    replayButton = (Rectangle){(float)width * 0.5f - 270.0f, 560.0f, 170.0f, 60.0f};
    menuButton = (Rectangle){(float)width * 0.5f - 85.0f, 560.0f, 170.0f, 60.0f};
    exitButton = (Rectangle){(float)width * 0.5f + 100.0f, 560.0f, 170.0f, 60.0f};

    if (UI_Button(replayButton, "Replay", 28, (Color){39, 144, 80, 255}, (Color){56, 172, 97, 255})) {
        action.replay = true;
    }
    if (UI_Button(menuButton, "Menu", 28, (Color){51, 106, 170, 255}, (Color){72, 130, 196, 255})) {
        action.backToMenu = true;
    }
    if (UI_Button(exitButton, "Exit", 28, (Color){148, 58, 58, 255}, (Color){176, 72, 72, 255})) {
        action.exitGame = true;
    }

    if (IsKeyPressed(KEY_R)) {
        action.replay = true;
    }
    if (IsKeyPressed(KEY_M)) {
        action.backToMenu = true;
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        action.exitGame = true;
    }

    DrawText("Keyboard shortcuts: [R] Replay  [M] Menu  [Esc] Exit",
             (width - MeasureText("Keyboard shortcuts: [R] Replay  [M] Menu  [Esc] Exit", 20)) / 2,
             640,
             20,
             ColorAlpha(WHITE, 0.82f));

    return action;
}
