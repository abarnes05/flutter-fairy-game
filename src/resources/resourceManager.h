#ifndef GRAPHICS_RESOURCEMANAGER_H
#define GRAPHICS_RESOURCEMANAGER_H

#include "shader.h"
#include "texture.h"

#include <map>
#include <iostream>

class ResourceManager {
public:
    /// @brief Default constructor
    ResourceManager() = default;
    /// @brief Default destructor
    /// @details Clears the shaders map and the textures map
    ~ResourceManager();

    /// @brief Calls loadShaderFromFile() and stores the shader in the shaders map
    /// @param vShaderFile The vertex shader file
    /// @param fShaderFile The fragment shader file
    /// @param gShaderFile The geometry shader file (optional)
    /// @param name Name used for the shader in the shaders map
    /// @return The shader that was loaded
    Shader loadShader(const char *vShaderFile, const char *fShaderFile, const char *gShaderFile, std::string name);

    /// @brief Returns a reference to the shader with the given name in the shaders map
    /// @param name The name of the shader
    /// @return The shader with the given name
    Shader& getShader(std::string name);

    /// @brief Calls loadTextureFromFile() and stores the texture in the textures map
    /// @param file The texture file
    /// @param alpha Bool value that represents whether the format of the texture is GL_RGB or GL_RGBA
    /// @param name Name used for the texture in the textures map
    /// @return The texture that was loaded
    Texture2D loadTexture(const char *file, bool alpha, string name);

    /// @brief Returns a reference to the texture with the given name in the textures map
    /// @param name The name of the texture
    /// @return The texture with the given name
    Texture2D& getTexture(std::string name);

     /// @brief Clears the shaders map and the textures map
    void clear();

private:
    /// @brief A map of shaders, with the key being the name of the shader
    std::map<std::string, Shader> shaders;

    /// @brief A map of textures, with the key being the name of the texture
    std::map<std::string, Texture2D> textures;

     /// @brief Loads and compiles a shader from a file
     /// @details This function is private because we only want to load shaders from within this class
     /// @param vShaderFile The vertex shader file
     /// @param fShaderFile The fragment shader file
     /// @param gShaderFile The geometry shader file (optional)
     /// @return The shader that was loaded
    Shader loadShaderFromFile(const char *vShaderFile, const char *fShaderFile, const char *gShaderFile=nullptr);

    /// @brief Loads and compiles a texture from a file
    /// @details This function is private because we only want to load textures from within this class
    /// @param file The texture file
    /// @param alpha Bool value that represents whether the format of the texture is GL_RGB or GL_RGBA
    /// @return The texture that was loaded
    Texture2D loadTextureFromFile(const char *file, bool alpha);
};

#endif //GRAPHICS_RESOURCEMANAGER_H
