#include "projectile.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>
#include <SDL3/SDL_rect.h>

Projectile::Projectile(float newDX, float newDY, SDL_FRect entity)
{
	dx = newDX;
	dy = newDY;
}

void Projectile::GetDxDy(float& pDx, float& pDy)
{
	pDx = dx;
	pDy = dy;
}

/*===========================================================================================*/

void Projectile::SetTeam(bool ally)
{
	isAlly = ally;
}

bool Projectile::GetTeam()
{
	return isAlly;
}

void Projectile::SetBomb(bool bomb)
{
	isBomb = bomb;
}

bool Projectile::GetBomb()
{
	return isBomb;
}

void Projectile::SetFall(bool fall)
{
	isFalling = fall;
}

bool Projectile::GetFall()
{
	return isFalling;
}

void Projectile::SetCoin(bool coin)
{
	isCoin = coin;
}

bool Projectile::GetCoin()
{
	return isCoin;
}

/*===========================================================================================*/

bool Projectile::BombExplode(const float dt, Player& player, SDL_FRect& explosionZone)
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

bool Projectile::Contact(std::vector<Enemy*>& enemies, Player& player)
{
	return false;
}
