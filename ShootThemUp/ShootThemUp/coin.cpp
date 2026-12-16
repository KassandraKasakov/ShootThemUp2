#include "coin.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Coin::Coin(float newDX, float newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	int row = SDL_rand(6);

	SetTeam(false);
	SetCoin(true);
	SetSize(35.0f, 35.0f);
	SetSpeed(480.0f);

	SetPos(entity.x -35, entity.y + 200 + (row * 50));
}

void Coin::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	SDL_FRect coin = GetForm();

	// Calculate the new position
	coin.x -= GetSpeed() * dt;

	coin.x -= SPEED * dt;

	// Lose speed to make a boomerang effect
	SetSpeed(GetSpeed() - 2.5f);

	// Clamp the crawler in the bounding box
	coin.x = std::clamp(coin.x, -coin.w, 1249.0f);

	SetPos(coin.x, coin.y);
}

bool Coin::IsOutsideMap()
{
	SDL_FRect projectile = GetForm();

	if (projectile.x == 1249)
	{
		return true;
	}
	return false;
}

bool Coin::Contact(std::vector<Enemy*>& enemies, Player& player)
{
	SDL_FRect projectile = GetForm();
	SDL_FRect playerRect = player.GetForm();
	if (SDL_HasRectIntersectionFloat(&projectile, &playerRect))
	{
		if (player.LoseHealth())
		{
			player.SetSize(0.0f, 0.0f);
		}
		return true;
	}
	return false;
}