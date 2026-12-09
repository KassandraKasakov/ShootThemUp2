#include "bullet_enemy.h"

Bullet_enemy::Bullet_enemy(float newDX, float newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetTeam(false);
	SetSize(5.0f, 5.0f);
	SetSpeed(360.0f);
	SetPos((entity.x + entity.w / 2) - 2.5f, (entity.y + entity.w / 2) - 2.5f);
}

bool Bullet_enemy::Contact(std::vector<Enemy*>& enemies, Player& player)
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
