#pragma once
#include "Vec2.h"

class Brick {
public:
	Vec2<double> position;
	Vec2<double> size;
	bool active = true;

	Brick(double x, double y, double w, double h)
		: position(x, y), size(w, h), active(true) {}
};