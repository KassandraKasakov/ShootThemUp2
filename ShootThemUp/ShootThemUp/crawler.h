#pragma once
#include "enemy.h"

class Crawler : public Enemy
{
private:
	int dx = 0;
public:
	Crawler();

	void Move(const float dt, const float now, SDL_FRect player) override;
};

