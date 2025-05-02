//
// Created by Alexia Barnes on 5/2/25.
//

#include "obstacle.h"
#include "player.h"

Obstacle::Obstacle(Shader & shader, vec2 pos, vec2 size, struct color color)
    : Shape(shader, pos, size, color) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Obstacle::Obstacle(Obstacle const& other) : Shape(other) {
    initVectors();
    initVAO();
    initVBO();
    initEBO();
}

Obstacle::~Obstacle() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
}

void Obstacle::draw() const {
    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

// TODO: Add texCoords vertices for texture compatibility
void Obstacle::initVectors() {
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