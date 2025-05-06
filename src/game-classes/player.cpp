//
// Created by Alexia Barnes on 5/1/25.
//

#include "player.h"

Player::Player(Texture2D& texture, Shader& shader, vec2 pos, vec2 size, vec3 color)
    : GameObject(texture, shader, pos, size, color) {}

Player::Player(Player const& other) : GameObject(other) {}

Player::~Player() {}

void Player::update(float deltaTime) {
    // Calculate velocity and gravity (framerate dependent)
    velocity = vertSpeed * deltaTime;
    gravity = fallingConstant * deltaTime;
}

void Player::reset(float width, float height) {
    // Reset player position after restarting game
    pos = vec2(width/2, height/2);
    // Reset player bounced variable
    hasBounced = false;
    // Reset score
    // scoreCount = 0;
}

bool Player::reactToCollision(const GameObject& other) {
    if (checkCollision(other)) {
        if (dynamic_cast<const Obstacle*>(&other) && !hasBounced) {
            // Player bounces with slightly less speed than a jump
            vertSpeed = jumpSpeed * 0.85f;
            // Make sure player only bounces once
            hasBounced = true;
        } else {
            // Player pos is set so it won't phase through the grass
            pos.y = other.getTop() + size.y / 2;
            // Player has fallen to grass so verticle speed is set to 0
            vertSpeed = 0;
            // Game state changes to End screen
            return true;
        }
    }
    // The user will continue falling after hitting an obstacle
    moveY(velocity);
    vertSpeed += gravity;
    return false;
}

bool Player::hasPassed(const Obstacle& obst) const {
    if (getLeft() > obst.getLeft() && getLeft() > obst.getRight()) {
        return true;
    }
    return false;
}