#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include "loader.h"
#include "console.h"

using namespace std;

Loader::Loader(Console& console) : console(console) {}
Loader::~Loader() {}



void Loader::WriteInMap(string line, vector<vector<string>>& CMap) {//Запись карты в таблицу для расчётов логики игры
    CMap.push_back(vector<string>{});

    for (char c : line) {
        CMap.back().push_back(string(1, c));
    }
}

string Loader::makeSpacesTransparent(string str, string toReplace1, string replacement) {//Замена пробелов на кодовые пропуски не заменяющие уже записанные символы

    size_t pos = str.find(toReplace1);
    while (pos != string::npos) {
        str.replace(pos, toReplace1.length(), replacement);
        pos = str.find(toReplace1, pos + replacement.length());
    }

    return str;
}

string Loader::ReadC(const string& filename) {//Считывание символа
    ifstream file(filename);

    if (!file) { 
        console.ErrorLoading();
    }

    string Line;
    string line;
    getline(file, line);
    Line = line;
    file.close();

    return Line;
}

vector<string> Loader::ReadP(const string& filename) {//Считывание фона
    ifstream file(filename);

    if (!file) {
        console.ErrorLoading();
    }

    vector<string> Lines;
    string line;
    while (getline(file, line)) {

        Lines.push_back(line + "\n");
    }
    file.close();

    return Lines;
}

vector<string> Loader::ReadT(const string& filename) {//Считывание рисунка
    ifstream file(filename);

    if (!file) {
        console.ErrorLoading();
    }

    vector<string> Lines;
    string line;
    while (getline(file, line)) {
        Lines.push_back(makeSpacesTransparent(line, " ", "\x1b[C"));
    }
    file.close();

    return Lines;
}

vector<string> Loader::ReadG(const string& filename, vector<vector<string>>& CMap) {//Считывание файла который подйдёт в таблицу для расчётов логики игры
    ifstream file(filename);

    if (!file) {
        console.ErrorLoading();
    }

    vector<string> Lines;
    string line;
    while (getline(file, line)) {
        Lines.push_back(makeSpacesTransparent(line, "X", "\x1b[C"));
        WriteInMap(line, CMap);
    }
    file.close();

    return Lines;
}