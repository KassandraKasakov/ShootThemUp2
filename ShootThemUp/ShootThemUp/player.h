#pragma once
#include "entity.h"

class Player : public Entity
{
private:
public:
	Player();


	void Move(const float dt) override;
	void Shoot(int& dx, int& dy);
};

