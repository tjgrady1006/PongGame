#include "Ball.h"

// This is the constructor function
Ball::Ball(float startX, float startY)
{
	m_Position.x = startX;
	m_Position.y = startY;

	m_Shape.setSize(sf::Vector2f(40, 40));
	m_Shape.setPosition(m_Position);
}

FloatRect Ball::getPosition() 
{
	return m_Shape.getGlobalBounds();
}

RectangleShape Ball::getShape() 
{
	return m_Shape;
}

float Ball::getXVelocity() 
{
	return m_DirectionX;
}

void Ball::reboundSides() 
{
	m_DirectionX = -m_DirectionX;
}

void Ball::reboundBatOrTop() 
{
	m_DirectionY = -m_DirectionY;

	// Increase the speed with each hit
	m_Speed = m_Speed * 1.02f;
}

void Ball::setBatHit()
{
	bHitbat = true;
}

void Ball::clearBatHit()
{
	bHitbat = false;
}

bool Ball::getBatHit()
{
	return bHitbat;
}

void Ball::reboundBottom() 
{
	m_Position.y = 0;
	m_Position.x = 500;
	m_DirectionY = -m_DirectionY;
}

void Ball::resetSpeed() 
{
	m_Speed = 1500.0f;
}

void Ball::update(Time dt) 
{
	//Update the balls position
	m_Position.y += m_DirectionY * m_Speed * dt.asSeconds();
	m_Position.x += m_DirectionX * m_Speed * dt.asSeconds();

	// Move the ball
	m_Shape.setPosition(m_Position);
}