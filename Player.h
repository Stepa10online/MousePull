#pragma once
#include <SFML/Graphics.hpp>

#include "Game Data.h"

class Player
{
public:
	Player();

	void Update_Player();

	void Draw_Player(sf::RenderWindow& window);

private:
	float pos_x;
	float pos_y;
	float size_w;
	float size_h;

};

