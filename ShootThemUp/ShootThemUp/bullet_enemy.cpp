#include "bullet_enemy.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Bullet_enemy::Bullet_enemy(float newDX, float newDY, SDL_FRect entity) : Projectile(newDX, newDY, entity)
{
	SetTeam(false);
	SetCoin(true);
	SetSize(5.0f, 5.0f);
	SetSpeed(360.0f);
	SetPos((entity.x + entity.w / 2) - 2.5f, (entity.y + entity.w / 2) - 2.5f);
}

void Bullet_enemy::Move(const float dt, const float now, SDL_FRect player, bool& shoot)
{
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
