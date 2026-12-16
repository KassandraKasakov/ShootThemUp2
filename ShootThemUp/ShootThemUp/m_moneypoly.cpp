#include "m_moneypoly.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Mr_Moneypoly::Mr_Moneypoly()
{
	SetType("Moneypoly");
	SetSize(300.0f, 500.0f);
	SetPos(static_cast<float>(WINDOW_WIDTH), MAX_PLAYER_Y - 500);
	SetSpeed(10.0f);
	SetHealth(Health_Start);
	SetKillScore(250);
}

void Mr_Moneypoly::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	// Chose what movements to use, and verify if it can change phase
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
	if (GetHealth() == Health_atPhase2)
	{
		SDL_FRect moneypoly = GetForm();
		isPhase2 = true;
		SetSize(33.0f, 75.0f);
		SetPos(moneypoly.x + 125, MAX_PLAYER_Y - 100);
		SetSpeed(180.0f);
		SetHealth(Health_atPhase2 - 1);
	}
}

bool Mr_Moneypoly::GetPhase2()
{
	return isPhase2;
}

void Mr_Moneypoly::MovePhase1(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	SDL_FRect moneypoly = GetForm();

	// Engagement
	if (!isEngaged)
	{
		moneypoly.x -= GetSpeed() * dt;
		moneypoly.x -= SPEED * dt;
		if (moneypoly.x == WINDOW_WIDTH - 301.0f)
		{
			isEngaged = true;
		}
	}
	// Clamp Mr Moneypoly in the bounding box
	moneypoly.x = std::clamp(moneypoly.x, WINDOW_WIDTH - 301.0f, (float)WINDOW_WIDTH);
	SetPos(moneypoly.x, moneypoly.y);

	// Shoot timer system
	shootTimer += dt;
	// The delay between shots is quicker the less Mr Moneypoly has health
	if (shootTimer > 3.0f - ((Health_Start - GetHealth()) * 0.02f))
	{
		shootTimer = 0.0f;
		shoot = true;
	}
}

void Mr_Moneypoly::MovePhase2(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	if (waitingAttack == 0)
	{
		SDL_FRect moneypoly = GetForm();

		// The speed is higher the less Mr Moneypoly has health
		SetSpeed(180.0f + ((Health_atPhase2 - 1 - GetHealth()) * 0.5f));

		// Calculate the new position
		const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
		if (length > 0.0f) {
			moneypoly.x += dx / length * GetSpeed() * dt;
			moneypoly.y += (dy / length * GetSpeed() * dt) / 1.25f;
		}
		// Clamp Mr Moneypoly in the bounding box
		moneypoly.x = std::clamp(moneypoly.x, 0.0f, WINDOW_WIDTH - moneypoly.w);
		moneypoly.y = std::clamp(moneypoly.y, MIN_PLAYER_Y - moneypoly.h, MAX_PLAYER_Y - moneypoly.h);

		SetPos(moneypoly.x, moneypoly.y);
	}
}

void Mr_Moneypoly::SetDxDy(float newDx, float newDy)
{
	dx = newDx;
	dy = newDy;
}

bool Mr_Moneypoly::DelayGestion()
{
	if (delay == 32)
	{
		delay = 0;
		return true;
	}
	delay++;
	return false;
}

void Mr_Moneypoly::Attack(Player& player)
{
	if (isPhase2)
	{
		if (DelayGestion() and waitingAttack == 0)
		{
			SDL_FRect moneypoly = GetForm();
			SDL_FRect playerRect = player.GetForm();

			if (SDL_HasRectIntersectionFloat(&moneypoly, &playerRect))
			{
				player.LoseHealth();
				waitingAttack = 64;
			}
		}
		// Stop delay after an attack (don't move nor attack)
		else
		{
			waitingAttack--;
			if (waitingAttack < 0)
			{
				waitingAttack = 0;
			}
		}
	}
	else
	{
		// Delay gestion for not spamming attacks
		if (DelayGestion())
		{
			SDL_FRect moneypoly = GetForm();
			SDL_FRect playerRect = player.GetForm();

			if (SDL_HasRectIntersectionFloat(&moneypoly, &playerRect))
			{
				player.LoseHealth();
			}
		}
	}
}
