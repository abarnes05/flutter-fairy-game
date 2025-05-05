//
// Created by Alexia Barnes on 5/2/25.
//

#include "obstacle.h"
#include "player.h"

Obstacle::Obstacle(Texture2D& texture, Shader& shader, vec2 pos, vec2 size, vec3 color)
    : GameObject(texture, shader, pos, size, color) {}

Obstacle::Obstacle(Obstacle const& other) : GameObject(other) {}

Obstacle::~Obstacle() {}