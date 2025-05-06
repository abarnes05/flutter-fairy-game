//
// Created by Alexia Barnes on 5/1/25.
//

#ifndef PLAYER_H
#define PLAYER_H

#include "gameObject.h"
#include "obstacle.h"
#include "../resources/shader.h"
#include <iostream>
using glm::vec2, glm::vec3;



class Player : public GameObject {
private:

public:
    // // Variables to keep track of score
    // int scoreCount = 0;
    // int bestScore = 0;
    // int lastSubmittedScore = 0;

    // Physics variables
    float velocity = 0.0f;
    float gravity = 0.0f;
    float vertSpeed = 0.0f; // verticle speed
    float jumpSpeed = 350.0f; // verticle speed when jumping
    float fallingConstant = -1500.0f; // gravity (pulls user down)

    bool hasBounced = false;

    /// @brief Construct a new Square object
    /// @details This constructor will call the InitRenderData function.
    /// @param shader The shader to use
    /// @param pos The position of the square
    /// @param size The size of the square
    /// @param color The color of the square
    Player(Texture2D& texture, Shader& shader, vec2 pos, vec2 size, vec3 color = vec3(1.0f));

    Player(Player const& other);

    /// @brief Destroy the Square object and delete it's VAO and VBO
    ~Player();

    void update(float deltaTime);

    void reset(float width, float height);

    bool reactToCollision(const GameObject& other);

    bool hasPassed(const Obstacle& other) const;
};

#endif //PLAYER_H
