#pragma once
#include <SFML/Graphics.hpp>
#include "Constants.hpp"
#include "Math.hpp"
#include <deque>


namespace SnakeGame {
	enum class PlayerDirection
	{
		Right = 0,
		Up,
		Left,
		Down
	};

	struct Snake {
		Position2D position;
		float speed = INITIAL_SPEED;
		PlayerDirection direction = PlayerDirection::Right;

		sf::Sprite sprite;
		std::vector<sf::Sprite> body;
		std::deque<sf::Vector2f> history;

		float stepTimer = 0.f;
		float stepDelay = 0.12f;
		int   length = 1;
		float movementScale = static_cast<float>(CELL_SIZE);
	};

	struct Game;

	void InitSnake(Game& game);

	void DrawSnake(Snake& snake, sf::RenderWindow& window);

	void ensureBodySprites(Snake& s, const sf::Texture& tex);

	sf::Vector2f dirToStep(PlayerDirection d);
}