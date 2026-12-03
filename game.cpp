#include <iostream>//ну без этого никак
#include <windows.h> //для изменения консоли
#include <chrono> //для считывания времени
#include <thread> //для задержки времени
#include <conio.h> //для считывание клафиш
#include <fstream>//для запуска параллельных циклов 
#include <string>//для храния строк и тяжёлых символов
#include <vector> //для создания списков
#include <map> //для создания словарей
#include <iomanip> //для вывода количества очков
#include <random> //для рандома противников
#include <cmath> //для более удобных расчётов

#include "game.h"
#include "audio.h"
#include "console.h"
#include "loader.h"
#include "enemy.h"
#include "enums.h"

using namespace std;

Game::Game(Audio& audio, Console& console, Loader& loader) : audio(audio), console(console), loader(loader) {};
Game::~Game() {};

void Game::EatCherry() {//Изменение состояния призраков на испуганное
    for (int i = 0; i < Enemies.size(); i++) {
        Enemies[i].state = EnemyState::Scared;
        Enemies[i].Timer = EatTime;
    }
    GhostsScared = true;
    GhostsScaredTime = EatTime;
    audio.StopAudio("AP_ghostN");
    audio.PlayAudioPhone("AP_ghostS");
}

int Game::TpPlayer() {//Телепортация игрока
    if (PlayerX == 1) {
        if (ChMap[9][17] == "o") {
            console.ChangeScore(1, Score, Points);
            ChMap[9][17] = " ";
            LastEatTime = 1;
        }
        return 17;
    }
    else {
        if (ChMap[9][1] == "o") {
            console.ChangeScore(1, Score, Points);
            ChMap[9][1] = " ";
            LastEatTime = 1;
        }
        return 1;
    }
}

void Game::PlayerMove() {//Движение игрока
    int CurX = PlayerX;
    int CurY = PlayerY;

    string El;
    switch (PlDir)//Предположительное положение игрока
    {
    case Dir::Up:
        CurY -= 1;
        break;
    case Dir::Down:
        CurY += 1;
        break;
    case Dir::Left:
        CurX -= 1;
        break;
    case Dir::Right:
        CurX += 1;
        break;
    }
    El = ChMap[CurY][CurX];


    if (El == "X") {//Стена
        CurY = PlayerY;
        CurX = PlayerX;
    }
    else if (El == " ") {
        //Ну просто пустая ячейка
    }
    else if (El == "o") {//Простая точка
        ChMap[CurY][CurX] = " ";
        console.ChangeScore(1, Score, Points);
        LastEatTime = 1;
    }
    else if (El == "Q") {//Вишея
        EatCherry();
        audio.PlayAudioMomently("AO_eatC");
        ChMap[CurY][CurX] = " ";
        console.ChangeScore(10, Score, Points);
    }
    else if (El == "#") {//Телепорт
        CurX = TpPlayer();
    }

    console.RenderPlayer(CurX, CurY, PlayerX, PlayerY, PlDir);
    PlayerX = CurX;
    PlayerY = CurY;

    if (EMap[PlayerY][PlayerX] == "E") {//Проверка на косание с призраком(со стороны игрока)
        for (int i = 0; i < Enemies.size(); i++) {
            Enemies[i].KillCheck(EMap,PlayerX, PlayerY, Score, Points);
        }
    }
}
//---------------------------Циклы игры--------------------------//

void Game::UpdateM() {//Цикл для смены цвета надписи при запуске игры
    while (!SPress) {
        console.RenderT(console.T_press, 3, 12, YELLOW);
        if (SPress) {
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(200));
        console.RenderT(console.T_press, 3, 12);
        if (SPress) {
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

void Game::Update() {//Цикл с фиксированным тикрейтом для основной игры
    while (Playing) {
        this_thread::sleep_for(chrono::milliseconds(200));
        if (LastEatTime > 0) {
            LastEatTime -= 1;
        }

        PlayerMove();

        for (size_t i = 0; i < Enemies.size() && !deathPending; i++) {
            Enemies[i].MoveEnemy(EMap, ChMap, PlayerX, PlayerY, Score, Points);
        }

        if (deathPending) {
            deathPending = false;
            Death();    
            if (!Playing) break;
            continue;
        }

        if (GhostsScaredTime > 0) {//Изменение времени уязвимости призрака
            GhostsScaredTime -= 1;
        }
        else if (GhostsScared) {
            GhostsScared = false;


            audio.StopAudio("AP_ghostS");
            audio.PlayAudioPhone("AP_ghostN");

        }


        if (LastEatTime != 0) {
            audio.PlayAudioMomently("AO_eatP");
        }

        if (Points == 0) {//Проверка на то закончились ли точки
            audio.PlayAudioMomently("AO_levelUp");
            break;
        }

    }
}

void Game::Start1() {//Запуск приложения

    console.SetConsoleSize(23, 62);
    console.setCursorVisibility(false);
    console.SetCursorePos(0, 0);

    //Загрузка файлов
    console.P_Load = loader.ReadP("UI/P_Load.txt");
    console.RenderP(console.P_Load);

    console.P_Map = loader.ReadP("UI/P_Map.txt");
    console.P_Menu = loader.ReadP("UI/P_Menu.txt");
    console.P_End = loader.ReadP("UI/P_End.txt");

    console.T_esc = loader.ReadT("UI/T_esc.txt");
    console.T_lives = loader.ReadT("UI/T_lives.txt");
    console.T_heart_Phone = loader.ReadT("UI/T_heartPhone.txt");
    console.T_heart_N = loader.ReadT("UI/T_heartNormal.txt");
    console.T_heart_B = loader.ReadT("UI/T_heartBroken.txt");
    console.T_packman = loader.ReadT("UI/T_packman.txt");
    console.T_press = loader.ReadT("UI/T_press.txt");
    console.T_score = loader.ReadT("UI/T_score.txt");
    console.T_points_Out = loader.ReadT("UI/G_pointsOut.txt");
    console.T_score_Big = loader.ReadT("UI/T_scoreBig.txt");
    console.T_gameover = loader.ReadT("UI/T_gameover.txt");
    console.T_press_Small = loader.ReadT("UI/T_pressSmall.txt");

    G_points = loader.ReadG("UI/G_points.txt", CMap);

    console.C_Point[PointType::Normal] = loader.ReadC("UI/C_point.txt");
    console.C_Point[PointType::Buff] = loader.ReadC("UI/C_cherry.txt");
    console.C_Die[3] = console.C_Point[PointType::Normal];
    console.C_Enemy[EnemyState::Scared] = loader.ReadC("UI/C_enem.txt");
    console.C_Enemy[EnemyState::Normal] = loader.ReadC("UI/C_enemy.txt");

    audio.load("AO_die", "Audio/AO_die.wav");
    audio.load("AO_start", "Audio/AO_start.wav");
    audio.load("AO_eatP", "Audio/AO_eatPoint.wav");
    audio.load("AO_eatC", "Audio/AO_eatCherry.wav");
    audio.load("AO_eatG", "Audio/AO_eatGhost.wav");
    audio.load("AO_levelUp", "Audio/AO_levelUp.wav");

    audio.load("AP_ghostN", "Audio/AP_ghostNormal.mp3");
    audio.load("AP_ghostS", "Audio/AP_ghostScared.mp3");


    for (int i = 0; i < 10; i++) {
        string name = "UI/" + to_string(i) + ".txt";
        console.T_numbers.push_back(loader.ReadT(name));
    }
}

void Game::Start2() {//Запуск меню
    console.ClearConsole();

    console.RenderP(console.P_Menu);
    console.RenderT(console.T_esc, 2, 19, RED);
    SPress = false;
    UpdateM();

}

void Game::Start3(bool firsTry) {//Запуск игры
    console.ClearConsole();

    console.RenderP(console.P_Map);
    console.RenderT(console.T_score, 31, 7, GREEN);
    console.RenderT(console.T_lives, 29, 15, ORANGE);
    console.RenderT(console.T_packman, 26, 2, YELLOW);
    console.RenderT(console.T_points_Out, 5, 1, PEACH);
    console.RenderHearts(Lives);
    //Задание переменных
    PlayerX = 9;
    PlayerY = 11;
    PlDir = Dir::Up;
    Points = TotalPoints;
    canPress = false;
    console.RenderPlayer(PlayerX, PlayerY, PlayerX, PlayerY, PlDir);

    if (firsTry) {//Вступление при начале новой игры
        Lives = 3;
        console.RenderHearts(Lives);
        console.RenderS(11, 8, "!READY!", ORANGE);
        audio.PlayAudioMomently("AO_start");
        this_thread::sleep_for(chrono::milliseconds(5000));

        console.RenderT(console.T_points_Out, 5, 1, PEACH);
        firsTry = false;
    }

    //Очистка таблицы для рсчитывания логики
    ChMap = CMap;
    EMap = CMap;
    canPress = true;


    Enemies.clear();


    audio.StopAudio("AP_ghostS");
    audio.PlayAudioPhone("AP_ghostN");

    //Создание новых призраков
    Enemies.push_back(Enemy(EMap, 9, 9, Dir::Up, audio, console, *this));
    Enemies.push_back(Enemy(EMap, 8, 9, Dir::Right, audio, console, *this));
    Enemies.push_back(Enemy(EMap, 10, 9, Dir::Left, audio, console, *this));

    console.ChangeScore(0, Score, Points);

    Update();

}

void Game::Death() {
    audio.StopAll();

    if (Lives > 0) {
        Lives--;
        console.RenderHearts(Lives);
        console.RenderDeath(audio, PlayerX, PlayerY, PlDir);
        canPress = false;

        for (Enemy& en : Enemies) {
            string El = ChMap[en.PosY][en.PosX];
            EMap[en.PosY][en.PosX] = " ";
            console.RenderPastPlace(El, en.PosX, en.PosY);
        }
        Enemies.clear();

        string El = ChMap[PlayerY][PlayerX];
        EMap[PlayerY][PlayerX] = " ";
        console.RenderPastPlace(El, PlayerX, PlayerY);

        PlayerX = 9;
        PlayerY = 11;
        PlDir = Dir::Right;
        console.RenderPlayer(PlayerX, PlayerY, PlayerX, PlayerY, PlDir);

        Enemies.push_back(Enemy(EMap, 9, 9, Dir::Up, audio, console, *this));
        Enemies.push_back(Enemy(EMap, 8, 9, Dir::Right, audio, console, *this));
        Enemies.push_back(Enemy(EMap, 10, 9, Dir::Left, audio, console, *this));

        audio.PlayAudioPhone("AP_ghostN");
        canPress = true;
    }
    else {
        console.RenderDeath(audio, PlayerX, PlayerY, PlDir);
        Start4();
    }
}

void Game::Start4() {//Конец игры

    Playing = false;

    Enemies.clear();

    console.RenderP(console.P_End);

    console.RenderEndScore(Score);
    Score = 0;

    SPress = false;

    console.RenderT(console.T_press_Small, 2, 20, YELLOW);
    this_thread::sleep_for(chrono::milliseconds(200));
    console.RenderT(console.T_press_Small, 2, 20, RESET);
    this_thread::sleep_for(chrono::milliseconds(200));

    while (!SPress) {//Мигание надписи о нажатии любой кнопки
        console.RenderT(console.T_press_Small, 2, 20, YELLOW);
        if (SPress) {
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(200));
        console.RenderT(console.T_press_Small, 2, 20, RESET);
        if (SPress) {
            break;
        }
        this_thread::sleep_for(chrono::milliseconds(200));
    }
}

void Game::InputThread() {//Цикл для считывания нажатия клафишь
    if (GetAsyncKeyState(VK_ESCAPE) & 0x8000) {
        exit(0);
    }
    else if (!canPress) {
        //ну тут ничего
    }
    else if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000)) {
        if (ChMap[PlayerY][PlayerX - 1] != "X") {
            PlDir = Dir::Left;
        }
    }
    else if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000)) {
        if (ChMap[PlayerY][PlayerX + 1] != "X") {
            PlDir = Dir::Right;
        }
    }
    else if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000)) {
        if (ChMap[PlayerY - 1][PlayerX] != "X") {
            PlDir = Dir::Up;
        }
    }
    else if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000)) {
        if (ChMap[PlayerY + 1][PlayerX] != "X") {
            PlDir = Dir::Down;
        }
    }

    if (_kbhit()) {
        int unknownKey = _getch();
        SPress = true;
    }
}