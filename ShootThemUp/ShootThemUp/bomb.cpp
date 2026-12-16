#include "bomb.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Bomb::Bomb(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetBomb(true);
	SetSize(25.0f, 25.0f);
	SetSpeed(0.0f);
	SetPos((entity.x + entity.w / 2) - 12.5f, entity.y + entity.w + 30.0f);
}

void Bomb::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	SDL_FRect projectile = GetForm();

	if (GetFall())
	{
		// Calculate the new position
		projectile.y += GetSpeed() * dt;
		projectile.x += SPEED * dt;

		// Clamp the player in the bounding box
		projectile.y = std::clamp(projectile.y, 0.0f, player.y + player.h - projectile.h);

		if (projectile.y == player.y + player.h - projectile.h)
		{
			SetFall(false);
		}

		SetSpeed(GetSpeed() + 7.0f);
	}

	projectile.x -= SPEED * dt;
	SetPos(projectile.x, projectile.y);
}

bool Bomb::DetonatorSystem(const float dt)
{
	detonator -= dt;

	if (detonator < 0)
	{
		return true;
	}
	return false;
}

bool Bomb::BombExplode(const float dt, Player& player, SDL_FRect& explosionZone)
{
	if (DetonatorSystem(dt))
	{
		// Get the explosion zone
		SDL_FRect bomb = GetForm();

		SDL_FRect explosion{
			bomb.x - (2 * bomb.w),
			bomb.y - bomb.h,
			bomb.w * 5,
			bomb.h * 3
		};

		explosionZone = explosion;

		// The player lose health if in the explosion zone
		SDL_FRect playerRect = player.GetForm();
		if (SDL_HasRectIntersectionFloat(&explosion, &playerRect))
		{
			if (player.LoseHealth())
			{
				player.SetSize(0.0f, 0.0f);
			}
		}
		return true;
	}
	return false;
}
