#include "bullet_player.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Bullet_player::Bullet_player(int newDX, int newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetSize(10.0f, 10.0f);
	SetSpeed(360.0f);
	SetPos((entity.w / 2) + entity.x, (entity.h / 2) + entity.y);
}

void Bullet_player::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	SetTeam(true);
	SDL_FRect projectile = GetForm();
	float dx = 0;
	float dy = 0;
	GetDxDy(dx, dy);

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		projectile.x += (dx / length) * GetSpeed() * dt;
		projectile.y += (dy / length) * GetSpeed() * dt;
	}
	// Clamp the player in the bounding box
	projectile.x = std::clamp(projectile.x, -projectile.w, WINDOW_WIDTH + projectile.w);
	projectile.y = std::clamp(projectile.y, -projectile.h, WINDOW_HEIGHT + projectile.h);

	SetPos(projectile.x, projectile.y);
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
					player.Addscore(enemies[i]->GetKillScore());
					enemies.erase(enemies.begin() + i);
				}
				return true;
			}
		}
	}
	return false;
}
