//
// Created by Alexia Barnes on 5/2/25.
//

#include "obstacle.h"
#include "player.h"

Obstacle::Obstacle(Shader & shader, vec2 pos, vec2 size, struct color color)
    : GameObject(shader, pos, size, color) {

}

Obstacle::Obstacle(Obstacle const& other) : GameObject(other) {

}

Obstacle::~Obstacle() {

}