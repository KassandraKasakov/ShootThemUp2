#pragma once
#include "enemy.h"

class Balloon : public Enemy
{
private:
	float moveTimer = 0.0f;
	float changeDirectionTimer = 2.0f;
	bool moveRight = true;
	bool isEngaged = false;
	int bombsWaiting = 3;
	float bombTimer = 3.0f;
public:
	Balloon();

	void Move(const float dt, const float now, SDL_FRect player) override;
};

