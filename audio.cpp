#include <windows.h> //для изменения консоли
#include <mmsystem.h> //Для музыки
#include "audio.h"

#pragma comment(lib, "winmm.lib")
using namespace std;

Audio::Audio() {}
Audio::~Audio() {}

void Audio::sendMCI(const string& command) {
    mciSendStringA(command.c_str(), NULL, 0, NULL);
}

bool Audio::load(const string& key, const string& filePath) {// Загрузка звука
    sendMCI("close " + key); // Закрытие старого звука

    //Создание команды воспроизведения
    string command = "open \"" + filePath + "\" alias " + key;
    if (filePath.substr(filePath.find_last_of(".") + 1) == "mp3") {
        command += " type mpegvideo";
    }

    if (mciSendStringA(command.c_str(), NULL, 0, NULL) == 0) {
        soundMap[key] = filePath;
        return true;
    }

    return false;
}

void Audio::play(const string& key, bool loop) {// Воспроизведение звука
    sendMCI("seek " + key + " to start");
    string command = "play " + key;
    if (loop) command += " repeat";
    sendMCI(command);
}

void Audio::StopAudio(const string& key) {// Остановка конкретного звука
    sendMCI("stop " + key);
}

void Audio::StopAll() {// Остановка всех звуков
    for (const auto& pair : soundMap) {
        sendMCI("stop " + pair.first);
    }
}

void Audio::PlayAudioMomently(string key) {//Воспроизведение одного звука
    Audio::play(key);
}

void Audio::PlayAudioPhone(string key) {//Воспроизведение фоновго звука
    Audio::play(key, true);
}
