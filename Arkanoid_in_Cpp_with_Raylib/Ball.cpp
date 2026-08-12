#include "Ball.h"
#include <raylib.h>
#include <cmath>

void Ball::move() {
    position += velocity;
}

void Ball::collideWithBounds() {
    if (position.x - radius <= 0 || position.x + radius >= settings::windowWidth) {
        velocity.x = -velocity.x;
    }
    if (position.y - radius <= 0) {
        velocity.y = -velocity.y;
    }
}

void Ball::collideWithPaddle(const Paddle& paddle) {
    Rectangle paddleRec = {
        paddle.getPosition().x,
        paddle.getPosition().y,
        paddle.getSize().x,
        paddle.getSize().y
    };

    if (CheckCollisionCircleRec({ (float)position.x, (float)position.y }, radius, paddleRec)) {
        velocity.y = -velocity.y;
    }
}

void Ball::collideWithBlocks(std::vector<Block>& blocks) {
    for (auto& block : blocks) {
        if (!block.getActive()) continue;

        // Прямокутник блоку
        Rectangle blockRec = {
            block.getPosition().x,
            block.getPosition().y,
            settings::blockWidth,
            settings::blockHeight
        };

        // Перевірка зіткнення круга (м'яча) з прямокутником (блоком)
        if (CheckCollisionCircleRec({ (float)position.x, (float)position.y }, radius, blockRec)) {

            block.setActive(false); // Деактивуємо блок

            // Якщо м'яч летів ВГОРО (velocity.y < 0), ми ГАРАНТОВАНО робимо швидкість додатною (рух ВНИЗ)
            if (velocity.y < 0) {
                velocity.y = std::abs(velocity.y); // Додатне значення = напрямок вниз
                position.y += 2.0f; // Зсуваємо м'яч трохи вниз, щоб вивести з зони блоку
            }
            else {
                velocity.y = -std::abs(velocity.y); // Від'ємне значення = напрямок вгору
                position.y -= 2.0f;
            }

            // КРИТИЧНО: перериваємо функцію одразу після ПЕРШОГО влучання, 
            // щоб м'яч не відбився від сусіднього блоку в цьому ж кадрі!
            return;
        }
    }
}

bool Ball::isOutOfBounds() const {
    return (position.y - radius > settings::windowHeight);
}

void Ball::reset() {
    position = { settings::windowWidth / 2.0f, settings::windowHeight / 2.0f };
    velocity = { settings::ballSpeed, -settings::ballSpeed };
}

void Ball::draw() const {
    DrawCircle((short)position.x, (short)position.y, radius, RED);
}