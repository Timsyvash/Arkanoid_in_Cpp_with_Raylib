#include "Block.h"
#include <raylib.h>

void Block::draw() const {
	if (isActive) {
		DrawRectangle(
			(short)position.x,
			(short)position.y,
			(short)size.x,
			(short)size.y,
			YELLOW
		);
		DrawRectangleLines(
			(short)position.x,
			(short)position.y,
			(short)size.x,
			(short)size.y,
			BLACK
		);
	}
}

bool Block::checkCollision(Vec2<double> ballPos, double ballRadius) {
	if (!isActive) return false;

	Rectangle blockRec = {
		position.x,
		position.y,
		size.x,
		size.y
	};

	Vector2 ballCenter = { ballPos.x, ballPos.y };

	if (CheckCollisionCircleRec(ballCenter, ballRadius, blockRec)) {
		isActive = false;
		return true;
	}
	return false;
}
