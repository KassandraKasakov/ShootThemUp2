#include "bullet_player.h"

Bullet_player::Bullet_player(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetTeam(true);
	SetSize(5.0f, 5.0f);
	SetSpeed(360.0f);
	SetPos((entity.x + entity.w / 2) - 2.5f, (entity.y + entity.w / 2) - 2.5f);
}
