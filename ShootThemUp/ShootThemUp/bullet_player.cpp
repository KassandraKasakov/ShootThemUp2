#include "bullet_player.h"

Bullet_player::Bullet_player(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetSize(5.0f, 5.0f);
	SetSpeed(360.0f);
	SetPos((entity.w / 2) + entity.x, (entity.h / 2) + entity.y);
}

bool Bullet_player::Contact(std::vector<Enemy*>& enemies, Player& player)
{
	if (enemies.size() != 0)
	{
		SDL_FRect projectile = GetForm();
		for (int i = 0;i < enemies.size();++i)
		{
			SDL_FRect currentEnemy = enemies[i]->GetForm();
			if (SDL_HasRectIntersectionFloat(&projectile, &currentEnemy))
			{
				if (enemies[i]->LoseHealth())
				{
					enemies.erase(enemies.begin() + i);
				}
				return true;
			}
		}
	}
	return false;
}
