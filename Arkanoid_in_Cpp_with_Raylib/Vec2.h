#pragma once

template <typename T>
class Vec2 {
public:
	T x;
	T y;

	Vec2() : x(0), y(0) {}
	Vec2(T x_val, T y_val) : x(x_val), y(y_val) {}

	Vec2 operator+(const Vec2& rhs) const { return Vec2(x + rhs.x, y + rhs.y); }
	Vec2& operator+=(const Vec2& rhs) { x += rhs.x; y += rhs.y; return *this; }
	Vec2 operator-(const Vec2& rhs) const { return Vec2(x - rhs.x, y - rhs.y); }
	Vec2& operator-=(const Vec2& rhs) { x -= rhs.x; y -= rhs.y; return *this; }
	Vec2 operator*(T scalar) const { return Vec2(x * scalar, y * scalar); }
};