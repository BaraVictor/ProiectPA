#include "raylib.h"
#include "db_manager.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROWS 25
#define MAX_COLS 25
#define MAX_WORDS 15

char grid[MAX_ROWS][MAX_COLS];
char playerGrid[MAX_ROWS][MAX_COLS];
int cellNumbers[MAX_ROWS][MAX_COLS];

typedef enum {
    SCREEN_MENU,
    SCREEN_CHOOSE_GAME,
    SCREEN_PLAY,
    SCREEN_INSTRUCTOR
} GameScreen;

// Paleta de culori
Color bgDark = { 15, 23, 42, 255 };
Color panelDark = { 30, 41, 59, 255 };
Color btnBase = { 56, 189, 248, 255 };
Color btnHover = { 14, 165, 233, 255 };
Color cellEmpty = { 241, 245, 249, 255 };
Color cellHighlight = { 244, 114, 182, 255 };
Color cellActive = { 203, 213, 225, 255 };
Color textCorrect = { 34, 197, 94, 255 };
Color textWrong = { 239, 68, 68, 255 };
Color textNormal = { 15, 23, 42, 255 };

void initGrid() {
    for(int i=0; i<MAX_ROWS; i++) {
        for(int j=0; j<MAX_COLS; j++) {
            grid[i][j] = ' '; playerGrid[i][j] = '#'; cellNumbers[i][j] = 0;
        }
    }
}

bool canPlaceWord(char* wordText, int r, int c, Direction dir, int wordIndex) {
    int len = strlen(wordText); bool intersects = false;
    if (dir == HORIZONTAL) {
        if (c+len > MAX_COLS) return false;
        if (c > 0 && grid[r][c-1] != ' ') return false;
        if (c+len < MAX_COLS && grid[r][c+len] != ' ') return false;
        for (int i=0; i<len; i++) {
            if (grid[r][c+i] == wordText[i]) intersects = true;
            else if (grid[r][c+i] != ' ') return false;
            else {
                if (r > 0 && grid[r-1][c+i] != ' ') return false;
                if (r < MAX_ROWS-1 && grid[r+1][c+i] != ' ') return false;
            }
        }
    } else {
        if (r+len > MAX_ROWS) return false;
        if (r > 0 && grid[r-1][c] != ' ') return false;
        if (r+len < MAX_ROWS && grid[r+len][c] != ' ') return false;
        for (int i=0; i<len; i++) {
            if (grid[r+i][c] == wordText[i]) intersects = true;
            else if (grid[r+i][c] != ' ') return false;
            else {
                if (c > 0 && grid[r+i][c-1] != ' ') return false;
                if (c < MAX_COLS-1 && grid[r+i][c+1] != ' ') return false;
            }
        }
    }
    if (wordIndex > 0 && !intersects) return false;
    return true;
}

void placeWord(char* wordText, int r, int c, Direction dir, bool addedCells[]) {
    int len = strlen(wordText);
    for (int i=0; i<len; i++) {
        if (dir == HORIZONTAL) {
            if (grid[r][c+i] == ' ') { grid[r][c+i] = wordText[i]; addedCells[i] = true; }
            else addedCells[i] = false;
        } else {
            if (grid[r+i][c] == ' ') { grid[r+i][c] = wordText[i]; addedCells[i] = true; }
            else addedCells[i] = false;
        }
    }
}

void removeWord(int r, int c, int len, Direction dir, bool addedCells[]) {
    for (int i=0; i<len; i++) {
        if (addedCells[i]) {
            if (dir == HORIZONTAL) grid[r][c+i] = ' ';
            else grid[r+i][c] = ' ';
        }
    }
}

bool generateCrossword(Word words[], int numWords, int currentIndex) {
    if (currentIndex == numWords) return true;
    int len = strlen(words[currentIndex].text); bool addedCells[MAX_WORD_LEN];

    if (currentIndex == 0) {
        int startR = MAX_ROWS/2; int startC = (MAX_COLS-len)/2; Direction dir = HORIZONTAL;
        if (canPlaceWord(words[currentIndex].text, startR, startC, dir, currentIndex)) {
            placeWord(words[currentIndex].text, startR, startC, dir, addedCells);
            words[currentIndex].r = startR; words[currentIndex].c = startC; words[currentIndex].dir = dir; words[currentIndex].placed = true;
            if (generateCrossword(words, numWords, currentIndex + 1)) return true;
            removeWord(startR, startC, len, dir, addedCells); words[currentIndex].placed = false;
        }
        return false;
    }

    for (int r=0; r<MAX_ROWS; r++) {
        for (int c=0; c<MAX_COLS; c++) {
            for (int d=0; d<=1; d++) {
                Direction dir = (Direction)d;
                if (canPlaceWord(words[currentIndex].text, r, c, dir, currentIndex)) {
                    placeWord(words[currentIndex].text, r, c, dir, addedCells);
                    words[currentIndex].r = r; words[currentIndex].c = c; words[currentIndex].dir = dir; words[currentIndex].placed = true;
                    if (generateCrossword(words, numWords, currentIndex + 1)) return true;
                    removeWord(r, c, len, dir, addedCells); words[currentIndex].placed = false;
                }
            }
        }
    }
    return false;
}

void assignCellNumbers(Word words[], int numWords) {
    int counter = 1;
    for (int i=0; i<numWords; i++) {
        if (words[i].placed && cellNumbers[words[i].r][words[i].c] == 0) {
            cellNumbers[words[i].r][words[i].c] = counter++;
        }
    }
}

void setupPlayerGrid() {
    for(int i=0; i<MAX_ROWS; i++) {
        for(int j=0; j<MAX_COLS; j++) {
            if (grid[i][j] != ' ') playerGrid[i][j] = ' ';
        }
    }
}

bool isCellInActiveWord(Word w, int r, int c) {
    if (!w.placed) return false;
    int len = strlen(w.text);
    if (w.dir == HORIZONTAL) return (r == w.r && c >= w.c && c < w.c + len);
    else return (c == w.c && r >= w.r && r < w.r + len);
}

bool checkWinCondition() {
    int totalLetters = 0, correctLetters = 0;
    for (int i=0; i<MAX_ROWS; i++) {
        for (int j=0; j<MAX_COLS; j++) {
            if (grid[i][j] != ' ') {
                totalLetters++;
                if (playerGrid[i][j] == grid[i][j]) correctLetters++;
            }
        }
    }
    if (totalLetters == 0) return false;
    return (totalLetters == correctLetters);
}

bool DrawButton(Rectangle rect, const char* text, Font font, float fontSize, Color baseCol, Color hoverCol, Color textCol) {
    bool clicked = false;
    Vector2 mousePos = GetMousePosition();
    Color drawCol = baseCol;
    if (CheckCollisionPointRec(mousePos, rect)) {
        drawCol = hoverCol;
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) clicked = true;
    }
    DrawRectangleRounded(rect, 0.2f, 10, drawCol);
    DrawRectangleRoundedLines(rect, 0.2f, 10, 2, BLACK);
    Vector2 tSize = MeasureTextEx(font, text, fontSize, 1);
    DrawTextEx(font, text, (Vector2){rect.x + (rect.width - tSize.x)/2, rect.y + (rect.height - tSize.y)/2}, fontSize, 1, textCol);
    return clicked;
}

float DrawTextWrappedEx(Font font, const char *text, Vector2 position, float fontSize, Color tint, float maxW) {
    char buffer[1024]; strncpy(buffer, text, 1023); buffer[1023] = '\0';
    float currentY = position.y; char *word = strtok(buffer, " "); char line[1024] = "";
    while (word != NULL) {
        char testLine[1024]; strcpy(testLine, line);
        if (strlen(testLine) > 0) strcat(testLine, " ");
        strcat(testLine, word);
        if (MeasureTextEx(font, testLine, fontSize, 1).x > maxW) {
            DrawTextEx(font, line, (Vector2){position.x, currentY}, fontSize, 1, tint);
            strcpy(line, word); currentY += fontSize + 4;
        } else strcpy(line, testLine);
        word = strtok(NULL, " ");
    }
    if (strlen(line) > 0) {
        DrawTextEx(font, line, (Vector2){position.x, currentY}, fontSize, 1, tint);
        currentY += fontSize + 4;
    }
    return currentY;
}


// --- MAIN ---
int main(void) {
    Word dictionary[MAX_WORDS];
    int numWords = 0;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "Crossword Gamification");

    int monitor = GetCurrentMonitor();
    int screenW = GetMonitorWidth(monitor);
    int screenH = GetMonitorHeight(monitor);
    SetWindowSize(screenW, screenH);
    ToggleFullscreen();
    SetTargetFPS(60);

    Font customFont = LoadFontEx("C:\\Windows\\Fonts\\arial.ttf", 64, NULL, 512);

    float fontTitle = screenH * 0.040f, fontMenu = screenH * 0.035f;
    float fontClueTitle = screenH * 0.022f, fontClueText = screenH * 0.018f;

    int CELL_SIZE = (screenH * 0.85f) / MAX_ROWS;
    if (CELL_SIZE < 25) CELL_SIZE = 25;

    int gridTotalHeight = MAX_ROWS * CELL_SIZE;
    int OFFSET_Y = (screenH - gridTotalHeight) / 2;
    if (OFFSET_Y < fontTitle + 30) OFFSET_Y = fontTitle + 30;

    int OFFSET_X = screenW * 0.05f;
    int panelX = OFFSET_X + (MAX_COLS * CELL_SIZE) + (screenW * 0.04f);
    int panelW = screenW - panelX - (screenW * 0.04f);
    int panelH = gridTotalHeight;

    GameScreen currentScreen = SCREEN_MENU;
    int selectedR = -1, selectedC = -1, activeWordIndex = -1;
    bool isGameLoaded = false, playerWon = false;

    // Variabile pentru Meniul Instructor
    char inputWord[MAX_WORD_LEN] = "\0"; char inputClue[MAX_CLUE_LEN] = "\0";
    int wordCount = 0, clueCount = 0;
    bool typingWord = true;
    char statusMsg[100] = "\0";

    // Aici tinem minte cele 7 cuvinte inainte sa le salvam in DB
    Word customCrossword[7];
    int customCrosswordCount = 0;

    while (!WindowShouldClose()) {

        // ---- 1. MENIU PRINCIPAL ----
        if (currentScreen == SCREEN_MENU) {
            BeginDrawing(); ClearBackground(bgDark);
            const char* title = "PLATFORMA GAMIFICATION: MODULUL 7";
            Vector2 titleSize = MeasureTextEx(customFont, title, fontTitle * 1.2f, 2);
            DrawTextEx(customFont, title, (Vector2){(screenW - titleSize.x)/2, screenH * 0.2f}, fontTitle * 1.2f, 2, WHITE);

            float btnW = screenW * 0.35f, btnH = screenH * 0.08f;
            float btnX = (screenW - btnW) / 2, startY = screenH * 0.4f;

            if (DrawButton((Rectangle){btnX, startY, btnW, btnH}, "1. Joaca Crossword", customFont, fontMenu, btnBase, btnHover, WHITE)) {
                currentScreen = SCREEN_CHOOSE_GAME;
            }
            if (DrawButton((Rectangle){btnX, startY + btnH * 1.5f, btnW, btnH}, "2. Creeaza Rebus Special (Instructor)", customFont, fontMenu, btnBase, btnHover, WHITE)) {
                currentScreen = SCREEN_INSTRUCTOR;
                statusMsg[0] = '\0'; customCrosswordCount = 0; // Resetare sesiune creare
            }
            if (DrawButton((Rectangle){btnX, startY + btnH * 3.0f, btnW, btnH}, "3. Iesire din Joc", customFont, fontMenu, RED, MAROON, WHITE)) break;
            EndDrawing();
        }

        // ---- 2. MENIU SELECTARE JOC ----
        else if (currentScreen == SCREEN_CHOOSE_GAME) {
            BeginDrawing(); ClearBackground(bgDark);
            DrawTextEx(customFont, "SELECTEAZA TIPUL DE JOC", (Vector2){(screenW - MeasureTextEx(customFont, "SELECTEAZA TIPUL DE JOC", fontTitle * 1.2f, 2).x)/2, screenH * 0.15f}, fontTitle * 1.2f, 2, WHITE);

            float btnW = screenW * 0.45f, btnH = screenH * 0.08f, btnX = (screenW - btnW) / 2;

            if (DrawButton((Rectangle){btnX, screenH * 0.35f, btnW, btnH}, "Generare Rapida (7 Cuvinte Aleatorii)", customFont, fontMenu, btnBase, btnHover, WHITE)) {
                initGrid();
                if (connect_to_db()) { fetch_random_7_words(dictionary, &numWords); close_db(); }
                generateCrossword(dictionary, numWords, 0); setupPlayerGrid(); assignCellNumbers(dictionary, numWords);
                playerWon = false; currentScreen = SCREEN_PLAY;
            }

            // AICI ESTE NOUL BUTON PENTRU REBUSUL INSTRUCTORULUI
            if (DrawButton((Rectangle){btnX, screenH * 0.50f, btnW, btnH}, "Joaca Rebusul Special (Custom)", customFont, fontMenu, cellHighlight, MAGENTA, WHITE)) {
                initGrid();
                if (connect_to_db()) { fetch_custom_crossword(dictionary, &numWords); close_db(); }
                generateCrossword(dictionary, numWords, 0); setupPlayerGrid(); assignCellNumbers(dictionary, numWords);
                playerWon = false; currentScreen = SCREEN_PLAY;
            }

            if (DrawButton((Rectangle){btnX, screenH * 0.65f, btnW, btnH}, "Generare Lunga (Tot Modulul)", customFont, fontMenu, btnBase, btnHover, WHITE)) {
                initGrid();
                if (connect_to_db()) { fetch_words_from_db("Modulul 7", dictionary, &numWords, 12); close_db(); }
                generateCrossword(dictionary, numWords, 0); setupPlayerGrid(); assignCellNumbers(dictionary, numWords);
                playerWon = false; currentScreen = SCREEN_PLAY;
            }

            if (DrawButton((Rectangle){btnX, screenH * 0.85f, btnW, btnH}, "< Inapoi", customFont, fontMenu, panelDark, GRAY, WHITE)) currentScreen = SCREEN_MENU;
            EndDrawing();
        }

        // ---- 3. JOC ----
        else if (currentScreen == SCREEN_PLAY) {
            if (!playerWon) {
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    int mx = GetMouseX(), my = GetMouseY(), col = (mx - OFFSET_X) / CELL_SIZE, row = (my - OFFSET_Y) / CELL_SIZE;
                    if (row >= 0 && row < MAX_ROWS && col >= 0 && col < MAX_COLS && playerGrid[row][col] != '#') {
                        selectedR = row; selectedC = col; activeWordIndex = -1;
                        for (int i=0; i<numWords; i++) if (isCellInActiveWord(dictionary[i], row, col)) { activeWordIndex = i; break; }
                    } else { selectedR = -1; selectedC = -1; activeWordIndex = -1; }
                }

                if (selectedR != -1 && selectedC != -1) {
                    int key = GetCharPressed();
                    while (key > 0) {
                        if ((key >= 32) && (key <= 125)) {
                            playerGrid[selectedR][selectedC] = toupper((char)key);
                            if (activeWordIndex != -1) {
                                if (dictionary[activeWordIndex].dir == HORIZONTAL && selectedC < MAX_COLS-1 && playerGrid[selectedR][selectedC+1] != '#') selectedC++;
                                else if (dictionary[activeWordIndex].dir == VERTICAL && selectedR < MAX_ROWS-1 && playerGrid[selectedR+1][selectedC] != '#') selectedR++;
                            }
                        }
                        key = GetCharPressed();
                    }
                    if (IsKeyPressed(KEY_BACKSPACE)) {
                        playerGrid[selectedR][selectedC] = ' ';
                        if (activeWordIndex != -1) {
                            if (dictionary[activeWordIndex].dir == HORIZONTAL && selectedC > 0 && playerGrid[selectedR][selectedC-1] != '#') selectedC--;
                            else if (dictionary[activeWordIndex].dir == VERTICAL && selectedR > 0 && playerGrid[selectedR-1][selectedC] != '#') selectedR--;
                        }
                    }
                }
                if (checkWinCondition()) playerWon = true;
            }
            if (IsKeyPressed(KEY_ESCAPE)) currentScreen = SCREEN_MENU;

            BeginDrawing(); ClearBackground(bgDark);
            if (DrawButton((Rectangle){OFFSET_X, OFFSET_Y - fontTitle - 20, screenW * 0.1f, fontTitle + 10}, "< Inapoi", customFont, fontTitle * 0.6f, panelDark, GRAY, WHITE)) currentScreen = SCREEN_MENU;
            DrawTextEx(customFont, "MODULUL 7: DEZVOLTAREA CONȚINUTULUI DIGITAL", (Vector2){OFFSET_X + (screenW * 0.11f), OFFSET_Y - fontTitle - 10}, fontTitle, 2, WHITE);

            for (int i = 0; i < MAX_ROWS; i++) {
                for (int j = 0; j < MAX_COLS; j++) {
                    int rectX = OFFSET_X + j * CELL_SIZE, rectY = OFFSET_Y + i * CELL_SIZE;
                    if (playerGrid[i][j] != '#') {
                        Color cellColor = cellEmpty;
                        if (activeWordIndex != -1 && isCellInActiveWord(dictionary[activeWordIndex], i, j)) cellColor = cellHighlight;
                        if (i == selectedR && j == selectedC) cellColor = cellActive;
                        DrawRectangle(rectX, rectY, CELL_SIZE, CELL_SIZE, cellColor);
                        DrawRectangleLines(rectX, rectY, CELL_SIZE, CELL_SIZE, bgDark);
                        if (cellNumbers[i][j] > 0) {
                            char numStr[4]; sprintf(numStr, "%d", cellNumbers[i][j]);
                            DrawTextEx(customFont, numStr, (Vector2){rectX + 2, rectY + 2}, CELL_SIZE * 0.35f, 1, DARKGRAY);
                        }
                        if (playerGrid[i][j] != ' ') {
                            Color tColor = (playerGrid[i][j] == grid[i][j]) ? textCorrect : textWrong;
                            char textStr[2] = { playerGrid[i][j], '\0' };
                            Vector2 tSize = MeasureTextEx(customFont, textStr, CELL_SIZE * 0.7f, 1);
                            DrawTextEx(customFont, textStr, (Vector2){rectX + (CELL_SIZE - tSize.x)/2, rectY + (CELL_SIZE - tSize.y)/2}, CELL_SIZE * 0.7f, 1, tColor);
                        }
                    }
                }
            }

            DrawRectangleRounded((Rectangle){ panelX, OFFSET_Y, panelW, panelH }, 0.05f, 10, panelDark);
            DrawTextEx(customFont, "INDICIILE REBUSULUI", (Vector2){panelX + 25, OFFSET_Y + 20}, fontClueTitle * 1.2f, 2, WHITE);
            DrawLine(panelX + 20, OFFSET_Y + 60, panelX + panelW - 20, OFFSET_Y + 60, LIGHTGRAY);

            float currentY = OFFSET_Y + 75;
            for (int i = 0; i < numWords; i++) {
                if (dictionary[i].placed) {
                    Color clueTitleCol = (i == activeWordIndex) ? cellHighlight : LIGHTGRAY;
                    Color clueTextCol = (i == activeWordIndex) ? WHITE : GRAY;
                    char header[50]; sprintf(header, "%d %s.", cellNumbers[dictionary[i].r][dictionary[i].c], dictionary[i].dir == HORIZONTAL ? "Orizontal" : "Vertical");
                    DrawTextEx(customFont, header, (Vector2){panelX + 25, currentY}, fontClueTitle, 1, clueTitleCol);
                    currentY += fontClueTitle * 1.2f;
                    currentY = DrawTextWrappedEx(customFont, dictionary[i].clue, (Vector2){panelX + 25, currentY}, fontClueText, clueTextCol, panelW - 50);
                    currentY += fontClueText * 0.8f;
                }
            }

            if (playerWon) {
                DrawRectangle(0, 0, screenW, screenH, (Color){ 15, 23, 42, 220 });
                const char* winMsg = "FELICITĂRI! AI COMPLETAT REBUSUL!";
                Vector2 winSize = MeasureTextEx(customFont, winMsg, fontTitle * 2, 2);
                DrawTextEx(customFont, winMsg, (Vector2){(screenW - winSize.x)/2, screenH * 0.35f}, fontTitle * 2, 2, textCorrect);
                if (DrawButton((Rectangle){(screenW - screenW * 0.25f)/2, screenH * 0.55f, screenW * 0.25f, screenH * 0.08f}, "Inapoi la Meniu", customFont, fontMenu, btnBase, btnHover, WHITE)) {
                    currentScreen = SCREEN_MENU;
                }
            }
            EndDrawing();
        }

        // ---- 4. MOD INSTRUCTOR (CREARE REBUS 7 CUVINTE) ----
        else if (currentScreen == SCREEN_INSTRUCTOR) {

            Rectangle boxWord = { screenW * 0.05f, screenH * 0.35f, screenW * 0.45f, screenH * 0.07f };
            Rectangle boxClue = { screenW * 0.05f, screenH * 0.55f, screenW * 0.45f, screenH * 0.07f };

            if (customCrosswordCount < 7) {
                if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                    Vector2 mousePos = GetMousePosition();
                    if (CheckCollisionPointRec(mousePos, boxWord)) typingWord = true;
                    else if (CheckCollisionPointRec(mousePos, boxClue)) typingWord = false;
                }

                int key = GetCharPressed();
                while (key > 0) {
                    if ((key >= 32) && (key <= 125)) {
                        if (typingWord && wordCount < MAX_WORD_LEN - 1) {
                            inputWord[wordCount] = toupper((char)key); inputWord[wordCount+1] = '\0'; wordCount++;
                        } else if (!typingWord && clueCount < MAX_CLUE_LEN - 1) {
                            inputClue[clueCount] = (char)key; inputClue[clueCount+1] = '\0'; clueCount++;
                        }
                    }
                    key = GetCharPressed();
                }

                if (IsKeyPressed(KEY_BACKSPACE)) {
                    if (typingWord && wordCount > 0) { wordCount--; inputWord[wordCount] = '\0'; }
                    else if (!typingWord && clueCount > 0) { clueCount--; inputClue[clueCount] = '\0'; }
                }
            }

            BeginDrawing(); ClearBackground(bgDark);
            DrawTextEx(customFont, "MOD INSTRUCTOR: CREEAZA UN REBUS CUSTOM (7 CUVINTE)", (Vector2){screenW * 0.05f, screenH * 0.10f}, fontTitle * 1.1f, 1, cellHighlight);

            if (customCrosswordCount < 7) {
                DrawTextEx(customFont, "Cuvant:", (Vector2){screenW * 0.05f, screenH * 0.30f}, fontMenu, 1, LIGHTGRAY);
                DrawRectangleRec(boxWord, typingWord ? cellActive : WHITE);
                DrawRectangleLinesEx(boxWord, 2, typingWord ? btnBase : DARKGRAY);
                DrawTextEx(customFont, inputWord, (Vector2){boxWord.x + 10, boxWord.y + 10}, fontMenu, 1, BLACK);

                DrawTextEx(customFont, "Indiciu (Explicatia cuvantului):", (Vector2){screenW * 0.05f, screenH * 0.50f}, fontMenu, 1, LIGHTGRAY);
                DrawRectangleRec(boxClue, !typingWord ? cellActive : WHITE);
                DrawRectangleLinesEx(boxClue, 2, !typingWord ? btnBase : DARKGRAY);
                DrawTextEx(customFont, inputClue, (Vector2){boxClue.x + 10, boxClue.y + 10}, fontMenu, 1, BLACK);

                char addBtnText[50]; sprintf(addBtnText, "Adauga in lista (%d/7)", customCrosswordCount + 1);
                if (DrawButton((Rectangle){screenW * 0.05f, screenH * 0.7f, screenW * 0.25f, screenH * 0.08f}, addBtnText, customFont, fontMenu, btnBase, btnHover, WHITE)) {
                    if (wordCount > 0 && clueCount > 0) {
                        strcpy(customCrossword[customCrosswordCount].text, inputWord);
                        strcpy(customCrossword[customCrosswordCount].clue, inputClue);
                        customCrosswordCount++;
                        inputWord[0] = '\0'; wordCount = 0; inputClue[0] = '\0'; clueCount = 0; typingWord = true;
                        strcpy(statusMsg, "Cuvant adaugat in memorie!");
                    } else strcpy(statusMsg, "Eroare: Completeaza ambele campuri!");
                }
            } else {
                DrawTextEx(customFont, "Setul de 7 cuvinte este complet!", (Vector2){screenW * 0.05f, screenH * 0.40f}, fontTitle, 1, textCorrect);
                if (DrawButton((Rectangle){screenW * 0.05f, screenH * 0.50f, screenW * 0.3f, screenH * 0.1f}, "SALVEAZA REBUS IN BAZA DE DATE", customFont, fontMenu, textCorrect, GREEN, WHITE)) {
                    if (connect_to_db()) {
                        if (save_custom_crossword(customCrossword, 7)) strcpy(statusMsg, "Rebus creat cu succes! Poti sa il joci din meniu.");
                        else strcpy(statusMsg, "Eroare la salvarea in DB.");
                        close_db();
                    }
                }
            }

            DrawTextEx(customFont, statusMsg, (Vector2){screenW * 0.05f, screenH * 0.85f}, fontMenu, 1, cellHighlight);

            if (DrawButton((Rectangle){screenW * 0.05f + screenW * 0.3f, screenH * 0.7f, screenW * 0.15f, screenH * 0.08f}, "< Inapoi", customFont, fontMenu, RED, MAROON, WHITE)) {
                currentScreen = SCREEN_MENU;
            }

            // PANOU DREAPTA: Lista de cuvinte adaugate
            float rightPanelX = screenW * 0.55f;
            DrawRectangleRounded((Rectangle){ rightPanelX, screenH * 0.25f, screenW * 0.4f, screenH * 0.6f }, 0.05f, 10, panelDark);
            DrawTextEx(customFont, "Cuvinte Adaugate pentru Rebus:", (Vector2){rightPanelX + 20, screenH * 0.27f}, fontClueTitle * 1.2f, 1, WHITE);
            DrawLine(rightPanelX + 20, screenH * 0.32f, rightPanelX + screenW * 0.38f, screenH * 0.32f, LIGHTGRAY);

            float listY = screenH * 0.35f;
            for (int i = 0; i < customCrosswordCount; i++) {
                char listItem[300]; sprintf(listItem, "%d. %s - %s", i + 1, customCrossword[i].text, customCrossword[i].clue);
                listY = DrawTextWrappedEx(customFont, listItem, (Vector2){rightPanelX + 20, listY}, fontClueText, LIGHTGRAY, screenW * 0.36f);
                listY += 10;
            }

            EndDrawing();
        }
    }

    UnloadFont(customFont);
    CloseWindow();
    return 0;
}