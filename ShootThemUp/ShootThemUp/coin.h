#pragma once
#include "projectile.h"

class Coin : public Projectile
{
public:
	Coin(float newDX, float newDY, SDL_FRect entity);

	/// <summary>
	/// Call the proper function if it is a bomb or a bullet
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	virtual bool IsOutsideMap() override;

	/// <summary>
	/// Deal damage to the player when in contact
	/// </summary>
	/// <returns>True if the contact has been made, false otherwise</returns>
	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player) override;
};

