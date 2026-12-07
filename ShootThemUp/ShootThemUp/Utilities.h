#pragma once

struct Position
{
	int x = 0;
	int y = 0;
	
	Position operator+(const Position& v);
	Position& operator=(const Position& v);
	bool operator==(const Position& v) const;
	bool operator!=(const Position& v) const;

};