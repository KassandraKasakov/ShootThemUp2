#include "balloon.h"
#include <cmath>
#include <algorithm>

Balloon::Balloon()
{
	SetType("Balloon");
	SetSize(125.0f, 200.0f);
	SetPos(50, -200);
	SetSpeed(5.0f);
	SetHealth(2);
}

void Balloon::Move(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	moveTimer += dt;
	SDL_FRect balloon = GetForm();

	// Calculate the new position
	if (moveTimer > changeDirectionTimer) {
		moveRight = !moveRight;
		moveTimer = 0.0f;
	}

	if (moveRight) balloon.x += GetSpeed();
	else  balloon.x -= GetSpeed();

	// Engagement system
	if (!isEngaged)
	{
		balloon.y += GetSpeed() * (10 * dt);
		if (balloon.y > 10.0f)
		{
			isEngaged = true;
		}
	}
	else
	{
		bombTimer -= dt;
		if (bombTimer < 0)
		{
			bombsWaiting--;
			bombTimer = 4.5f;
			shoot = true;
		}

		if (bombsWaiting <= 0)
		{
			balloon.y -= GetSpeed() * (10 * dt);
		}
	}
	// Clamp the balloon in the bounding box
	balloon.y = std::clamp(balloon.y, -balloon.h - 1.0f, 15.0f);

	SetPos(balloon.x, balloon.y);
}

bool Balloon::IsOutsideMap()
{
	SDL_FRect balloon = GetForm();

	if (balloon.y == -balloon.h - 1.0f)
	{
		return true;
	}
	return false;
}
