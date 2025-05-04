//
// Created by Alexia Barnes on 5/3/25.
//

#ifndef SPRITERENDERER_H
#define SPRITERENDERER_H

#include "resourceManager.h"
#include "shader.h"
#include "texture.h"

using glm::vec2, glm::vec3, glm::vec4, glm::mat4, glm::translate, glm::scale;

/**
 * @brief A font renderer
 * @details This class is used to render text using a font
 */
class SpriteRenderer {
public:
    /**
     * @brief Construct a new Sprite Renderer object
     * @details This constructor will call the font constructor and initialize the render data
     *
     * @param shader The shader to use
     */
    SpriteRenderer(Shader& shader);

    /**
     * @brief Destroy the Sprite Renderer object
     * @details destroys the VAO and VBO associated with the sprite renderer
     */
    ~SpriteRenderer();

    /**
     * @brief Renders a defined quad textured with given sprite
     *
     * @param texture The texture to render
     * @param position The position of the sprite
     * @param size The size of the sprite
     * @param color The color of the sprite
     */
    void renderSprite(Texture2D texture, glm::vec2 position, glm::vec2 size = glm::vec2(10.0f, 10.0f), glm::vec3 color = glm::vec3(1.0f));

private:
    /**
     * @brief The shader to use
     */
    Shader shader;

    /**
     * @brief The VAO associated with the sprite renderer
     */
    GLuint quadVAO;

    /**
     * @brief Initializes and configures the quad's buffer and vertex attributes
     */
    void initRenderData();
};

#endif //SPRITERENDERER_H
