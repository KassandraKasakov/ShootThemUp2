#pragma once
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>

class Entity
{
private:
	SDL_FRect form = { 0, 0, 0, 0 };
	SDL_Texture* texture = NULL;
	int health = 1;
	float speed = 1.0f;

	float time = 0.0f;
public:
	/// <returns> the SDL_FRect of the entity</returns>
	SDL_FRect GetForm();

	void SetHealth(int newHealth);
	int GetHealth();

	/// <summary>
	/// Lose 1 health
	/// </summary>
	/// <returns>True if resulting health equals 0, false otherwise</returns>
	bool LoseHealth();

	void SetSize(float width, float height);
	void GetSize(float* width, float* height);

	void SetPos(float x, float y);
	void GetPos(float* x, float* y);

	void SetSpeed(float newSpeed);
	float GetSpeed();

	void SetTime(float newTime);
	float GetTime();

	void SetTexture(SDL_Texture* newTexture);
	SDL_Texture* GetTexture();

	virtual void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) = 0;
};

