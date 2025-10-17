#pragma once
#include <string>

namespace SnakeGame {
	const std::string RESOURCES_PATH = "Resources/";
	const int SCREEN_WIDTH = 800;
	const int SCREEN_HEIGHT = 600;
	const float INITIAL_SPEED = 100.f; // how many pixels to move player sprite per second!! //frame// 
	const float PLAYER_SIZE = 20.f;
	const int CELL_SIZE = PLAYER_SIZE;
	const float ACCELERATION = 20.f;
	const int NUM_APPLES = 1;
	const float APPLE_SIZE = 20.f;
	const float PAUSE_LENGTH = 3.f;
}