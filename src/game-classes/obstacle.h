//
// Created by Alexia Barnes on 5/2/25.
//

#ifndef OBSTACLE_H
#define OBSTACLE_H

#include "gameObject.h"
#include "../resources/shader.h"
#include <iostream>
using glm::vec2, glm::vec3;

// forward declaration, so Obstacle class can access Player objects
class Player;

class Obstacle : public GameObject {
private:
    /// @brief Initializes the vertices and indices of the square
    void initVectors() override;
public:
    bool wasPassed = false;

    /// @brief Construct a new Square object
    /// @details This constructor will call the InitRenderData function.
    /// @param shader The shader to use
    /// @param pos The position of the square
    /// @param size The size of the square
    /// @param color The color of the square
    Obstacle(Shader & shader, vec2 pos, vec2 size, struct color color);

    Obstacle(Obstacle const& other);

    /// @brief Destroy the Square object and delete it's VAO and VBO
    ~Obstacle();

    /// @brief Binds the VAO and calls the virtual draw function
    void draw() const override;
};

#endif //OBSTACLE_H
