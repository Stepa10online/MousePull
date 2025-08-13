#include "Audio_Sound.h"

Audio_Sound::Audio_Sound(const std::string& path_file_audio)
{
	this->sound_name = "";
	this->sound_buff.loadFromFile(path_file_audio);
}

void Audio_Sound::Set_Sound_Name(const std::string& sound_name)
{
	this->sound_name = sound_name;
}

void Audio_Sound::Set_Sound_Buff(const std::string& path_file_audio)
{
	this->sound_buff.loadFromFile(path_file_audio);
}

std::string Audio_Sound::Get_Sound_Name()
{
	return this->sound_name;
}

sf::SoundBuffer Audio_Sound::Get_Sound_Buff()
{
	return this->sound_buff;
}
