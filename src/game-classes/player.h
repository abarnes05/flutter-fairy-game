//
// Created by Alexia Barnes on 5/1/25.
//

#ifndef PLAYER_H
#define PLAYER_H

#include "gameObject.h"
#include "../resources/shader.h"
#include <iostream>
using glm::vec2, glm::vec3;

// forward declaration, so Player class can access Obstacle objects
class Obstacle;

class Player : public GameObject {
private:
    // Variables to keep track of score
    int scoreCount = 0;
    int bestScore = 0;
    int lastSubmittedScore = 0;

    // Physics variables
    float velocity = 0.0f;
    float gravity = 0.0f;
    float vertSpeed = 0.0f; // verticle speed
    float jumpSpeed = 350.0f; // verticle speed when jumping
    float fallingConstant = -1500.0f; // gravity (pulls user down)

    bool hasBounced = false;

public:

    /// @brief Construct a new Square object
    /// @details This constructor will call the InitRenderData function.
    /// @param shader The shader to use
    /// @param pos The position of the square
    /// @param size The size of the square
    /// @param color The color of the square
    Rect(Shader & shader, vec2 pos, vec2 size, struct color color);

    Rect(Rect const& other);

    /// @brief Destroy the Square object and delete it's VAO and VBO
    ~Rect();

    /// @brief Binds the VAO and calls the virtual draw function
    void draw() const override;

    float getLeft() const override;
    float getRight() const override;
    float getTop() const override;
    float getBottom() const override;

    static bool isOverlapping(const Rect &r1, const Rect &r2);
    bool isOverlapping(const Rect &other) const;
    bool isOverlapping(const Shape &other) const override;

    bool hasPassed(const Obstacle &other) const;
};

#endif //PLAYER_H
