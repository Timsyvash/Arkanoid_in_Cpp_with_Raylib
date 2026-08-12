#include <raylib.h>
#include <vector>
#include "Settings.h"
#include "Paddle.h"
#include "Ball.h"
#include "Block.h"

enum GameState { PLAYING, WON, LOST };

int main() {
	InitWindow(settings::windowWidth, settings::windowHeight, "Arkanoid Game");
	SetTargetFPS(settings::fps);

	Paddle paddle(
		(settings::windowWidth - settings::paddleWidth) / 2.0f,
		settings::windowHeight - 50.0f
	);

	Ball ball(
		{ settings::windowWidth / 2.0f, settings::windowHeight / 2.0f },
		{ settings::ballSpeed, -settings::ballSpeed }
	);

	std::vector<Block> blocks;
	double startX = settings::blockSpacing;
	double startY = 40.0f;

	for (short row = 0; row < settings::blockRows; row++) {
		for (short col = 0; col < settings::blockCols; col++) {
			double x = startX + col * (settings::blockWidth + settings::blockSpacing);
			double y = startY + row * (settings::blockHeight + settings::blockSpacing);
			blocks.emplace_back(x, y);
		}
	}

	GameState gameState = PLAYING;
	short lives = 3;

	while (!WindowShouldClose()) {
		if (gameState == PLAYING) {
			// 1. Оновлення стану
			paddle.move();
			ball.move();

			// Перевірка зіткнень
			ball.collideWithBounds();
			ball.collideWithPaddle(paddle);
			ball.collideWithBlocks(blocks);

			// Перевірка поразки
			if (ball.isOutOfBounds()) {
				lives--;
				if (lives <= 0) {
					gameState = LOST;
				} else {
					ball.reset();
				}
			}

			// Перевірка перемоги (всі блоки знищені)
			bool allBlocksDestroyed = true;
			for (const auto& block : blocks) {
				if (block.getActive()) {
					allBlocksDestroyed = false;
					break;
				}
			}
			if (allBlocksDestroyed) {
				gameState = WON;
			}
		}

		// Перезапуск гри
		if ((gameState == WON || gameState == LOST) && IsKeyPressed(KEY_R)) {
			// Переініціалізація
			paddle = Paddle(
				(settings::windowWidth - settings::paddleWidth) / 2.0f,
				settings::windowHeight - 50.0f
			);
			ball.reset();
			blocks.clear();
			for (short row = 0; row < settings::blockRows; row++) {
				for (short col = 0; col < settings::blockCols; col++) {
					double x = startX + col * (settings::blockWidth + settings::blockSpacing);
					double y = startY + row * (settings::blockHeight + settings::blockSpacing);
					blocks.emplace_back(x, y);
				}
			}
			gameState = PLAYING;
			lives = 3;
		}

		// 2. Відмальовка
		BeginDrawing();
		ClearBackground(BLACK);

		// Малюємо блоки
		for (const auto& block : blocks) {
			block.draw();
		}

		paddle.draw();
		ball.draw();

		// Вивід інформації про гру
		DrawText(TextFormat("Lives: %d", lives), 10, 10, 20, WHITE);

		// Вивід повідомлень про гру
		if (gameState == WON) {
			DrawText("YOU WON!", settings::windowWidth / 2 - 80, settings::windowHeight / 2 - 30, 40, GREEN);
			DrawText("Press R to Restart", settings::windowWidth / 2 - 120, settings::windowHeight / 2 + 30, 20, WHITE);
		} else if (gameState == LOST) {
			DrawText("GAME OVER!", settings::windowWidth / 2 - 100, settings::windowHeight / 2 - 30, 40, RED);
			DrawText("Press R to Restart", settings::windowWidth / 2 - 120, settings::windowHeight / 2 + 30, 20, WHITE);
		}

		EndDrawing();
	}

	CloseWindow();
	return 0;
}