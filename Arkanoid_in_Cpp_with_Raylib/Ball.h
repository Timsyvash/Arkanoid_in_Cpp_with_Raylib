#pragma once
#include <vector>
#include "Vec2.h"
#include "Settings.h"
#include "Paddle.h"
#include "Block.h" // Використовуємо Block

class Ball {
public:
	double radius = settings::ballRadius;
	Vec2<double> position;
	Vec2<double> velocity;

	Ball(Vec2<double> pos, Vec2<double> vel) : position(pos), velocity(vel) {}

	void move();
	void collideWithBounds();
	void collideWithPaddle(const Paddle& paddle);
	void collideWithBlocks(std::vector<Block>& blocks); // Новий метод
	bool isOutOfBounds() const;
	void reset();
	void draw() const;
};