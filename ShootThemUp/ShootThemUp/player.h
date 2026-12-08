#pragma once
#include "entity.h"

class Player : public Entity
{
private:
public:
	Player();


	void Move(const float dt, SDL_FRect player) override;
	/// <summary>
	/// Set the shooting direction of the player (Apply it directly to the variables)
	/// </summary>
	/// <param name="dx">The x-direction</param>
	/// <param name="dy">The y-direction</param>
	void Shoot(int& dx, int& dy);
};

