#pragma once
#include "Ship.h"

using namespace sf;


class Game
{
private:
	RenderWindow* window;

	Ship* ship;

	void inwindow();
	void inShip();

public:
	Game();
	virtual ~Game();


	void run();

	void update();
	void render();
};