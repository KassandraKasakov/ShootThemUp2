#include "bomb.h"

Bomb::Bomb(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetBomb(true);
}
