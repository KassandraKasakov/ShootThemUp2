#include "enemy.h"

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
