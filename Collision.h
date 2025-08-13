#pragma once
#include<SFML/Graphics.hpp>
using namespace sf;
#include <iostream>
using namespace std;


#include "Point.h"
#include "Bullet.h"

float get_length(float x1,float x2,float y1,float y2)
{
	float kot1 = abs(x2 - x1);
	float kot2 = abs(y2 - y1);

	return sqrt(pow(kot1,2) + pow(kot2,2));
}

class Collision
{
public:

	bool check_point_circle_collision(Point point,float Radius,Vector2f circle_pos)
	{
		if (get_length(point.getPosition().x, circle_pos.x,point.getPosition().y,circle_pos.y) <= Radius)
		{
			return true;
		}
		return false;
	}

	bool get_collision(RectangleShape& a, Bullet& b)
	{
		bool flag = true;

		if (
			(
				a.getPosition().x + a.getSize().x < b.getRectagleShape().getPosition().x ||
				a.getPosition().x > b.getRectagleShape().getPosition().x + b.getRectagleShape().getSize().x
				)
			||
			(
				a.getPosition().y + a.getSize().y < b.getRectagleShape().getPosition().y ||
				a.getPosition().y > b.getRectagleShape().getPosition().y + b.getRectagleShape().getSize().y
				)
			)
		{
			flag = false;
		}

		return flag;
	}

	bool box_collision(RectangleShape& a, Bullet& b)
	{
		if (get_collision(a, b))
		{
			return 1;
			/*a.move({1,1});
			b.move({1,1});*/
		}
		else
		{
			return 0;
		}
	}

	bool point_cirlce_collision(Point points[4], float Radius, Vector2f circle_pos)
	{
		for (int i = 0;i < 4; i++)
		{
			if (check_point_circle_collision(points[i], Radius, circle_pos))
				return true;
		}
		return false;
	}

private:
};