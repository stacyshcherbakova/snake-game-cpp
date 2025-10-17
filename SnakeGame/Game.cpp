#include "Game.hpp"
#include "UI.hpp"
#include <cassert>
using namespace SnakeGame;

namespace SnakeGame {
	DiffRewards difficultyRewards(GameDifficulty d) {
		switch (d) {
		case GameDifficulty::VeryEasy: return { 2, 1 };
		case GameDifficulty::Easy:     return { 4, 2 };
		case GameDifficulty::Normal:   return { 6, 3 };
		case GameDifficulty::Hard:     return { 8, 4 };
		case GameDifficulty::VeryHard: return { 10, 5 };
		default:                       return { 6, 3 };
		}
	}

	inline void ApplyDifficulty(Game& g) {
		const auto r = difficultyRewards(g.difficulty);
		g.scorePerApple = r.scoreAdd;
		g.accelPerApple = static_cast<float>(r.accelerationAdd);
	}

	void InitGame(Game& game) {
		game.font.loadFromFile(
			"C:/Windows/Fonts/arial.ttf"
		);
		assert(game.playerTexture.loadFromFile(RESOURCES_PATH + "\\Player.png"));
		assert(game.appleTexture.loadFromFile(RESOURCES_PATH + "\\Apple.png"));
		assert(game.appleEatBuffer.loadFromFile(RESOURCES_PATH + "\\AppleEat.wav"));
		assert(game.deathBuffer.loadFromFile(RESOURCES_PATH + "\\Death.wav"));
		game.eatSound.setBuffer(game.appleEatBuffer);
		game.deathSound.setBuffer(game.deathBuffer);

		game.background.setSize(sf::Vector2f(SCREEN_WIDTH, SCREEN_HEIGHT));
		game.background.setFillColor(sf::Color::Black);
		game.background.setPosition(0.f, 0.f);

		InitUI(game.uiState, game.font);

		RestartGame(game);
	}

	void RestartGame(Game& game) {
		ApplyDifficulty(game);

		InitSnake(game);

		game.snake.sprite.setRotation(0);

		game.initialNumApples = NUM_APPLES;
		game.numApples = game.initialNumApples;
		game.apples.assign((size_t)game.numApples, Apple{});
		game.numEatenApples = 0;
		game.timeSinceGameFinish = 0.f;
		game.isGameFinished = false;
		game.isGameBeaten = false;


		for (int i = 0; i < game.numApples; ++i)
		{
			InitApple(game.apples[i], game);
		}
	}

	void DrawGame(Game& game, sf::RenderWindow& window) {
		window.draw(game.background);
		DrawSnake(game.snake,  window);
		for (int i = 0; i < game.numApples; ++i)
		{
			DrawApple(game.apples[i], window);
		}
		DrawUI(game.uiState, window);
	}

	void HandleInput(Game& game) {
		// Handle input
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
		{
			game.snake.direction = PlayerDirection::Right;
			game.snake.sprite.setRotation(0);
			SetSpriteSize(game.snake.sprite, PLAYER_SIZE, PLAYER_SIZE);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
		{
			game.snake.direction = PlayerDirection::Up;
			game.snake.sprite.setRotation(270);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
		{
			game.snake.direction = PlayerDirection::Left;
			game.snake.sprite.setRotation(180);
			SetSpriteSize(game.snake.sprite, PLAYER_SIZE, -PLAYER_SIZE);

		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
		{
			game.snake.direction = PlayerDirection::Down;
			game.snake.sprite.setRotation(90);
		}
	}

	//void UpdatePlayerState(Game& game, float deltaTime) {
	//	// Update player state
	//	switch (game.snake.direction)
	//	{
	//	case PlayerDirection::Right:
	//	{
	//		game.snake.position.x += game.snake.speed * deltaTime;
	//		break;
	//	}
	//	case PlayerDirection::Up:
	//	{
	//		game.snake.position.y -= game.snake.speed * deltaTime;
	//		break;
	//	}
	//	case PlayerDirection::Left:
	//	{
	//		game.snake.position.x -= game.snake.speed * deltaTime;
	//		break;
	//	}
	//	case PlayerDirection::Down:
	//	{
	//		game.snake.position.y += game.snake.speed * deltaTime;
	//		break;
	//	};

	//	}
	//}

	static void ensureBodySprites(SnakeGame::Snake& s, const sf::Texture& tex) {
		const int target = std::max(0, s.length - 1);
		while ((int)s.body.size() < target) {
			sf::Sprite seg;
			seg.setTexture(tex);
			// match head scale & origin so cells align
			seg.setScale(s.sprite.getScale());
			const auto lb = seg.getLocalBounds();
			seg.setOrigin(lb.width * 0.5f, lb.height * 0.5f);
			seg.setPosition(s.sprite.getPosition());
			s.body.push_back(seg);
		}
		while ((int)s.body.size() > target) s.body.pop_back();
	}


	void UpdatePlayerState(Game& game, float dt) {
		auto& s = game.snake;

		// accumulate time and step at fixed intervals
		s.stepTimer += dt;
		while (s.stepTimer >= s.stepDelay) {
			s.stepTimer -= s.stepDelay;

			// compute the next head position on the grid
			const sf::Vector2f step = dirToStep(s.direction) * s.movementScale;
			s.position.x += step.x;
			s.position.y += step.y;

			// bounds: choose wrap OR death. Example: wrap
			if (s.position.x < 0)                    s.position.x = (float)(SCREEN_WIDTH - CELL_SIZE);
			if (s.position.x >= SCREEN_WIDTH)        s.position.x = 0.f;
			if (s.position.y < 0)                    s.position.y = (float)(SCREEN_HEIGHT - CELL_SIZE);
			if (s.position.y >= SCREEN_HEIGHT)       s.position.y = 0.f;

			// push new head position to history (front = newest)
			s.history.push_front({ s.position.x, s.position.y });

			// keep history length == snake length (head + body segments)
			while ((int)s.history.size() > s.length) {
				s.history.pop_back();
			}

			// move head sprite
			s.sprite.setPosition(s.position.x, s.position.y);

			// if you have body sprites, place them from history[1..]
			const int bodyCount = (int)game.snake.body.size();
			for (int i = 0; i < bodyCount; ++i) {
				if (i + 1 < (int)s.history.size()) {
					s.body[i].setPosition(s.history[i + 1]);
				}
			}
		}
	}


	void UpdateGame(Game& game, float deltaTime) {
		if (!game.isGameFinished) {
			HandleInput(game);
			UpdatePlayerState(game, deltaTime);

			for (int i = 0; i < game.numApples; ++i)
			{
				if (IsCirclesCollide(game.snake.position, PLAYER_SIZE / 2.f,
					game.apples[i].position, APPLE_SIZE / 2.f)) {
					//--game.numApples;
					game.eatSound.play();
					++game.numEatenApples;
					game.score += game.scorePerApple;
					game.snake.speed += game.accelPerApple;
					float x = rand() / (float)RAND_MAX * SCREEN_WIDTH;
					float y = rand() / (float)RAND_MAX * SCREEN_HEIGHT;
					game.apples[i].position = { x, y };
					game.apples[i].sprite.setPosition(x, y);
					game.snake.length += 1;	
					ensureBodySprites(game.snake, game.playerTexture);
				}
			}
			if (game.snake.position.x - PLAYER_SIZE / 2.f < 0.f || game.snake.position.x + PLAYER_SIZE / 2.f > SCREEN_WIDTH ||
				game.snake.position.y - PLAYER_SIZE / 2.f < 0.f || game.snake.position.y + PLAYER_SIZE / 2.f > SCREEN_HEIGHT)
			{
				game.deathSound.play();
				game.deathCount += 1;
				game.isGameFinished = true;
				game.timeSinceGameFinish = 0.f;
			}
		}
		else
		{
			if (game.timeSinceGameFinish <= PAUSE_LENGTH)
			{
				game.timeSinceGameFinish += deltaTime;
				game.background.setFillColor(game.isGameBeaten ? sf::Color::Green : sf::Color::Red);
			}

			else
			{
				game.background.setFillColor(sf::Color::Black);
				RestartGame(game);
				game.isGameFinished = false;
			}
		}
		UpdateUI(game.uiState, game);
	}
	bool compareRecords(const Record& a, const Record& b) {
		if (a.score != b.score) return a.score > b.score;
		return a.name < b.name;
	}


}