#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>
#include <unordered_map>
#include <cstdint>

#include "Snake.hpp"
#include "Math.hpp"
#include "UI.hpp"
#include "Apples.hpp"
#include "Constants.hpp"

namespace SnakeGame {
	struct Record {
		std::string name;
		int score;
	};

	struct DiffRewards {
		int scoreAdd;
		int accelerationAdd;
	};

	enum class GameDifficulty { VeryEasy, Easy, Normal, Hard, VeryHard };

	struct Game {
		Snake snake;
		sf::RectangleShape background;
		bool isGameFinished = false;
		bool isGameBeaten = false;
		float timeSinceGameFinish;
		int numApples;
		int score = 0;
		int numEatenApples;
		int initialNumApples;
		int deathCount = 0;
		std::vector<Apple> apples;
		sf::Texture playerTexture;
		sf::Texture appleTexture;
		sf::SoundBuffer appleEatBuffer;
		sf::SoundBuffer deathBuffer;
		sf::Sound eatSound;
		sf::Sound deathSound;
		sf::Font font;
		UI uiState;
		int scorePerApple;
		int accelPerApple;

		GameDifficulty difficulty;

		std::unordered_map<std::string, int> leaderboard{
			{"Alice", 60},
			{"Bob",   85},
			{"Carol", 100},
			{"Dave",  40}
		};

	};

	void InitGame(Game& game);

	void RestartGame(Game& game);

	void DrawGame(Game& game, sf::RenderWindow& window);

	void UpdateGame(Game& game, float deltaTime);

	bool compareRecords(const Record& a, const Record& b);

	void ensureBodySprites(SnakeGame::Snake& s, const sf::Texture& tex);
}