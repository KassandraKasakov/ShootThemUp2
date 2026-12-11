#include "m_moneypoly.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Mr_Moneypoly::Mr_Moneypoly()
{
	SetType("Moneypoly");
	SetSize(300.0f, 500.0f);
	SetPos(WINDOW_WIDTH - 301.0f, MAX_PLAYER_Y - 500);
	SetSpeed(180.0f);
	SetHealth(10);
}

void Mr_Moneypoly::Move(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	if (!isPhase2)
	{
		MovePhase1(dt, now, player, shoot);
	}
	else
	{
		MovePhase2(dt, now, player, shoot);
	}
	ChangePhase();
}

void Mr_Moneypoly::ChangePhase()
{
	if (GetHealth() == 5)
	{
		SDL_FRect moneypoly = GetForm();
		isPhase2 = true;
		SetSize(33.0f, 75.0f);
		SetPos(moneypoly.x + 125, MAX_PLAYER_Y - 100);
		SetHealth(4);
	}
}

void Mr_Moneypoly::MovePhase1(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	return;
}

void Mr_Moneypoly::MovePhase2(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	SDL_FRect moneypoly = GetForm();

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		moneypoly.x += dx / length * GetSpeed() * dt;
		moneypoly.y += dy / length * GetSpeed() * dt;
	}
	// Clamp the player in the bounding box
	moneypoly.x = std::clamp(moneypoly.x, 0.0f, WINDOW_WIDTH - moneypoly.w);
	moneypoly.y = std::clamp(moneypoly.y, MIN_PLAYER_Y - moneypoly.h, MAX_PLAYER_Y - moneypoly.h);

	SetPos(moneypoly.x, moneypoly.y);
}

void Mr_Moneypoly::SetDxDy(float newDx, float newDy)
{
	dx = newDx;
	dy = newDy;
}
