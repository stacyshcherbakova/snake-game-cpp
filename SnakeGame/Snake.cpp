#include "Snake.hpp"
#include "Game.hpp"
#include <SFML/Graphics.hpp>
using namespace SnakeGame;

namespace SnakeGame {
	void InitSnake(Game& game) {
        auto& s = game.snake;

        s.position = { SCREEN_WIDTH / 2.f, SCREEN_HEIGHT / 2.f };
        s.direction = PlayerDirection::Right;
        s.length = 1;
        s.stepDelay = 0.12f;
        s.stepTimer = 0.f;

        // head sprite
        s.sprite.setTexture(game.playerTexture);
        SetSpriteSize(s.sprite, PLAYER_SIZE, PLAYER_SIZE);
        SetSpriteRelativeOrigin(s.sprite, 0.5f, 0.5f);
        s.sprite.setPosition(s.position.x, s.position.y);

        // history must have at least 1 element (current head pos)
        s.history.clear();
        s.history.push_front({ s.position.x, s.position.y });

        // no body at start
        s.body.clear();

	};

	void DrawSnake(Snake& snake, sf::RenderWindow& window) {
		snake.sprite.setPosition(snake.position.x, snake.position.y);
		//window.draw(snake.sprite);
        for (auto& seg : snake.body) window.draw(seg);
        window.draw(snake.sprite);
	}

    sf::Vector2f dirToStep(PlayerDirection d) {
        switch (d) {
        case PlayerDirection::Right: return { 1.f,  0.f };
        case PlayerDirection::Left:  return { -1.f,  0.f };
        case PlayerDirection::Up:    return { 0.f, -1.f };
        case PlayerDirection::Down:  return { 0.f,  1.f };
        }
        return { 1.f, 0.f };
    }

    void ensureBodySprites(Snake& s, const sf::Texture& tex) {
        // keep body size == (length-1)
        const int target = std::max(0, s.length - 1);
        while ((int)s.body.size() < target) {
            sf::Sprite seg;
            seg.setTexture(tex);
            // same scale/origin as head
            seg.setScale(s.sprite.getScale());
            auto lb = seg.getLocalBounds();
            seg.setOrigin(lb.width * 0.5f, lb.height * 0.5f);
            seg.setPosition(s.position.x, s.position.y);
            s.body.push_back(seg);
        }
        while ((int)s.body.size() > target) s.body.pop_back();
    }


}