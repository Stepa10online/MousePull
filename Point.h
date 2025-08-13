#pragma once
#include<SFML/Graphics.hpp>
#include "Game Data.h"
using namespace sf;

class Point
{
public:
	Point(float x = 0, float y = 0, float size_w = 5, float size_h = 5, Color color = Color::Magenta);

	void setPosition(float, float);

	Vector2f getPosition();

	void Draw(RenderWindow& window);

private:
	float pos_x;
	float pos_y;
	float size_w;
	float size_h;
	Color color;
};
