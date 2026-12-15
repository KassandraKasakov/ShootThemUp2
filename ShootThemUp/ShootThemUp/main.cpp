#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "decors.hpp"
#include "display.hpp"
#include "levelManager.hpp"
#include "utilities.h"
#include "player.h"
#include "bullet_player.h"
#include "bullet_enemy.h"
#include "bomb.h"
#include "coin.h"
#include "crawler.h"
#include "balloon.h"
#include "window.h"
#include "m_moneypoly.h"
#include <iostream>
#include "game.hpp"

// mettre const float SPEED pour la vitesse, ne changer que le facteur

int main(int argc, char** argv)
{
	Game& game = Game::GetInstance();
	return 0;
}