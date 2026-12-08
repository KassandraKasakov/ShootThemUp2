#pragma once
#include "entity.h"

class Projectile : public Entity
{
private:
	int dx = 0;
	int dy = 0;
	bool isAlly = false;
public:
	Projectile(int newDX, int newDY, SDL_FRect entity);

	/// <summary>
	/// Set the team of the projectile
	/// </summary>
	/// <param name="ally">True for player, False for enemy</param>
	void SetTeam(bool ally);

	void Move(const float dt, SDL_FRect player) override;

	bool IsOutsideMap();
};

