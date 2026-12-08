#pragma once
#include "projectile.h"

class Bomb : public Projectile
{
public:
	Bomb(int newDX, int newDY, SDL_FRect entity);
};

