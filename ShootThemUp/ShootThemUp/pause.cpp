#include "pause.hpp"

bool Pause::IsPaused()
{
	return isPaused;
}

void Pause::SetPaused(bool value)
{
	isPaused = value;
	return;
}