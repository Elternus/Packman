#ifndef GAME_H
#define GAME_H

#include <atomic>
#include <map>
#include <vector>
#include <string>

#include "audio.h"
#include "console.h"
#include "loader.h"
#include "enums.h"
#include "enemy.h"   

class Game
{
public:
    Game(Audio& audio, Console& console, Loader& loader);
    ~Game();

    int EatTime = 30;
    std::atomic<bool> Playing{ true };

    Audio& audio;
    Console& console;
    Loader& loader;
    std::vector<Enemy> Enemies;

    void UpdateM();
    void Update();
    void Start1();
    void Start2();
    void Start3(bool firsTry);
    void Start4();
    void Death();
    void InputThread();
    void RequestDeath() { deathPending = true; }

private:
    std::atomic<bool> canPress{ false };
    std::atomic<bool> SPress{ false };
    bool deathPending = false;
    int Score = 0;
    int Lives = 0;
    int Points = 0;
    int TotalPoints = 192;

    int PlayerX = 9;
    int PlayerY = 11;
    Dir PlDir = Dir::Right;

    bool GhostsScared = false;
    int GhostsScaredTime = 0;
    int LastEatTime = 0;

    std::vector<std::vector<std::string>> CMap;
    std::vector<std::vector<std::string>> ChMap;
    std::vector<std::vector<std::string>> EMap;
    std::vector<std::string> G_points;

    void EatCherry();
    int TpPlayer();
    void PlayerMove();
};

#endif