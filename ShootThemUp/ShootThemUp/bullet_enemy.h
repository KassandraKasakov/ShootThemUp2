#pragma once
#include "projectile.h"

class Bullet_enemy : public Projectile
{
public:
	Bullet_enemy(float newDX, float newDY, SDL_FRect entity);

	/// <summary>
	/// Call the proper function if it is a bomb or a bullet
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot) override;

	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player) override;
};

