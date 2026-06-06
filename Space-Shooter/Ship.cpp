#include "Ship.h"
#include <iostream>
using namespace sf;


void Ship::inTexture()
{
	if (!this->texture.loadFromFile("Textures/ship.png"))
	{
		std::cout << "error::ship::intexture::could not load" << "\n";
	}
}

void Ship::inSprite()
{
	this->sprite.setTexture(this->texture);
	this->sprite.scale(0.2f, 0.2f);


}
 
Ship::Ship()
{
	this->movespeed = 1.f;


	this->inTexture();
	this->inSprite();
}

Ship::~Ship()
{

}

void Ship::move(const float X, const float Y)
{
	this->sprite.move(this->movespeed * X, this->movespeed * Y);
}

void Ship::update()
{

}

void Ship::render(RenderTarget& target)
{
	target.draw(this->sprite);
}
