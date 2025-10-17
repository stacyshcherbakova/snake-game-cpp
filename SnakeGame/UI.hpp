#pragma once
#include <SFML/Graphics.hpp>
using namespace std;
#include <stack>
#include <string>
#include <vector>

namespace SnakeGame {
	struct Game;
	enum class GameDifficulty;

	struct UI {
		sf::Text score;
		sf::Text gameOver;
		sf::Text inputHint;
		sf::Text youWon;
		bool isGameOver;
		bool isGameBeaten;

	};

	enum class InputState { MainMenu, Play, Name, Leaderboard, Settings, Sound, Difficulty, Exit, Pause };

	struct MenuCtx {
		InputState current = InputState::MainMenu;
		std::stack<InputState> history;
		int selected = 0;

		std::string inputStr;
		std::string playerName;
	};

	const std::vector<std::string> MAIN_OPTIONS = { "Play", "Leaderboard", "Settings", "Exit" };
	const std::vector<std::string> SETTINGS_OPTIONS = { "Sound", "Difficulty", "Back" };
	const std::vector<std::string> PAUSE_OPTIONS = { "Resume", "Main Menu" };

	void DrawMenu(sf::RenderWindow& window, sf::Font& font, const MenuCtx& m);
	void HandleMenuKey(MenuCtx& m, const sf::Keyboard::Key key, bool& wantQuit, SnakeGame::Game& game);
	void PushPage(MenuCtx& m, InputState next);
	void GoBack(MenuCtx& m);
	void InitUI(UI& ui, const sf::Font& font);
	void UpdateUI(UI& ui, Game& game);
	void DrawUI(UI& ui, sf::RenderWindow& window);
	void DrawLeaderboard(sf::RenderWindow& window, sf::Font& font, const Game& game, const MenuCtx& m);
	void DrawNamePage(sf::RenderWindow& window, sf::Font& font, const MenuCtx& m);
	void DrawSettings(sf::RenderWindow& window, sf::Font& font,
		const Game& game, const MenuCtx& m);
	const char* to_string(GameDifficulty d);
}