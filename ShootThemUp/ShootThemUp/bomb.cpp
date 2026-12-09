#include "bomb.h"

Bomb::Bomb(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetBomb(true);
	SetSize(25.0f, 25.0f);
	SetSpeed(0.0f);
	SetPos((entity.x + entity.w / 2) - 7.5f, (entity.y + entity.w / 2) - 7.5f);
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

bool Bomb::BombExplode(const float dt, Player& player)
{
	if (DetonatorSystem(dt))
	{
		SDL_FRect bomb = GetForm();

		SDL_FRect explosionZone{
			bomb.x - (2 * bomb.w),
			bomb.y - (0.5 * bomb.h),
			bomb.w * 5,
			bomb.h * 2
		};

		SDL_FRect playerRect = player.GetForm();
		if (SDL_HasRectIntersectionFloat(&explosionZone, &playerRect))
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
