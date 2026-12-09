#include "projectile.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>
#include <SDL3/SDL_rect.h>

Projectile::Projectile(int newDX, int newDY, SDL_FRect entity)
{
	dx = newDX;
	dy = newDY;
}

/*===========================================================================================*/

void Projectile::SetTeam(bool ally)
{
	isAlly = ally;
}

void Projectile::SetBomb(bool bomb)
{
	isBomb = bomb;
}

bool Projectile::GetBomb()
{
	return isBomb;
}

/*===========================================================================================*/

void Projectile::Move(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	if (isBomb)
	{
		MoveBomb(dt, now, player);
	}
	else
	{
		MoveBullet(dt, now, player);
	}
}

void Projectile::MoveBullet(const float dt, const float now, SDL_FRect player)
{
	SDL_FRect projectile = GetForm();

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		projectile.x += dx / length * GetSpeed() * dt;
		projectile.y += dy / length * GetSpeed() * dt;
	}
	// Clamp the player in the bounding box
	projectile.x = std::clamp(projectile.x, -projectile.w, WINDOW_WIDTH + projectile.w);
	projectile.y = std::clamp(projectile.y, -projectile.h, WINDOW_HEIGHT + projectile.h);

	SetPos(projectile.x, projectile.y);
}

void Projectile::MoveBomb(const float dt, const float now, SDL_FRect player)
{
	SDL_FRect projectile = GetForm();

	if (isFalling)
	{
		// Calculate the new position
		projectile.y += GetSpeed() * dt;

		// Clamp the player in the bounding box
		projectile.y = std::clamp(projectile.y, 0.0f, player.y + player.h - projectile.h);

		if (projectile.y == player.y + player.h)
		{
			isFalling = false;
		}

		SetPos(projectile.x, projectile.y);
		SetSpeed(GetSpeed() + 7.0f);
	}
}

/*===========================================================================================*/

bool Projectile::BombExplode(const float dt, Player& player)
{
	return false;
}

/*===========================================================================================*/

bool Projectile::IsOutsideMap()
{
	SDL_FRect projectile = GetForm();

	if (projectile.x == -projectile.w or
		projectile.x == WINDOW_WIDTH + projectile.w or
		projectile.y == -projectile.h or
		projectile.y == WINDOW_HEIGHT + projectile.h)
	{
		return true;
	}
	return false;
}

/*===========================================================================================*/

bool Projectile::Contact(std::vector<Enemy*>& enemies)
{
	if (enemies.size() != 0 and !isBomb)
	{
		SDL_FRect projectile = GetForm();
		for (int i = 0;i < enemies.size();++i)
		{
			SDL_FRect currentEnemy = enemies[i]->GetForm();
			if (SDL_HasRectIntersectionFloat(&projectile, &currentEnemy))
			{
				if (enemies[i]->LoseHealth())
				{
					enemies.erase(enemies.begin() + i);
				}
				return true;
			}
		}
	}
	return false;
}
