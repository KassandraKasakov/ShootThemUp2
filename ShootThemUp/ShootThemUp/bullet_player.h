#pragma once
#include "projectile.h"

class Bullet_player : public Projectile
{
public:
	Bullet_player(int newDX, int newDY, SDL_FRect entity);
};

