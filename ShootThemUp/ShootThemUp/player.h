#pragma once
#include "entity.h"

class Player : public Entity
{
private:
	const float speed = 240.0f;
public:
	Player();

	const float GetSpeed();

	void Move(const float dt) override;
};

