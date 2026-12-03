//---------------------------Библиотеки--------------------------//

#include <iostream>//ну без этого никак
#include <windows.h> //для изменения консоли
#include <thread> //для задержки времени
#include <fstream>//для запуска параллельных циклов 
#include <conio.h>

#include "game.h"
#include "audio.h"
#include "console.h"
#include "loader.h"
#include "enemy.h"
#include "enums.h"

using namespace std;

//---------------------------Main--------------------------//

int main() {//Входная функция
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    Console console;
    Audio audio;
    Loader loader(console);
    

    Game game(audio, console, loader);

    //Запуск цикла для считывания клавиш
    thread background_thread([&]() {
        while (true) {
            game.InputThread();
        }
        });
    background_thread.detach();

    //Загрузка
    game.Start1();

    while (true & !ERROR_LOADING) {//Игра

        game.Start2();

        game.Playing = true;
        game.Start3(true);
        while (game.Playing) {
            game.Start3(false);
        }

        audio.StopAll();
    }

    if (ERROR_LOADING) {
        _getch();
    }

    return 0;
}