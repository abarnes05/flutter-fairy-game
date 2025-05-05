//
// Created by Alexia Barnes on 5/1/25.
//

#include "player.h"

Player::Player(Shader & shader, vec2 pos, vec2 size, struct color color)
    : GameObject(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Player::Player(Player const& other) : GameObject(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Player::~Player() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
void Player::update(float deltaTime) {
    // Calculate velocity and gravity (framerate dependent)
    velocity = vertSpeed * deltaTime;
    gravity = fallingConstant * deltaTime;
}

bool Player::reactToCollision(const GameObject &other) {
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
    vertSpeed += grav
    return false;
}

bool Player::hasPassed(const Obstacle &obst) const {
    if (getLeft() > obst.getLeft() && getLeft() > obst.getRight()) {
        return true;
    }
    return false;
}