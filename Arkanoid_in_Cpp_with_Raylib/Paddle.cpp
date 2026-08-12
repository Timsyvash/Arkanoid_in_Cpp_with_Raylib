#include "Paddle.h"
#include <raylib.h>

void Paddle::move() {
	if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
		if (position.x > 0) {
			position.x -= speed;
		}
	}
	if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
		if (position.x + size.x < settings::windowWidth) {
			position.x += speed;
		}
	}
}

void Paddle::draw() const {
	DrawRectangle(
		(int)position.x,
		(int)position.y,
		(int)size.x,
		(int)size.y,
		WHITE
	);
}
