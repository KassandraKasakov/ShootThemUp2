#include "bullet_player.h"

Bullet_player::Bullet_player(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetTeam(true);
}
