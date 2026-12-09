#pragma once
#include "entity.h"
#include <string>

class Enemy : public Entity
{
private:
	std::string enemyType = "none";
public:
	void SetType(std::string newType);
	std::string GetType();

	virtual bool IsOutsideMap();
};

