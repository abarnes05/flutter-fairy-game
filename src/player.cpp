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
}

void Player::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// TODO: Add texCoords vertices for texture compatibility
void Player::initVectors() {
    this->vertices.insert(vertices.end(), {
        -0.5f, 0.5f,   // Top left
        0.5f, 0.5f,   // Top right
        -0.5f, -0.5f,  // Bottom left
        0.5f, -0.5f   // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}

bool Player::isOverlapping(const GameObject& other) const {
    return isOverlapping(*this, other);
}

bool Player::hasPassed(const Player& p1, const Obstacle& o2) {
    if (p1.getLeft() > g2.getLeft() && p1.getLeft() > g2.getRight()) {
        return true;
    }
    return false;
}

bool Player::hasPassed(const GameObject& other) const {
    return hasPassed(*this, other);
}