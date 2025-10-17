#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "Math.hpp"

namespace SnakeGame {
	struct Apple
	{
		Position2D position;
		sf::Sprite sprite;
	};

	struct Game;

	void InitApple(Apple& apple, const Game& game);
	void DrawApple(Apple& apple, sf::RenderWindow& window);
}