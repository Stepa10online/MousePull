#include "Level.h"

Level::Level(int level_id)
{
	this->level_id = level_id;
	this->level_name = "None";
	this->best_time = 0;
	this->last_time = 0;
}

void Level::SetLevel(int level_id, string level_name, float best_time, float last_time)
{
	this->level_id = level_id;
	this->level_name = level_name;
	this->best_time = best_time;
	this->last_time = last_time;
}

// TODO:
// - when do redactor
//
void Level::SetData(const Level_Data, string)
{
}
