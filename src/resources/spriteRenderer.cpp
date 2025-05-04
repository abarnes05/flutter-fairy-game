//
// Created by Alexia Barnes on 5/3/25.
//

#include "spriteRenderer.h"

SpriteRenderer::SpriteRenderer(Shader &shader)
{
    this->shader = shader;
    this->initRenderData();
}

SpriteRenderer::~SpriteRenderer()
{
    glDeleteVertexArrays(1, &this->quadVAO);
}

void SpriteRenderer::DrawSprite(Texture2D &texture, glm::vec2 position, glm::vec2 size, float rotate, glm::vec3 color)
{
    // Prepare transformations
    this->shader.use();

    // Define the model matrix for the shape as a 4x4 identity matrix
    mat4 model = mat4(1.0f);
    // The model matrix is used to transform the vertices of the shape in relation to the world space.
    model = translate(model, vec3(position, 1.0f));
    // The size of the shape is scaled by the model matrix to make the shape larger or smaller.
    model = scale(model, vec3(size, 1.0f));

    // Set the model matrix and color uniform variables in the shader
    this->shader.setMatrix4("model", model);
    this->shader.setVector3f("spriteColor", color);

    // Bind texture
    glActiveTexture(GL_TEXTURE0);
    texture.bind();

    // Draw
    glBindVertexArray(this->quadVAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT 0);
    glBindVertexArray(0);
}

void SpriteRenderer::initRenderData()
{
    // Configure VAO/VBO/EBO
    GLuint VBO, EBO;

    // Init vectors
    float vertices[] = {
        // pos (x, y)  // tex (z, w)
        -0.5f,  0.5f,  0.0f,  1.0f,   // Top left
         0.5f,  0.5f,  1.0f,  1.0f,   // Top right
        -0.5f, -0.5f,  0.0f,  0.0f,   // Bottom left
         0.5f, -0.5f,  1.0f,  0.0f    // Bottom right
    };

    unsigned int indices[] = {
        0, 1, 2, // First triangle
        1, 2, 3  // Second triangle
    };

    // Init VAO
    glGenVertexArrays(1, &this->quadVAO); // Generate VAO
    glBindVertexArray(this->quadVAO); // Bind VAO

    // Init VBO
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Init EBO
    glGenBuffers(1, &EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);
    // Don't unbind EBO because it's bound to VAO

    // Set the vertex attribute pointers (4 floats per vertex (x, y, z, w))
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0); // Enable the vertex attribute at location 0

    glBindBuffer(GL_ARRAY_BUFFER, 0); // Unbind VBO
    glBindVertexArray(0); // Unbind VAO
}