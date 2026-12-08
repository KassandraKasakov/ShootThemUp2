#include "projectile.h"
#include <cmath>
#include <algorithm>

Projectile::Projectile(int newDX, int newDY, SDL_FRect entity)
{
	dx = newDX;
	dy = newDY;
	SetSize(5.0, 5.0f);
	SetSpeed(360.0f);
	SetPos((entity.x + entity.w / 2) - 2.5f, (entity.y + entity.w / 2) - 2.5f);
}

/*===========================================================================================*/

void Projectile::SetTeam(bool ally)
{
	isAlly = ally;
}

/*===========================================================================================*/

void Projectile::Move(const float dt, SDL_FRect player)
{
	SDL_FRect projectile = GetForm();

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		projectile.x += dx / length * GetSpeed() * dt;
		projectile.y += dy / length * GetSpeed() * dt;
	}
	// Clamp the player in the bounding box
	projectile.x = std::clamp(projectile.x, -projectile.w, 1000 + projectile.w);
	projectile.y = std::clamp(projectile.y, -projectile.h, 700 + projectile.h);

	SetPos(projectile.x, projectile.y);
}

bool Projectile::IsOutsideMap()
{
	SDL_FRect projectile = GetForm();

	if (projectile.x == -projectile.w or
		projectile.x == 1000 + projectile.w or
		projectile.y == -projectile.h or
		projectile.y == 700 + projectile.h)
	{
		return true;
	}
	return false;
}
