#pragma once
#include <SFML/Audio.hpp>


class Audio_Sound
{
public:
	Audio_Sound(const std::string& path_file_audio = "");

	void Set_Sound_Name(const std::string&);
	void Set_Sound_Buff(const std::string&);

	std::string Get_Sound_Name();
	sf::SoundBuffer Get_Sound_Buff();
private:
	std::string sound_name;
	sf::SoundBuffer sound_buff;
};

