#pragma once
#include "projectile.h"

class Bullet_player : public Projectile
{
public:
	Bullet_player(int newDX, int newDY, SDL_FRect entity);

	/// <summary>
	/// Get if the bullet is in contact with an entity.
	/// </summary>
	/// <param name="enemies">The vector of enemies</param>
	/// <param name="player">The player</param>
	/// <returns>True if an enemy has been removed</returns>
	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player) override;
};

