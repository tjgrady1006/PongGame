#include "Bat.h"
#include "Ball.h"
#include <sstream>
#include <cstdlib>
#include <SFML/Graphics.hpp>

int main() 
{
	// create a video mode object
	VideoMode vm(1920, 1080);

	//create and open a window for the game
	RenderWindow window(vm, "Pong", Style::Fullscreen);

	int score = 0;
	int lives = 3;

	// Create a bat at the bottom center of the screen
	Bat bat(1920 / 2, 1080 - 20);

	// Create a ball
	Ball ball(1920 / 2, 5);

	// Create a Text object called HUD
	Text hud;

	// Font 
	Font font;
	font.loadFromFile("fonts/KOMIKAP_.ttf");

	// Set the font
	hud.setFont(font);

	// Make it nice and big 
	hud.setCharacterSize(50);

	// Choose a colour
	hud.setFillColor(Color::White);

	hud.setPosition(20, 20);

	// Add a clock for timing everything
	Clock clock;

	while (window.isOpen()) 
	{

								/******************	Handle player input	*******************/

		Event event;

		while (window.pollEvent(event)) 
		{
			if (event.type == Event::Closed)
			{
				// Quit the game when the window is closed
				window.close();
			}
		}

		// Handle the player quitting
		if (Keyboard::isKeyPressed(Keyboard::Escape)) 
		{
			window.close();
		}

		// Handle the pressing and releasing of the arrow keys
		if (Keyboard::isKeyPressed(Keyboard::Left)) 
		{
			bat.moveLeft();
		}
		else 
		{
			bat.stopLeft();
		}

		if (Keyboard::isKeyPressed(Keyboard::Right)) 
		{
			bat.moveRight();
		}
		else 
		{
			bat.stopRight();
		}

							/***************	Update the bat, ball and the HUD	*******************/

		// Update the delta time
		Time dt = clock.restart();

		bat.update(dt);
		ball.update(dt);

		// Update the HUD text
		std::stringstream ss;
		ss << "Score: " << score << "  Lives: " << lives;
		hud.setString(ss.str());

		// Handle the ball hitting the bottom
		if (ball.getPosition().top > window.getSize().y) 
		{
			// Reverse the ball direction
			ball.reboundBottom();

			//Remove a life
			lives--;

			// Check for zero lives
			if (lives < 1) 
			{
				// reset the score
				score = 0;
				//reset the lives
				lives = 3;
				// reset the speed
				ball.resetSpeed();
			}
		}

		// Handle the ball hitting the top
		if (ball.getPosition().top < 0) 
		{
			ball.reboundBatOrTop();
		}

		// Handle the ball hitting the sides
		if (ball.getPosition().left < 0 || ball.getPosition().left + 10 > window.getSize().x) 
		{
			ball.reboundSides();
		}

		// Has the ball hit the bat? 
		if (ball.getPosition().intersects(bat.getPosition()) && !ball.getBatHit()) 
		{
			// Hit detected so reverse the ball and score a point
			ball.reboundBatOrTop();

			// Add a point to the players score
			score++;

			ball.setBatHit();
		}
		else 
		{
			ball.clearBatHit();
		}

							/****************	Draw the bat, ball and the HUD	*********************/

		window.clear();
		window.draw(hud);
		window.draw(bat.getShape());
		window.draw(ball.getShape());
		window.display();
	}

	return 0;
}
