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

void Player::initVectors() {
    this->vertices.insert(vertices.end(), {
        // pos (x, y)  // tex (z, w)
        -0.5f,  0.5f,  0.0f,  1.0f,   // Top left
         0.5f,  0.5f,  1.0f,  1.0f,   // Top right
        -0.5f, -0.5f,  0.0f,  0.0f,   // Bottom left
         0.5f, -0.5f,  1.0f,  0.0f    // Bottom right
    });

    this->indices.insert(indices.end(), {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    });
}

}

bool Player::hasPassed(const Obstacle &obst) const {
    if (getLeft() > obst.getLeft() && getLeft() > obst.getRight()) {
        return true;
    }
    return false;
}