#include "UI.hpp"
#include "Math.hpp"
#include "Game.hpp"
using namespace SnakeGame;

namespace SnakeGame {

	void InitUI(UI& ui, const sf::Font& font) {
		ui.score.setFont(font);
		ui.score.setCharacterSize(24);
		ui.score.setFillColor(sf::Color::Yellow);

		ui.inputHint.setFont(font);
		ui.inputHint.setCharacterSize(24);
		ui.inputHint.setFillColor(sf::Color::Yellow);
		ui.inputHint.setString("Use arrow keys to move, ESC to exit");
		ui.inputHint.setOrigin(GetTextOrigin(ui.inputHint, { 1.f, 0.f }));
	}

	void UpdateUI(UI& ui, Game& game) {
		ui.isGameOver = game.isGameFinished;
		ui.isGameBeaten = game.isGameBeaten;
		ui.score.setString(
			"Apples: " + std::to_string(game.numEatenApples) + "\n" +
			"Score:  " + std::to_string(game.score) + "\n" +
			"Deaths: " + std::to_string(game.deathCount) + "/3"
		);

	}

	void DrawUI(UI& ui, sf::RenderWindow& window) {
		ui.score.setPosition(10.f, 10.f);
		window.draw(ui.score);

		ui.inputHint.setPosition(window.getSize().x - 10.f, 10.f);
		window.draw(ui.inputHint);

		if (ui.isGameBeaten)
		{
			ui.youWon.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
			window.draw(ui.youWon);
		}

		else if (ui.isGameOver)
		{
			ui.gameOver.setPosition(window.getSize().x / 2.f, window.getSize().y / 2.f);
			window.draw(ui.gameOver);
		}
	}

	void PushPage(MenuCtx& m, InputState next) {
		m.history.push(m.current);
		m.current = next;
		m.selected = 0;
	}

	void GoBack(MenuCtx& m) {
		if (!m.history.empty()) {
			m.current = m.history.top();
			m.history.pop();
			m.selected = 0;
		}
		else {
			m.current = InputState::MainMenu;
			m.selected = 0;
		}
	}

	void DrawMenu(sf::RenderWindow& window, sf::Font& font, const MenuCtx& m) {
		window.clear(sf::Color(15, 15, 18));
		sf::Text title;
		title.setFont(font);
		title.setCharacterSize(48);
		title.setFillColor(sf::Color(220, 220, 230));

		std::vector<std::string> opts;
		switch (m.current) {
		case InputState::MainMenu:   
			title.setString("Snake Game Main Menu");   
			opts = MAIN_OPTIONS; 
			break;
		case InputState::Settings:   
			title.setString("Settings");            
			opts = SETTINGS_OPTIONS; 
			break;
		case InputState::Pause:      
			title.setString("Pause");               
			opts = PAUSE_OPTIONS; 
			break;
		case InputState::Leaderboard:
			title.setString("Leaderboard");         
			opts = { "Back" }; 
			break;
		case InputState::Sound:      
			title.setString("Sound");               
			opts = { "Back" }; 
			break;
		default: break;
		}

		title.setPosition(80.f, 60.f);
		window.draw(title);

		float y = 150.f;
		for (int i = 0; i < (int)opts.size(); ++i) {
			sf::Text t(opts[i], font, 32);
			t.setPosition(100.f, y);
			if (i == m.selected) {
				t.setFillColor(sf::Color(120, 200, 255));
				t.setStyle(sf::Text::Bold);
			}
			else {
				t.setFillColor(sf::Color(200, 200, 210));
			}
			window.draw(t);
			y += 48.f;
		}
	}

	void HandleMenuKey(MenuCtx& m, const sf::Keyboard::Key key, bool& wantQuit, SnakeGame::Game& game) {
		switch (key) {
		case sf::Keyboard::W:
		case sf::Keyboard::Up:
			m.selected = std::max(0, m.selected - 1);
			break;
		case sf::Keyboard::S:
		case sf::Keyboard::Down:
			m.selected += 1; 
			break;
		case sf::Keyboard::B:
			GoBack(m);
			break;
		case sf::Keyboard::Enter:
			if (m.current == InputState::MainMenu) {
				switch (m.selected) {
				case 0: m.current = InputState::Play; PushPage(m, InputState::Name); m.inputStr.clear(); break;
				case 1: PushPage(m, InputState::Leaderboard); break;
				case 2: PushPage(m, InputState::Settings);    break;
				case 3: wantQuit = true;                      break;
				}
			}
			else if (m.current == InputState::Settings) {
				switch (m.selected) {
				case 0: PushPage(m, InputState::Sound);      break;
				case 1: PushPage(m, InputState::Difficulty); break;   // ✅ go to difficulty page
				case 2: GoBack(m);                           break;
				}
			}
			else if (m.current == InputState::Difficulty) {
				switch (m.selected) {
				case 0: game.difficulty = GameDifficulty::VeryEasy; break;
				case 1: game.difficulty = GameDifficulty::Easy;     break;
				case 2: game.difficulty = GameDifficulty::Normal;   break;
				case 3: game.difficulty = GameDifficulty::Hard;     break;
				case 4: game.difficulty = GameDifficulty::VeryHard; break;
				case 5: GoBack(m);                                   break; // Back
				}
				if (m.selected <= 4) GoBack(m); // after choosing, return to Settings
			}
			else if (m.current == InputState::Pause) {
				switch (m.selected) {
				case 0: m.current = InputState::Play; break;
				case 1: m = MenuCtx{};                break;
				}
			}
			else if (m.current == InputState::Leaderboard ||
				m.current == InputState::Sound) {
				GoBack(m);
			}
			break;

		case sf::Keyboard::Escape:
			wantQuit = true;
			break;
		case sf::Keyboard::P:
			if (m.current == InputState::Play) PushPage(m, InputState::Pause);
			break;
		default: break;
		}

		// Clamp selection to current page size
		int maxIndex = 0;
		switch (m.current) {
		case InputState::MainMenu:    
			maxIndex = (int)MAIN_OPTIONS.size() - 1; 
			break;
		case InputState::Settings:    
			maxIndex = (int)SETTINGS_OPTIONS.size() - 1; 
			break;
		case InputState::Pause:       
			maxIndex = (int)PAUSE_OPTIONS.size() - 1; 
			break;
		case InputState::Leaderboard: 
			maxIndex = 0; 
			break;
		case InputState::Sound:       
			maxIndex = 0; 
			break;
		case InputState::Difficulty:  
			maxIndex = 5; 
			break;
		default: 
			break;
		}
		if (m.selected > maxIndex) m.selected = maxIndex;
		if (m.selected < 0)        m.selected = 0;
	}
	void DrawLeaderboard(sf::RenderWindow& window, sf::Font& font, const Game& game, const MenuCtx& m) {
		window.clear(sf::Color(15, 15, 18));

		// title
		sf::Text title("LEADERBOARD", font, 36);
		title.setFillColor(sf::Color::Yellow);
		title.setPosition(40.f, 80.f);
		window.draw(title);

		std::vector<Record> sorted;
		sorted.reserve(game.leaderboard.size());
		for (const auto& entry : game.leaderboard) {
			sorted.push_back({ entry.first, entry.second });
		}
		std::sort(sorted.begin(), sorted.end(), compareRecords);

		// draw top N
		const int topN = 10;
		float y = 140.f;
		for (int i = 0; i < (int)sorted.size() && i < topN; ++i) {
			const auto& name = sorted[i].name;
			const auto  score = sorted[i].score;

			sf::Text row;
			row.setFont(font);
			row.setCharacterSize(28);
			row.setFillColor(sf::Color(200, 200, 210));
			row.setString(std::to_string(i + 1) + ".  " + name + "   " + std::to_string(score));
			row.setPosition(60.f, y);
			window.draw(row);

			y += 34.f;
		}

		sf::Text back("Back", font, 28);
		back.setPosition(60.f, y + 30.f);
		back.setFillColor(m.selected == 0 ? sf::Color(120, 200, 255) : sf::Color(200, 200, 210));
		window.draw(back);
	}

	void DrawNamePage(sf::RenderWindow& window, sf::Font& font, const MenuCtx& m) {
		// Title
		sf::Text title("Enter your name", font, 36);
		title.setFillColor(sf::Color(255, 220, 90));
		title.setPosition(60.f, 80.f);
		window.draw(title);

		std::string shown = m.inputStr;
		// blinking cursor
		static sf::Clock blink;
		if (static_cast<int>(blink.getElapsedTime().asMilliseconds() / 500) % 2 == 0)
			shown.push_back('_');

		sf::Text field(shown, font, 32);
		field.setFillColor(sf::Color(220, 220, 230));
		field.setPosition(60.f, 150.f);
		window.draw(field);

		sf::Text hint("Type your name (max 12). Enter to start. B to go back.", font, 20);
		hint.setFillColor(sf::Color(180, 180, 190));
		hint.setPosition(60.f, 200.f);
		window.draw(hint);
	}

	const char* to_string(GameDifficulty d) {
		switch (d) {
		case GameDifficulty::VeryEasy: return "Very Easy";
		case GameDifficulty::Easy:     return "Easy";
		case GameDifficulty::Normal:   return "Normal";
		case GameDifficulty::Hard:     return "Hard";
		case GameDifficulty::VeryHard: return "Very Hard";
		default: return "Normal";
		}
	}

	void DrawSettings(sf::RenderWindow& window, sf::Font& font,
		const Game& game, const MenuCtx& m) {
		sf::Text title("Settings", font, 42);
		title.setFillColor(sf::Color(220, 220, 230));
		title.setPosition(80.f, 60.f);
		window.draw(title);

		sf::Text sub("Difficulty", font, 28);
		sub.setFillColor(sf::Color(180, 180, 190));
		sub.setPosition(84.f, 110.f);
		window.draw(sub);

		struct Row { const char* label; GameDifficulty value; };
		static const Row rows[] = {
			{ "Very Easy", GameDifficulty::VeryEasy },
			{ "Easy",      GameDifficulty::Easy     },
			{ "Normal",    GameDifficulty::Normal   },
			{ "Hard",      GameDifficulty::Hard     },
			{ "Very Hard", GameDifficulty::VeryHard },
			{ "Back",      static_cast<GameDifficulty>(0) }
		};
		const int rowsCount = (int)(sizeof(rows) / sizeof(rows[0]));

		float y = 160.f;
		for (int i = 0; i < rowsCount; ++i) {
			const bool isSelected = (i == m.selected);
			const bool isActive = (rows[i].value != GameDifficulty{} &&
				rows[i].value == game.difficulty);

			sf::Text t(rows[i].label, font, 30);
			t.setPosition(100.f, y);
			t.setFillColor(isSelected ? sf::Color(120, 200, 255)
				: sf::Color(200, 200, 210));
			if (isSelected) t.setStyle(sf::Text::Bold);
			window.draw(t);

			if (isActive) {
				sf::Text check("✔", font, 30);
				check.setFillColor(sf::Color(120, 200, 120));
				check.setPosition((float)window.getSize().x - 100.f, y);
				window.draw(check);
			}

			y += 42.f;
		}

		sf::Text current(std::string("Current: ") + to_string(game.difficulty), font, 22);
		current.setFillColor(sf::Color(180, 180, 190));
		current.setPosition(100.f, y + 20.f);
		window.draw(current);
	}


}