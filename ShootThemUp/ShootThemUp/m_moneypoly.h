#pragma once
#include "enemy.h"

class Mr_Moneypoly : public Enemy
{
private:
	float dx = 0;
	float dy = 0;
	bool isPhase2 = false;
	bool isEngaged = false;
	float shootTimer = 0.0f;
	int delay = 0;
	int waitingAttack = 0;

	int Health_Start = 151;
	int Health_atPhase2 = 51;

public:
	Mr_Moneypoly();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot) override;

	void ChangePhase();

	/// <returns>True when in phase 2, false otherwise</returns>
	bool GetPhase2();


	void MovePhase1(const float dt, const float now, SDL_FRect player, bool& shoot);
	void MovePhase2(const float dt, const float now, SDL_FRect player, bool& shoot);

	virtual void SetDxDy(float newDx, float newDy) override;

	/// <returns>True when Mr Moneypoly can attack, false otherwise</returns>
	bool DelayGestion();

	virtual void Attack(Player& player) override;
};

