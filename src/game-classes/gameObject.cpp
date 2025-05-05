//
// Created by Alexia Barnes on 5/1/25.
//

#include "gameObject.h"

GameObject::GameObject(Shader& shader, glm::vec2 pos, glm::vec2 size, color c) :
    shader(shader), pos(pos), size(size), fill(c) {}

GameObject::GameObject(GameObject const& other) :
    shader(other.shader), pos(other.pos), size(other.size), fill(other.fill) {}

// Setters
void GameObject::move(vec2 offset)         { pos += offset; }
void GameObject::moveX(float x)            { pos.x += x; }
void GameObject::moveY(float y)            { pos.y += y; }
void GameObject::setPos(vec2 pos)          { this->pos = pos; }
void GameObject::setPosX(float x)          { pos.x = x; }
void GameObject::setPosY(float y)          { pos.y = y; }

void GameObject::setColor(struct color c)    { fill = c; }
void GameObject::setColor(vec4 c)     { fill.vec = c; }
void GameObject::setColor(vec3 c)     { fill.vec = vec4(c, 1.0); }
void GameObject::setRed(float r)      { fill.red = r; }
void GameObject::setGreen(float g)    { fill.green = g; }
void GameObject::setBlue(float b)     { fill.blue = b; }
void GameObject::setOpacity(float a)  { fill.alpha = a; }

void GameObject::setSize(vec2 size) { this->size = size; }
void GameObject::setSizeX(float x)  { size.x = x; }
void GameObject::setSizeY(float y)  { size.y = y; }

void GameObject::changePos(vec2 deltaPos)        { pos += deltaPos; }
void GameObject::changeWidth(float deltaWidth)   { size.x += deltaWidth; }
void GameObject::changeHeight(float deltaHeight) { size.y += deltaHeight; }

// Getters
vec2 GameObject::getPos() const      { return pos; }
float GameObject::getPosX() const    { return pos.x; }
float GameObject::getPosY() const    { return pos.y; }
vec2 GameObject::getSize() const     { return size; }
float GameObject::getSizeX() const   { return size.x; }
float GameObject::getSizeY() const   { return size.x; }
vec3 GameObject::getColor3() const   { return {fill.red, fill.green, fill.blue}; }
vec4 GameObject::getColor4() const   { return fill.vec; }
float GameObject::getRed() const     { return fill.red; }
float GameObject::getGreen() const   { return fill.green; }
float GameObject::getBlue() const    { return fill.blue; }
float GameObject::getOpacity() const { return fill.alpha; }

float GameObject::getLeft() const        { return pos.x - (size.x / 2); }
float GameObject::getRight() const       { return pos.x + (size.x / 2); }
float GameObject::getTop() const         { return pos.y + (size.y / 2); }
float GameObject::getBottom() const      { return pos.y - (size.y / 2); }

bool GameObject::checkCollision(const GameObject& other) const {
    // There are only two cases when rectangles are *not* overlapping:
    //    1. when one is to the left of the other
    //    2. when one is above the other
    if (getLeft() > other.getRight() || getRight() < other.getLeft() ||
        getTop() < other.getBottom() || getBottom() > other.getTop()) {
        return false;
        }
    return true;
}

bool GameObject::isOverlappingPoint(const vec2& point) const {
    // A rectangle is overlapping a point if the point is within the shape's bounding box.
    if (point.x >= getLeft() && point.x <= getRight() &&
        point.y >= getBottom() && point.y <= getTop()) {
        return true;
        }
    return false;
}

void GameObject::update(float deltaTime) {}