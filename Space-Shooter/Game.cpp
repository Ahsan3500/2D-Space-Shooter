#include "Game.h"
# include <SFML/Graphics.hpp>
# include <SFML/Window.hpp>
# include <SFML/System.hpp>





void Game::inwindow()
{
	this->window = new RenderWindow(VideoMode(800, 600), "Space Shooter", Style::Close | Style::Titlebar);
	this->window->setFramerateLimit(60);
	this->window->setVerticalSyncEnabled(false);
}

void Game::inShip()
{
	this->ship = new Ship();
}
Game::Game()
{
	this->inwindow();
	this->inShip();
}



Game::~Game()
{
	delete this->window;
	delete this->ship;
}



void Game::run()
{
	while(this->window->isOpen())
	{
		this->update();
		this->render();
	}
}




void Game::update()
{
	Event e;
	while (this->window->pollEvent(e))
	{
		if (e.Event::type == Event::Closed)
			this->window->close();
		
		if (e.Event::KeyPressed && e.Event::key.code == Keyboard::Escape)
			this->window->close();
		
	}
	if (Keyboard::isKeyPressed(Keyboard::A))
		this->ship->move(-1.f, 0.f);

	if (Keyboard::isKeyPressed(Keyboard::D))
		this->ship->move(1.f, 0.f);

	if (Keyboard::isKeyPressed(Keyboard::W))
		this->ship->move(0.f, -1.f);

	if (Keyboard::isKeyPressed(Keyboard::S))
		this->ship->move(0.f, 1.f);
}




void Game::render()
{
	this->window->clear();

	this->ship->render(*this->window);

	this->window->display();

}