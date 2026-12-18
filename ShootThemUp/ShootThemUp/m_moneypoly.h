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

	int Health_Start = 4;
	int Health_atPhase2 = 2;

	int texture_frame = 0;
	SDL_Texture* textures_phase2[3] = { nullptr, nullptr, nullptr };

public:
	Mr_Moneypoly();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	/// <summary>
	/// Verify if Mr Moneypoly can change phase, then change all data in order to setup phase 2
	/// </summary>
	void ChangePhase();

	/// <returns>True when in phase 2, false otherwise</returns>
	bool GetPhase2();


	void MovePhase1(const float dt, const float now, SDL_FRect player, bool& shoot);
	void MovePhase2(const float dt, const float now, SDL_FRect player, bool& shoot);

	/// <summary>
	/// Set the direction of Mr Moneypoly in order to move near the player
	/// </summary>
	/// <param name="newDx">The new x-axis direction</param>
	/// <param name="newDy">The new y-axis direction</param>
	virtual void SetDxDy(float newDx, float newDy) override;

	/// <returns>True when Mr Moneypoly can attack, false otherwise</returns>
	bool DelayGestion();

	/// <summary>
	/// Deal damage to the player according to the current phase Mr Moneypoly is
	/// </summary>
	virtual void Attack(Player& player) override;

	/// <summary>
	/// Set Textures in the SDL_Texture* tab
	/// </summary> 
	void SetTexturesPhase2(SDL_Texture* textures[3]);

	/// <summary>
	/// Change the texture according to the current phase Mr Moneypoly is
	/// </summary>
	void NextTextureFrame();
};

