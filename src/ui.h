#ifndef UI_H
#define UI_H

#include <stdbool.h>

#include "game.h"

typedef struct MenuAction {
    Difficulty selectedDifficulty;
    bool startGame;
    bool exitGame;
} MenuAction;

typedef struct ResultAction {
    bool replay;
    bool backToMenu;
    bool exitGame;
} ResultAction;

MenuAction UI_DrawMenu(Difficulty selectedDifficulty, int highScore, float animationTime);
void UI_DrawGameplay(const GameSession *session, int highScore, float animationTime);
ResultAction UI_DrawResults(const GameSession *session, int highScore, bool isNewHighScore, float animationTime);

#endif
