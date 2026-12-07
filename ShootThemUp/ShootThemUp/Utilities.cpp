#include "utilities.h"

Position Position::operator+(const Position& v)
{
	return Position{ x + v.x,y + v.y };
}

Position& Position::operator=(const Position& v)
{
	x = v.x;
	y = v.y;
	return *this;
}

bool Position::operator==(const Position& v) const
{
	return this->x == v.x && y == v.y;
}

bool Position::operator!=(const Position& v) const
{
	return !(*this == v);
}
