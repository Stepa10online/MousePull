#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
#include <iostream>
using namespace std;

class Bullet
{
public:
	Bullet(Vector2f, Vector2f);
	inline RectangleShape& getRectagleShape();
private:
	RectangleShape rect;
	float timer;
};

inline Bullet::Bullet(Vector2f size = { 10,10 }, Vector2f pos = { 0,0 })
{
	rect.setFillColor(Color::Black);
	rect.setPosition(pos);
	rect.setSize(size);
	timer = 0;
}
inline RectangleShape& Bullet::getRectagleShape()
{
	return rect;
}