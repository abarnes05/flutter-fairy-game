//
// Created by Alexia Barnes on 5/1/25.
//

#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

#include "glm/glm.hpp"
#include <vector>
#include "../resources/shader.h"
#include "../resources/texture.h"
#include "../resources/spriteRenderer.h"

using std::vector, glm::vec2, glm::vec3, glm::vec4, glm::mat4, glm::translate, glm::scale;

class GameObject {
    public:
        /// @brief Construct a new GameObject object
        /// @param shader The shader to use for rendering
        /// @param pos The position of the game object
        /// @param size The size of the game object
        /// @param color The color of the game object (optional defaults to white)
        GameObject(Texture2D& texture, Shader& shader, vec2 pos, vec2 size, vec3 color = vec3(1.0f));

        /// @brief Copy constructor for GameObject
        GameObject(GameObject const& other);

        /// @brief Destroy the GameObject object
        virtual ~GameObject() = default;

        void draw(SpriteRenderer& spriteRenderer);

        // --------------------------------------------------------
        // Collision functions
        // --------------------------------------------------------
        bool checkCollision(const GameObject& other) const;
        bool isOverlappingPoint(const vec2& point) const;

        // --------------------------------------------------------
        // Getters
        // --------------------------------------------------------
        // Position/Movement Functions
        float getPosX() const;
        float getPosY() const;
        vec2 getPos() const;
        float getLeft() const;
        float getRight() const;
        float getTop() const;
        float getBottom() const;

        // Size Functions
        vec2 getSize() const;
        float getSizeX() const;
        float getSizeY() const;

        // Velocity Functions
        vec2 getVelocity() const;

        // Change Functions (add/sub to current value)
        void changePos(vec2 deltaPos);
        void changeWidth(float deltaWidth);
        void changeHeight(float deltaHeight);

        // --------------------------------------------------------
        // Setters
        // --------------------------------------------------------
        // Position
        void setPos(vec2 pos);
        void setPosX(float x);
        void setPosY(float y);

        // Movement Setters (add/sub to current value)
        void move(vec2 offset);
        void moveX(float x);
        void moveY(float y);

        // Size
        void setSize(vec2 size);
        void setSizeX(float x);
        void setSizeY(float y);

        // Change Functions
        void update(float deltaTime);

protected:
        Texture2D& texture;

        /// @brief Shader used to draw all abstract game objects.
        /// @note This will need to be a pointer for custom shaders.
        Shader& shader;

        /// @brief The position of the game object
        vec2 pos;

        /// @brief The size of the shape
        vec2 size;

        /// @brief The spriteColor of the game object
        vec3 color;
};

#endif //GAMEOBJECT_H
