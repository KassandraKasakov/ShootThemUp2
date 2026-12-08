#pragma once
#include "entity.h"

class Player : public Entity
{
private:
	int delay = 0;
public:
	Player();


	void Move(const float dt, const float now, SDL_FRect player) override;
	/// <summary>
	/// Set the shooting direction of the player (Apply it directly to the variables)
	/// </summary>
	/// <param name="dx">The x-direction</param>
	/// <param name="dy">The y-direction</param>
	void Shoot(int& dx, int& dy);

	bool DelayGestion();
};

