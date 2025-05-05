//
// Created by Alexia Barnes on 5/1/25.
//

#include "gameObject.h"

GameObject::GameObject(Shader &shader, glm::vec2 pos, glm::vec2 size, color c) :
    shader(shader), pos(pos), size(size), fill(c) {}

GameObject::GameObject(GameObject const& other) :
    shader(other.shader), pos(other.pos), size(other.size), fill(other.fill) {}

// Initialize VAO
unsigned int GameObject::initVAO() {
    glGenVertexArrays(1, &VAO); // Generate VAO
    glBindVertexArray(VAO); // Bind VAO
    return VAO;
}

// Initialize VBO
void GameObject::initVBO() {
    // Generate VBO, bind it to VAO, and copy vertices data into it
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    // Set the vertex attribute pointers (4 floats per vertex (x, y, z, w))
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); // Enable the vertex attribute at location 0
    glBindBuffer(GL_ARRAY_BUFFER, 0); // Unbind VBO
}

// Initialize EBO
void GameObject::initEBO() {
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(float), indices.data(), GL_STATIC_DRAW);
    // Don't unbind EBO because it's bound to VAO
}

void GameObject::setUniforms() const {
    // If you want to use a custom shader, you have to set it and call it's Use() function here.
    // Since we are using the same shader for all shapes, we can just set it once in the constructor.
    //this->shader.use();

    // Define the model matrix for the shape as a 4x4 identity matrix
    mat4 model = mat4(1.0f);
    // The model matrix is used to transform the vertices of the shape in relation to the world space.
    model = translate(model, vec3(pos, 1.0f));
    // The size of the shape is scaled by the model matrix to make the shape larger or smaller.
    model = scale(model, vec3(size, 1.0f));

    // TODO: Change to spriteColor instead of shapeColor
    // Set the model matrix and color uniform variables in the shader
    this->shader.setMatrix4("model", model);
    this->shader.setVector4f("shapeColor", fill.vec);
}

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

bool GameObject::checkCollision(const GameObject &other) const {
    // There are only two cases when rectangles are *not* overlapping:
    //    1. when one is to the left of the other
    //    2. when one is above the other
    if (getLeft() > other.getRight() || getRight() < other.getLeft() ||
        getTop() < other.getBottom() || getBottom() > other.getTop()) {
        return false;
        }
    return true;
}

bool GameObject::isOverlappingPoint(const vec2 &point) const {
    // A rectangle is overlapping a point if the point is within the shape's bounding box.
    if (point.x >= getLeft() && point.x <= getRight() &&
        point.y >= getBottom() && point.y <= getTop()) {
        return true;
        }
    return false;
}

void GameObject::update(float deltaTime) {}