#pragma once
#include "projectile.h"

class Bomb : public Projectile
{
private:
	float detonator = 5.0f;
public:
	Bomb(int newDX, int newDY, SDL_FRect entity);

	/// <summary>
	/// Call the proper function if it is a bomb or a bullet
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	/// <summary>
	/// Change the detonator time
	/// </summary>
	/// <returns>True if the detonator time is up, false otherwise</returns>
	bool DetonatorSystem(const float dt);

	/// <summary>
	/// Change the detonator time, and explode if this time is up. Checks also if the player is in the explosion range and damage it
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="player">The player</param>
	/// <returns>True if the bomb exploded, false otherwise</returns>
	virtual bool BombExplode(const float dt, Player& player, SDL_FRect& explosionZone) override;
};

