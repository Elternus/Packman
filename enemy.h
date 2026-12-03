#ifndef ENEMY_H
#define ENEMY_H

#include <map>
#include <vector>
#include <string>
#include <random>
#include "enums.h"
#include "audio.h"
#include "console.h"

class Game; // только объявление, game.h здесь НЕ подключаем

class Enemy
{
public:
    Game& game;
    Audio& audio;
    Console& console;

    int PosX;
    int PosY;
    EnemyState state;
    int Timer = 0;

    Enemy(std::vector<std::vector<std::string>>& EMap, int pPosX, int pPosY, Dir pDir, Audio& audio, Console& console, Game& game);
    ~Enemy();

    void RenderEnemy(std::vector<std::vector<std::string>>& EMap, std::vector<std::vector<std::string>>& ChMap, int CurX, int CurY);
    void KillCheck(std::vector<std::vector<std::string>>& EMap, int& PlayerX, int& PlayerY, int& Score, int& Points);
    bool TargetCheck(std::vector<std::vector<std::string>>& EMap, int& PlayerX, int& PlayerY);
    void MoveEnemy(std::vector<std::vector<std::string>>& EMap, std::vector<std::vector<std::string>>& ChMap, int& PlayerX, int& PlayerY, int& Score, int& Points);

private:
    bool targeting;
    Dir direction;

    std::mt19937 gen;
    std::uniform_int_distribution<int> distrib;

    bool Get1t1();
};

#endif