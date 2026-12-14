#pragma once
#include <SDL3/SDL.h>

class Decors
{
protected :
	SDL_FRect rect = { 0, 0, 0, 0 };
	SDL_Texture* texture;
	virtual void Move(float secondes);
public :
	
	virtual SDL_Texture* GetTexture();
	virtual void SetTexture(SDL_Texture* new_texture);

	virtual SDL_FRect* GetRect();
	virtual void SetRect(SDL_FRect new_rect);

	virtual float GetFactor();
	virtual void SetFactor(float value);
};

class Moving_Decors : public Decors
{
	float factor = 1;
public :
	virtual float GetFactor() override ;
	virtual void SetFactor(float value) override;
	/// <summary>
	/// Move the decor to the left, always, because it's a shoot them up
	/// </summary>
	/// <param name="secondes"></param>
	virtual void Move(float secondes) override;
};

class Static_Decors : public Decors
{

};