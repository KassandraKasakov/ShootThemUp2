#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "game.hpp"

// mettre const float SPEED pour la vitesse, ne changer que le facteur

int main(int argc, char** argv)
{
	Game& game = Game::GetInstance();
	game.Run();
	return 0;
}