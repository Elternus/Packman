#include <iostream>
#include <iomanip>
#include <windows.h> //для изменения консоли
#include "audio.h"
#include "console.h"
#include "enums.h"
#include <chrono> //для считывания времени
#include <thread> //для задержки времени

using namespace std;

//----------------------------------------------------------------------------//
bool ERROR_LOADING = false;
vector<string> P_error = {
"┌────────────────────────────────────────────────────────────┐",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░███████╗██████╗░██████╗░░█████╗░██████╗░░░░░░░░░░░░│",
"│░░░░░░░░░██╔════╝██╔══██╗██╔══██╗██╔══██╗██╔══██╗░░░░░░░░░░░│",
"│░░░░░░░░░█████╗░░██████╔╝██████╔╝██║░░██║██████╔╝░░░░░░░░░░░│",
"│░░░░░░░░░██╔══╝░░██╔══██╗██╔══██╗██║░░██║██╔══██╗░░░░░░░░░░░│",
"│░░░░░░░░░███████╗██║░░██║██║░░██║╚█████╔╝██║░░██║░░░░░░░░░░░│",
"│░░░░░░░░░╚══════╝╚═╝░░╚═╝╚═╝░░╚═╝░╚════╝░╚═╝░░╚═╝░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░██╗░░░░░░█████╗░░█████╗░██████╗░██╗███╗░░██╗░██████╗░░░░│",
"│░░░░██║░░░░░██╔══██╗██╔══██╗██╔══██╗██║████╗░██║██╔════╝░░░░│",
"│░░░░██║░░░░░██║░░██║███████║██║░░██║██║██╔██╗██║██║░░██╗░░░░│",
"│░░░░██║░░░░░██║░░██║██╔══██║██║░░██║██║██║╚████║██║░░╚██╗░░░│",
"│░░░░███████╗╚█████╔╝██║░░██║██████╔╝██║██║░╚███║╚██████╔╝░░░│",
"│░░░░╚══════╝░╚════╝░╚═╝░░╚═╝╚═════╝░╚═╝╚═╝░░╚══╝░╚═════╝░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"│░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░░│",
"└────────────────────────────────────────────────────────────┘",
};
//----------------------------------------------------------------------------//

Console::Console() {}
Console::~Console() {}


void Console::ErrorLoading() {
    ERROR_LOADING = true;

    SetCursorePos(0, 0);
    for (string line : P_error) {
        cout << RESET << line;
    }
    SetCursorePos(0, 0);
}

void Console::SetCursorePos(int x, int y) {//Позиция курсора
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD position = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, position);
}

void Console::setCursorVisibility(bool visible) {//Видимость курсора
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);

    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void Console::SetConsoleSize(int width, int height) {//Размер консоли и запрет её редактирования

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }

    HWND hWnd = GetConsoleWindow();
    DWORD style = GetWindowLong(hWnd, GWL_STYLE);
    style &= ~WS_MAXIMIZEBOX;
    style &= ~WS_SIZEBOX;
    SetWindowLong(hWnd, GWL_STYLE, style);

    cout << "\x1b[8;" << width << ";" << height << "t";
}

void Console::ClearConsole() {
    system("cls");
    cout << RESET;
    SetCursorePos(0, 0);
}

void Console::RenderP(vector<string> Phone) {//Отрисовка фона
    SetCursorePos(0, 0);
    for (string line : Phone) {
        cout << RESET << line;
    }

    SetCursorePos(0, 0);
}

void Console::RenderT(vector<string> Text, int startX, int startY, string color) {//Отрисовка рисунка
    for (string line : Text) {
        SetCursorePos(startX, startY);
        cout << color << line << endl;
        startY++;
    }

    SetCursorePos(0, 0);
}

void Console::RenderN(vector<string> Text, int startX, int startY, string color) {//Отрисовка цифр
    for (string line : Text) {
        SetCursorePos(startX, startY);
        cout << color << line;
        startY++;
    }

    SetCursorePos(0, 0);
}

void Console::RenderS(int X, int Y, string string, std::string color) {
    SetCursorePos(X, Y);
    cout << color << string;
}

void Console::RenderPastPlace(std::string El, int X, int Y) {
    
    if (El == "o") {
        RenderS(X + 5, Y + 1, C_Point[PointType::Normal], PEACH);
    }
    else if (El == "Q") {
        RenderS(X + 5, Y + 1, C_Point[PointType::Buff], PEACH);
    } else {
        RenderS(X + 5, Y + 1, " ", RESET);
    }
}

void Console::ChangeScore(int score, int& Score, int& Points) {//Изменение и отрисвка количества очков
    Score += score;
    if (score == 1 || score == 10) {
        Points--;
    }

    SetCursorePos(37, 11);
    cout << setw(6) << setfill(' ') << left << GREEN << Score;

    SetCursorePos(0, 0);
}

void Console::RenderPlayer(int CurX, int CurY, int& PlayerX, int& PlayerY, Dir& PlDir) {//Отрисовка игрока
    SetCursorePos(PlayerX + 5, PlayerY + 1);
    cout << " ";

    SetCursorePos(CurX + 5, CurY + 1);
    cout << ORANGE << C_player[PlDir];

    SetCursorePos(0, 0);
}

void Console::RenderEndScore(int& Score) {//Отрисовка счёта игрока
    RenderT(T_score_Big, 2, 16, GREEN);
    RenderT(T_gameover, 3, 2, RED);
    vector<string> StringScore = { "","","" };

    while (Score > 0) { // Создание рисунка из счёта игрока
        int digit = Score % 10;

        vector<string> StringDigit = T_numbers[digit];
        for (int i = 0; i < 3; i++) {
            StringScore[i] = StringDigit[i] + "\x1b[C" + StringScore[i];
        }

        Score /= 10;
    }

    RenderN(StringScore, 28, 16, GREEN);

    SetCursorePos(0, 0);
}

void Console::RenderHearts(int& Lives) {//Отрисовка оставшихся и потеряных жизней
    RenderT(T_heart_Phone, 29, 19, RESET);

    for (int i = 0; i < Lives; i++) {
        RenderT(T_heart_N, 29 + (i * 8), 19, RED);
    }

    for (int j = 0; j < 3 - Lives; j++) {
        RenderT(T_heart_B, 45 - (j * 8), 19, GRAY);
    }
}

void Console::RenderDeath(Audio& audio, int& PlayerX, int& PlayerY, Dir& PlDir) {//Анимация смерти
    audio.PlayAudioMomently("AO_die");
    SetCursorePos(PlayerX + 5, PlayerY + 1);
    cout << ORANGE << C_player[PlDir];
    this_thread::sleep_for(chrono::milliseconds(300));
    for (string Pl : C_Die) {
        SetCursorePos(PlayerX + 5, PlayerY + 1);
        cout << ORANGE << Pl;
        this_thread::sleep_for(chrono::milliseconds(300));
    }

}