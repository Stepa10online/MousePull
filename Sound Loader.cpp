#include "Sound Loader.h"

SoundLoader::SoundLoader()
{
    this->sound_buffs = {};
    this->sounds = {};
}

void SoundLoader::Add_Sound(const std::string& sound_name, const std::string& path_audio_file)
{
    this->sound_buffs[sound_name].loadFromFile(path_audio_file);
}

bool SoundLoader::Play_Sound(const std::string& sound_name)
{
    if (sounds.size() == 0)
    {
        sounds.push_back(sf::Sound());
        sounds.at(0).setBuffer(sound_buffs[sound_name]);
        sounds.at(0).play();
    }
    else
    {
        int location = -1;
        for (int i = 0; i < sounds.size(); i++)
        {
            if (sounds.at(i).getStatus() != sf::Sound::Playing && location == -1)
            {
                location = i;
                break;
            }
        }

        if (location != -1)
        {
            sounds.at(location).setBuffer(sound_buffs[sound_name]);
            sounds.at(location).play();
        }
        else
        {
            sounds.push_back(sf::Sound());
            sounds.at(sounds.size() - 1).setBuffer(sound_buffs[sound_name]);
            sounds.at(sounds.size() - 1).play();
        }
    }
}
//bool SoundLoader::Play_Sound(const std::string& sound_name)
//{
//    for (auto it_sound_buffs = sound_buffs.begin();
//        it_sound_buffs != sound_buffs.end();
//        ++it_sound_buffs)
//    {
//        std::cout << it_sound_buffs->first << std::endl;
//        if (it_sound_buffs->first == sound_name)
//        {
//            sounds.push_back(sf::Sound(it_sound_buffs->second));
//            sounds[sounds.size() - 1].play();
//            return true;
//        }
//    }
//    return false;
//}