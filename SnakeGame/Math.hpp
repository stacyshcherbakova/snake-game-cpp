#pragma once
#include <SFML/Graphics.hpp>

namespace SnakeGame {
	struct Vector2D
	{
		float x = 0;
		float y = 0;
	};

	typedef Vector2D Position2D;

	Position2D GetRandomPositionInScreen(float screenWidth, float screenHeight);

	void SetSpriteSize(sf::Sprite& sprite, float desiredWidth, float desiredHeight);

	bool IsCirclesCollide(Position2D circle1Position, float circle1Radius,
		Position2D circle2Position, float circle2Radius);

	void SetSpriteRelativeOrigin(sf::Sprite& sprite, float originX, float originY);

	sf::Vector2f GetTextOrigin(const sf::Text& text, const Vector2D& relativePosition);

}
