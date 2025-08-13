#pragma once
#include "Audio_Sound.h"

#include "iostream"
#include "map"

class SoundLoader
{
public:
    SoundLoader();

	void Add_Sound(const std::string&, const std::string&);

	bool Play_Sound(const std::string&);

private:
    std::map<std::string, sf::SoundBuffer> sound_buffs;
    std::vector<sf::Sound> sounds;
};