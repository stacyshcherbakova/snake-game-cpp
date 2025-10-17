// ©2023, XYZ School. All rights reserved.
// Authored by Aleksandr Rybalka (polterageist@gmail.com)

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Constants.hpp"
#include "Game.hpp"
#include "UI.hpp"
#include <stack>
using namespace std;
using namespace SnakeGame;


int main()
{
	//sf::Font font;
	//font.loadFromFile(RESOURCES_PATH + std::string("Font.ttf")); // put a TTF there

	sf::Font font;
	font.loadFromFile(
		"C:/Windows/Fonts/arial.ttf"
	);

	std::string inputStr;
	sf::Text inputText("", font, 32);

	MenuCtx menu;
	bool wantQuit = false;

	//using namespace SnakeGame;
	int seed = (int)time(nullptr);
	srand(seed);

	// init window
	sf::RenderWindow window(sf::VideoMode(SCREEN_WIDTH, SCREEN_HEIGHT), "Snake Game!");

	// init game clock 
	sf::Clock gameClock;
	float lastTime = gameClock.getElapsedTime().asSeconds();

	// init game
	SnakeGame::Game game;
	SnakeGame::InitGame(game);
	// main loop
	while (window.isOpen())
	{
		sf::Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed) window.close();
			if (event.type == sf::Event::KeyPressed) {
				HandleMenuKey(menu, event.key.code, wantQuit, game);
			}
			if (menu.current == InputState::Name && event.type == sf::Event::TextEntered) {
				const uint32_t u = event.text.unicode;

				if (u == 8) { // Backspace
					if (!menu.inputStr.empty()) menu.inputStr.pop_back();
				}
				else if (u == 13) { // Enter
					if (!menu.inputStr.empty()) {
						menu.playerName = menu.inputStr;
						menu.inputStr.clear();
						menu.current = InputState::Play;
						RestartGame(game);
					}
				}
				else if (u >= 32 && u < 127) {
					char c = static_cast<char>(u);
					// allow letters, numbers, space, underscore, dash, etc.
					if ((std::isalnum((unsigned char)c) || c == ' ' || c == '_' || c == '-')
						&& menu.inputStr.size() < 12) {
						menu.inputStr.push_back(c);
					}
				}
			}
		}
		if (wantQuit) { window.close(); break; }

		float currentTime = gameClock.getElapsedTime().asSeconds();
		float deltaTime = currentTime - lastTime;
		lastTime = currentTime;

		window.clear();

		if (menu.current == InputState::Play) {
			if (game.numApples == 0 || game.deathCount == 3) {
				const int final_score = game.numEatenApples;
				if (!menu.playerName.empty() && final_score > 0) {
					game.leaderboard[menu.playerName] = std::max(game.leaderboard[menu.playerName], final_score);
				}
				game.isGameFinished = true;
				game.isGameBeaten = (game.numApples == 0);
				menu.current = InputState::Leaderboard;
			}
			UpdateGame(game, deltaTime);
			DrawGame(game, window);
		}
		else if (menu.current == InputState::Difficulty) {
			DrawSettings(window, game.font, game, menu);
		}
		else if (menu.current == InputState::Leaderboard) {
			DrawLeaderboard(window, game.font, game, menu);
		}
		else if (menu.current == InputState::Name) {
			DrawNamePage(window, game.font, menu);
		}
		else {
			DrawMenu(window, game.font, menu);
		}

		window.display();
	}

	return 0;
}

