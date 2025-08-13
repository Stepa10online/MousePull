#pragma once
#include "iostream"
using namespace std;


class Level
{
public:
	enum class Level_Data
	{
		Last_Time,
		Best_Time,
		Level_ID,
		Level_name
	};

	Level(int);

	void SetLevel(int, string, float, float);

	void SetData(const Level_Data, string);

private:
	float last_time;
	float best_time;
	int level_id;
	string level_name;
};

