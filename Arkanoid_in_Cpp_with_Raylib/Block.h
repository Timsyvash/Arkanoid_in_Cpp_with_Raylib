#pragma once
#include "Vec2.h"
#include "Settings.h"

class Block {
private:
	Vec2<double> position;
	Vec2<double> size{ settings::blockWidth, settings::blockHeight };
	bool isActive = true;

public:
	Block(double x, double y) : position(x, y) {}

	void draw() const;
	bool checkCollision(Vec2<double> ballPos, double ballRadius);

	Vec2<double> getPosition() const { return position; }
	Vec2<double> getSize() const { return size; }
	bool getActive() const { return isActive; }
	void setActive(bool active) { isActive = active; }
};
