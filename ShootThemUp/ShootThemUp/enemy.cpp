#include "enemy.h"
#include <cmath>

void Enemy::SetType(std::string newType)
{
	enemyType = newType;
}

std::string Enemy::GetType()
{
	return enemyType;
}

bool Enemy::IsOutsideMap()
{
	return false;
}

void Enemy::GetRelativeDir(Player player, float& dx, float& dy)
{
	SDL_FRect entity = GetForm();
	SDL_FRect playerRect = player.GetForm();

	float xStep = (playerRect.x + (playerRect.w / 2)) - (entity.x + (entity.w / 2));
	float yStep = (playerRect.y + playerRect.h) - (entity.y + entity.h);

	const float length = std::sqrt(xStep * xStep + yStep * yStep);

	xStep /= length;
	yStep /= length;

	dx = xStep;
	dy = yStep;

}

void Enemy::CrawlerAttack(Player& player)
{
	return;
}

void Enemy::SetDxDy(float newDx, float newDy)
{
	return;
}
