#pragma once
#include <SDL3/SDL.h>

class Decors
{
protected :
	SDL_FRect rect = { 0, 0, 0, 0 };
	SDL_Texture* texture;

public :
	virtual void Move(float secondes);
	virtual SDL_Texture* GetTexture();
	virtual void SetTexture(SDL_Texture* new_texture);

	virtual SDL_FRect* GetRect();
	virtual void SetRect(SDL_FRect new_rect);
};

class Moving_Decors : public Decors
{
	float factor = 0;
public :
	int GetFactor();
	void SetFactor(int value);
	/// <summary>
	/// Move the decor to the left, always, because it's a shoot them up
	/// </summary>
	/// <param name="secondes"></param>
	virtual void Move(float secondes) override;
};

class Static_Decors : public Decors
{

};