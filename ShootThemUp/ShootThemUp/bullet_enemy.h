#pragma once
#include "projectile.h"

class Bullet_enemy : public Projectile
{
public:
	Bullet_enemy(int newDX, int newDY, SDL_FRect entity);

	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player) override;
};

