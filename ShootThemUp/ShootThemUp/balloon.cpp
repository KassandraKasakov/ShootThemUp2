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
	SetKillScore(10);

	// Random bomb generator
	bombsWaiting = SDL_rand(6) + 1;
	bombTimer_max = SDL_randf() * 1.0f + 1.5f;

}

void Balloon::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	SDL_FRect balloon = GetForm();

	// X-axis movement
	balloon.x = 520 * sin(0.0000000005f * now + current) + 530;

	// Engagement
	if (!isEngaged)
	{
		balloon.y += GetSpeed() * (10 * dt);
		if (balloon.y > 10.0f)
		{
			isEngaged = true;
		}
	}
	// Bomb timer, and droping bomb
	else
	{
		bombTimer += dt;
		if (bombTimer > bombTimer_max)
		{
			if (bombsWaiting > 0)
			{
				bombsWaiting--;
				bombTimer = 0.0f;
				shoot = true;
			}
		}

		// Leaving the screen after droping all bombs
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
