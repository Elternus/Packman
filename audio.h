#ifndef AUDIO_H
#define AUDIO_H

#include <map>
#include <string>

class Audio
{
public:
    Audio();
    ~Audio();

    bool load(const std::string& key, const std::string& filePath);
    void StopAudio(const std::string& key);
    void StopAll();
    void PlayAudioMomently(std::string key);
    void PlayAudioPhone(std::string key);

private:

    std::map<std::string, std::string> soundMap;

    void sendMCI(const std::string& command);
    void play(const std::string& key, bool loop = false);
};

#endif
