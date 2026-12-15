#include "m_moneypoly.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Mr_Moneypoly::Mr_Moneypoly()
{
	SetType("Moneypoly");
	SetSize(370.0f, 500.0f);
	SetPos(static_cast<float>(WINDOW_WIDTH), MAX_PLAYER_Y - 500);
	SetSpeed(10.0f);
	SetHealth(151);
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
	if (GetHealth() == 51)
	{
		SDL_FRect moneypoly = GetForm();
		isPhase2 = true;
		SetSize(33.0f, 75.0f);
		SetPos(moneypoly.x + 125, MAX_PLAYER_Y - 100);
		SetSpeed(180.0f);
		SetHealth(50);

		/*
		SDL_Texture *texture = LoadTexture(renderer, "boss.png");
		if (!texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return false;
		};
		SetTexture(texture);*/
	}
}

void Mr_Moneypoly::MovePhase1(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	SDL_FRect moneypoly = GetForm();
	if (!isEngaged)
	{
		moneypoly.x -= GetSpeed() * dt;
		moneypoly.x -= SPEED * dt;
		if (moneypoly.x == WINDOW_WIDTH - 301.0f)
		{
			isEngaged = true;
		}
	}
	moneypoly.x = std::clamp(moneypoly.x, WINDOW_WIDTH - 301.0f, (float)WINDOW_WIDTH);
	SetPos(moneypoly.x, moneypoly.y);

	// Shoot timer system
	shootTimer += dt;
	if (shootTimer > 3.0f - ((151 - GetHealth()) * 0.02f))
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

		SetSpeed(180.0f + ((50 - GetHealth()) * 0.5f));

		// Calculate the new position
		const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
		if (length > 0.0f) {
			moneypoly.x += dx / length * GetSpeed() * dt;
			moneypoly.y += (dy / length * GetSpeed() * dt) / 1.25f;
		}
		// Clamp the player in the bounding box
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
