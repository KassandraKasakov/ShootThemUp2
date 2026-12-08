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

	void SetTeam(bool ally);

	void Move(const float dt) override;

	bool IsOutsideMap();
};

