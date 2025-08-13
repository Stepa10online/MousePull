#include "Point.h"

Point::Point(float x, float y, float size_w, float size_h, Color color)
{
	this->pos_x = x;
	this->pos_y = y;
	this->size_w = size_w;
	this->size_h = size_h;
	this->color = color;
}

void Point::setPosition(float x, float y)
{
	this->pos_x = x;
	this->pos_y = y;
}

Vector2f Point::getPosition()
{
	return Vector2f{ this->pos_x,this->pos_y };
}

void Point::Draw(RenderWindow& window)
{
	RectangleShape r_pnt(Vector2f(size_w, size_h));
	r_pnt.setPosition(this->pos_x - this->size_h / 2, this->pos_y - this->size_w / 2);
	r_pnt.setFillColor(this->color);
	window.draw(r_pnt);
}
