#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>
#include "enemy.h"
#include "console.h"
#include "game.h"
#include "enums.h"


using namespace std;

Enemy::Enemy(vector<vector<string>>& EMap, int pPosX, int pPosY, Dir pDir, Audio& audio, Console& console, Game& game)
    : game(game), audio(audio), console(console),
    PosX(pPosX), PosY(pPosY), state(EnemyState::Normal),
    targeting(false), direction(pDir),
    gen(random_device{}()), distrib(1, 2)
{
    Timer = 0;
    EMap[PosY][PosX] = "E";
}

Enemy::~Enemy() {}

void Enemy::RenderEnemy(vector<vector<string>>& EMap, vector<vector<string>>& ChMap, int CurX, int CurY) {//Отрисовка и перемещение в таблице
    string El = ChMap[PosY][PosX];

    EMap[PosY][PosX] = " ";

    console.RenderPastPlace(El, PosX, PosY);

    if (EMap[CurY][CurX] == "#") { //Телепортация призрака
        if (CurX == 0) {
            CurX = 17;
            if (EMap[CurY][CurX] == "E") {
                CurX = 2;
            }
        }
        else {
            CurX = 1;
            if (EMap[CurY][CurX] == "E") {
                CurX = 16;
            }
        }
    }

    EMap[CurY][CurX] = "E";

    console.RenderS(CurX + 5, CurY + 1, console.C_Enemy[state], console.Clr_Enemy[state]);

    PosX = CurX;
    PosY = CurY;

}

void Enemy::KillCheck(vector<vector<string>>& EMap, int& PlayerX, int& PlayerY, int& Score, int& Points) {
    if (PosX == PlayerX && PosY == PlayerY) {//Проверка не касание игрока с призраком

        if (state == EnemyState::Scared) {
            console.ChangeScore(20, Score, Points);
            Timer = 0;
            state = EnemyState::Normal;
            EMap[PosY][PosX] = " ";
            PosX = 9;
            PosY = 9;
            direction = Dir::Up;
            
            audio.PlayAudioMomently("AO_eatG");
        }
        else {
            game.RequestDeath();
        }

    }
}

bool Enemy::TargetCheck(vector<vector<string>>& EMap, int& PlayerX, int& PlayerY) {//Проверка на то видит ли призрак игрока
    if (PosX == PlayerX) {
        int len = abs(PlayerY - PosY);
        int Min = min(PlayerY, PosY);

        for (int i = Min; i <= (Min + len); i++) {
            if (EMap[i][PosX] == "X") {
                return false;
            }

        }

        return true;
    }
    else if (PosY == PlayerY) {
        int len = abs(PlayerX - PosX);
        int Max = min(PlayerX, PosX);

        for (int i = Max; i <= (Max + len); i++) {
            if (EMap[PosY][i] == "X") {
                return false;
            }
        }

        return true;
    }

    return false;
}

void Enemy::MoveEnemy(vector<vector<string>>& EMap, vector<vector<string>>& ChMap,int& PlayerX, int& PlayerY, int& Score, int& Points) {//Расчет логики движения призрака

    if (Timer > 0) {//Изменение времени уязвимости призрака
        Timer -= 1;
    }
    else if (state == EnemyState::Scared) {
        state = EnemyState::Normal;
    }

    int CurX = PosX;
    int CurY = PosY;

    switch (direction) {//Предпологаемое положение призрака
    case Dir::Up:
        CurY--;
        break;
    case Dir::Down:
        CurY++;
        break;
    case Dir::Left:
        CurX--;
        break;
    case Dir::Right:
        CurX++;
        break;
    }

    string El = EMap[CurY][CurX];

    if (El == "X" || El == "E") {//А вдруг там стена
        //Ничего
    }
    else {
        RenderEnemy(EMap, ChMap, CurX, CurY);
    }

    KillCheck(EMap, PlayerX, PlayerY, Score, Points);
    targeting = TargetCheck(EMap, PlayerX, PlayerY);

    if (targeting && state == EnemyState::Normal) {//движение призрака при приследовании игрока

        if (PosY == PlayerY) {
            if (PosX > PlayerX) {
                direction = Dir::Left;
            }
            else {
                direction = Dir::Right;
            }
        }
        else {
            if (PosY > PlayerY) {
                direction = Dir::Up;
            }
            else {
                direction = Dir::Down;
            }
        }
    }
    else {//Движение призрака при обычном поведении

        CurX = PosX;
        CurY = PosY;

        bool rd = Get1t1();//Рандом необходимости поворота
        bool rl = Get1t1();//Рандом поворота на лево право

        bool fWall = false;//Есть ли впереди стена?

        switch (direction) {//Проверка наличия стены впереди
        case Dir::Up:
        case Dir::Down:
            if (EMap[PosY][PosX + 1] != "X" || EMap[PosY][PosX - 1] != "X") {

                if (direction == Dir::Up) {
                    if (EMap[PosY - 1][PosX] == "X") {
                        fWall = true;
                    }
                }
                else {
                    if (EMap[PosY + 1][PosX] == "X") {
                        fWall = true;
                    }
                }

                if (rd || fWall) {
                    if (rl && EMap[PosY][PosX + 1] != "X") {
                        direction = Dir::Right;
                    }
                    else {
                        direction = Dir::Left;
                    }
                }
            }
            break;
        case Dir::Left:
        case Dir::Right:
            if (EMap[PosY + 1][PosX] != "X" || EMap[PosY - 1][PosX] != "X") {

                if (direction == Dir::Left) {
                    if (EMap[PosY][PosX - 1] == "X") {
                        fWall = true;
                    }
                }
                else {
                    if (EMap[PosY][PosX + 1] == "X") {
                        fWall = true;
                    }
                }

                if (rd || fWall) {
                    if (rl && EMap[PosY - 1][PosX] != "X") {
                        direction = Dir::Up;
                    }
                    else {
                        direction = Dir::Down;
                    }
                }
            }
            break;
        }

        switch (direction)//Предпологаемое положение призрака в следующем ходе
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

        string El = EMap[CurY][CurX];

        if (El == "X" || El == "E") {//Проверка наличия впереди стены
            switch (direction) {
            case Dir::Up:
                direction = Dir::Down;
                break;
            case Dir::Down:
                direction = Dir::Up;
                break;
            case Dir::Left:
                direction = Dir::Right;
                break;
            case Dir::Right:
                direction = Dir::Left;
                break;
            }
        }

    }


}



bool Enemy::Get1t1() {
    return distrib(gen) == 1;
}