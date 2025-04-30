#ifndef GRAPHICS_ENGINE_H
#define GRAPHICS_ENGINE_H

#include <vector>
#include <memory>
#include <iostream>
#include <utility>
#include <string>
#include <GLFW/glfw3.h>
#include <cpr/cpr.h>
#include <imgui.h>
#include <nlohmann/json.hpp>

#include "shader/shaderManager.h"
#include "font/fontRenderer.h"
#include "shapes/Cloud.h"
#include "shapes/rect.h"
#include "shapes/shape.h"
#include "shapes/triangle.h"
#include "guiComponent.h"

using std::vector, std:: pair, std::unique_ptr, std::make_unique,
      glm::ortho, glm::mat4, glm::vec3, glm::vec4,
      cpr::Get, cpr::Post, cpr::Url, cpr::Response;
using json = nlohmann::json;

/**
 * @brief The Engine class.
 * @details The Engine class is responsible for initializing the GLFW window, loading shaders, and rendering the game state.
 */
class Engine {
private:
    /// @brief The actual GLFW window.
    GLFWwindow* window{};

    // Our state
    bool show_demo_window = true;
    bool show_another_window = false;
    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    /// @brief The width and height of the window.
    const unsigned int width = 1024, height = 768; // Window dimensions
    /// @brief The projection matrix
    const glm::mat4 projection = glm::ortho(0.0f, (float)width, 0.0f, (float)height);

    /// @brief Keyboard state (True if pressed, false if not pressed).
    /// @details Index this array with GLFW_KEY_{key} to get the state of a key.
    bool keys[1024];

    /// @brief Responsible for loading and storing all the shaders used in the project.
    /// @details Initialized in initShaders()
    unique_ptr<ShaderManager> shaderManager;

    /// @brief Responsible for rendering text on the screen.
    /// @details Initialized in initShaders()
    unique_ptr<FontRenderer> fontRenderer;

    // Shapes
    unique_ptr<Rect> user;
    unique_ptr<Rect> grass;
    vector<unique_ptr<Rect>> topObst;
    vector<unique_ptr<Rect>> bottomObst;
    vector<unique_ptr<Triangle>> mountains;
    vector<Cloud> clouds;
    unique_ptr<Rect> scoreBox;
    unique_ptr<Rect> leaderboardButton;
    unique_ptr<Rect> restartButton;

    // Shaders
    Shader shapeShader;
    Shader textShader;

    // Tracking variables
    double MouseX, MouseY;
    bool mousePressedLastFrame = false;
    bool userJumpedThisFrame = false;
    bool userJumpedLastFrame = false;
    bool hasBounced = false;
    bool shouldPopupOpen = false;
    bool shouldLeaderboardWindowOpen = false;
    int lastSubmittedScore = 0;

    // Physics variables
    float vertSpeed = 0.0f; // verticle speed
    float jumpSpeed = 350.0f; // verticle speed when jumping
    float fallingConstant = -1500.0f; // gravity (pulls user down)

    // Variables to hold the player name received from user input, and that player's score
    string playerName;
    int playerScore;
    vector<pair<string, int>> leaderboardData;

public:
    /// @brief Constructor for the Engine class.
    /// @details Initializes window and shaders.
    Engine();

    /// @brief Destructor for the Engine class.
    ~Engine();

    /// @brief Initializes the GLFW window.
    /// @return 0 if successful, -1 otherwise.
    unsigned int initWindow(bool debug = false);

    /// @brief Loads shaders from files and stores them in the shaderManager.
    /// @details Renderers are initialized here.
    void initShaders();

    /// @brief Initializes the shapes to be rendered.
    void initShapes();

    /// @brief Processes input from the user.
    /// @details (e.g. keyboard input, mouse input, etc.)
    void processInput();

    /// @brief Updates the game state.
    /// @details (e.g. collision detection, delta time, etc.)
    void update();

    /// @brief Renders the game state.
    /// @details Displays/renders objects on the screen.
    void render();

    bool postDataToServer(const string& playerName, int playerScore);
    void getDataFromServer();

    /* deltaTime variables */
    float deltaTime = 0.0f; // Time between current frame and last frame
    float lastFrame = 0.0f; // Time of last frame (used to calculate deltaTime)

    /// @brief Returns true if the window should close.
    /// @details (Wrapper for glfwWindowShouldClose()).
    /// @return true if the window should close
    /// @return false if the window should not close
    bool shouldClose();

    /// Projection matrix used for 2D rendering (orthographic projection).
    /// We don't have to change this matrix since the screen size never changes.
    /// OpenGL uses the projection matrix to map the 3D scene to a 2D viewport.
    /// The projection matrix transforms coordinates in the camera space into normalized device coordinates (view space to clip space).

    /// @note The projection matrix is used in the vertex shader.
    // 4th quadrant
    const mat4 PROJECTION = ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height), -1.0f, 1.0f);
    // 1st quadrant
        // mat4 PROJECTION = ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height));

    /// @brief Debug function to check for OpenGL errors.
    GLenum glCheckError_(const char *file, int line);
    /// @brief Macro for glCheckError_ function. Used for debugging.
    #define glCheckError() glCheckError_(__FILE__, __LINE__)
};

#endif //GRAPHICS_ENGINE_H
