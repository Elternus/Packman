#ifndef CONSOLE_H
#define CONSOLE_H

#include "enums.h"
#include <map>
#include <vector>
#include <string>
#include "audio.h"

#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define ORANGE  "\033[38;2;255;165;0m"
#define PEACH "\033[38;2;255;229;180m"
#define GRAY "\033[38;2;128;128;128m"

extern bool ERROR_LOADING;

class Console
{
public:
    Console();
    ~Console();

    std::vector<std::string> P_End;
    std::vector<std::string> P_Load;
    std::vector<std::string> P_Menu;
    std::vector<std::string> P_Map;

    std::vector<std::string> T_esc;
    std::vector<std::string> T_lives;
    std::vector<std::string> T_heart_Phone;
    std::vector<std::string> T_heart_N;
    std::vector<std::string> T_heart_B;
    std::vector<std::string> T_packman;
    std::vector<std::string> T_press;
    std::vector<std::string> T_score;
    std::vector<std::string> T_score_Big;
    std::vector<std::string> T_points_Out;
    std::vector<std::string> T_gameover;
    std::vector<std::string> T_press_Small;
    std::vector<std::vector<std::string>> T_numbers = {};

    std::map<Dir, std::string> C_player = { {Dir::Up, "^"}, {Dir::Down, "v"}, {Dir::Left, "<"}, {Dir::Right, ">"} };
    std::map<EnemyState, std::string> C_Enemy = { {EnemyState::Normal, "☺"}, {EnemyState::Scared, "☻"} };
    std::map<PointType, std::string> C_Point = { {PointType::Normal, "•"}, {PointType::Buff, "○"} };
    std::vector<std::string> C_Die = { "=","*","-","•"," " };
    std::map<EnemyState, std::string> Clr_Enemy = { {EnemyState::Normal, RED}, {EnemyState::Scared, BLUE} };
    
    void RenderP(std::vector<std::string> Phone);
    void RenderT(std::vector<std::string> Text, int startX, int startY, std::string color = RESET);
    void RenderN(std::vector<std::string> Text, int startX, int startY, std::string color = RESET);
    void RenderS(int X, int Y, std::string string, std::string color);
    void RenderPastPlace(std::string El, int X, int Y);
    void ChangeScore(int score, int& Score, int& Points);
    void RenderPlayer(int CurX, int CurY, int& PlayerX, int& PlayerY, Dir& PlDir);
    void RenderEndScore(int& Score);
    void RenderHearts(int& Lives);
    void RenderDeath(Audio& audio, int& PlayerX, int& PlayerY, Dir& PlDir);

    void SetCursorePos(int x, int y);
    void setCursorVisibility(bool visible);
    void SetConsoleSize(int width, int height);
    void ClearConsole();

    void ErrorLoading();

private:

};

#endif
