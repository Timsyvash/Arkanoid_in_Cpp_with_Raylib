#pragma once
#include "Vec2.h"
#include "Settings.h"

class Paddle {
private:
	Vec2<float> position;
	Vec2<float> size{ settings::paddleWidth, settings::paddleHeight };
	float speed = settings::paddleSpeed;

public:
	Paddle(float x, float y) : position(x, y) {}

	void move();
	void draw() const;

	Vec2<float> getPosition() const { return position; }
	Vec2<float> getSize() const { return size; }
};