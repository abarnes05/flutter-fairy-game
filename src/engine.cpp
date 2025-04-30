#include "engine.h"
#include <cstdlib>
#include <ctime>

// Game state screens
enum state {start, play, lose, end, leaderboard};
state screen;

// Variables to keep track of score
int scoreCount = 0;
int bestScore = 0;

const color skyBlue(135/255.0, 206/255.0, 250/255.0);
const color grassGreen(26/255.0, 176/255.0, 56/255.0);
const color darkGreen(27/255.0, 81/255.0, 45/255.0);
const color white(1, 1, 1);
const color brickRed(201/255.0, 20/255.0, 20/255.0);
const color darkBlue(1/255.0, 110/255.0, 214/255.0);
const color black(0, 0, 0);
const color magenta(1, 0, 1);
const color lightGreen(144/255.0, 238/255.0, 144/255.0);
const color sageGreen(103/255.0, 146/255.0, 103/255.0);
const color lightPink(1, 183/255.0, 206/255.0);

// Colors
color originalFill, hoverFill, pressFill;

Engine::Engine() : keys() {
    this->initWindow();
    this->initShaders();
    this->initShapes();

    originalFill = {1, 0, 1, 1};
    hoverFill.vec = originalFill.vec + vec4{0.5, 0.5, 0.5, 0};
    pressFill.vec = originalFill.vec - vec4{0.5, 0.5, 0.5, 0};
}

Engine::~Engine() {}

unsigned int Engine::initWindow(bool debug) {
    // GLFW: Initialize and configure
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_COCOA_RETINA_FRAMEBUFFER, GLFW_FALSE);
#endif
    glfwWindowHint(GLFW_RESIZABLE, false);

    window = glfwCreateWindow(width, height, "engine", nullptr, nullptr);
    glfwMakeContextCurrent(window);

    // GLAD: Load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        return -1;
    }

    // OpenGL: Configuration
    glViewport(0, 0, width, height);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glfwSwapInterval(1);

    // Dear ImGui: Setup context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.FontGlobalScale = 1.3f;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Dear ImGui: Setup style
    ImGui::StyleColorsLight();
    GuiComponent::setupCustomStyle();

    // Dear ImGui: Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    return 0;
}

void Engine::initShaders() {
    // Load shader manager
    shaderManager = make_unique<ShaderManager>();

    // Load shader into shader manager and retrieve it
    shapeShader = this->shaderManager->loadShader("../res/shaders/shape.vert", "../res/shaders/shape.frag",  nullptr, "shape");

    // Configure text shader and renderer
    textShader = shaderManager->loadShader("../res/shaders/text.vert", "../res/shaders/text.frag", nullptr, "text");
    fontRenderer = make_unique<FontRenderer>(shaderManager->getShader("text"), "../res/fonts/MxPlus_IBM_BIOS.ttf", 24);

    // Set uniforms that never change
    textShader.setVector2f("vertex", vec4(100, 100, .5, .5));
    shapeShader.use();
    shapeShader.setMatrix4("projection", this->PROJECTION);
}

void Engine::initShapes() {
    // Init user
    user = make_unique<Rect>(shapeShader, vec2(width/2, height/2), vec2(64, 64), white);

    // Init grass
    grass = make_unique<Rect>(shapeShader, vec2(width/2, 100/2), vec2(width, 100), lightGreen);

    // Init mountains
    mountains.push_back(make_unique<Triangle>(shapeShader, vec2(width/4, 300), vec2(width, 400), darkGreen));
    mountains.push_back(make_unique<Triangle>(shapeShader, vec2(2*width/3, 300), vec2(width, 500), darkGreen));

    // Init clouds
    clouds.push_back(Cloud(shapeShader, vec2(200, 500)));
    clouds.push_back(Cloud(shapeShader, vec2(400, 520)));
    clouds.push_back(Cloud(shapeShader, vec2(325, 480)));

    // Init end screen components
    leaderboardButton = make_unique<Rect>(shapeShader, vec2{width/2,height/2 - 15}, vec2{230, 50}, magenta);
    restartButton = make_unique<Rect>(shapeShader, vec2{width/2,height/2 - 90}, vec2{150, 50}, magenta);
    scoreBox = make_unique<Rect>(shapeShader, vec2{width/2,height/2 + 130}, vec2{150, 200}, color{144/255.0, 238/255.0, 144/255.0, 1});

    // Init top and bottom obstacles
    float gapHeight = 300.0f;
    int totalObstWidth = 0;
    vec2 topObstSize;
    vec2 bottomObstSize;
    srand(time(0));
    while (totalObstWidth < width + 500) {
        // Top obstacle height between 50-300
        topObstSize.y = rand() % 301 + 50;
        // Top obstacle width
        topObstSize.x = 80;
        // Push top obstacles to vector
        topObst.push_back(make_unique<Rect>(shapeShader,
                                               vec2(totalObstWidth + (topObstSize.x / 2.0) + 1000, // this line makes the obstacles start off-screen
                                                    (height - topObstSize.y / 2.0)),
                                               topObstSize, lightPink));
        // Bottom obstacle width
        bottomObstSize.x = 80;
        // Bottom obstacle height based off of top obstacle height
        bottomObstSize.y = height - topObstSize.y - gapHeight;
        // Push bottom obstacles to vector
        bottomObst.push_back(make_unique<Rect>(shapeShader,
                                               vec2(totalObstWidth + (bottomObstSize.x / 2.0) + 1000, // this line makes the obstacles start off-screen
                                                    ((bottomObstSize.y / 2.0) + 100)),
                                               bottomObstSize, lightPink));
        // The width between each obstacle
        totalObstWidth += topObstSize.x + 200;
    }
}

void Engine::processInput() {
    glfwPollEvents();

    // Poll and handle events (inputs, window resize, etc.)
    // You can read the io.WantCaptureMouse, io.WantCaptureKeyboard flags to tell if dear imgui wants to use your inputs.
    // - When io.WantCaptureMouse is true, do not dispatch mouse input data to your main application, or clear/overwrite your copy of the mouse data.
    // - When io.WantCaptureKeyboard is true, do not dispatch keyboard input data to your main application, or clear/overwrite your copy of the keyboard data.
    // Generally you may always pass all inputs to dear imgui, and hide them from your application based on those two flags.

    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // 1. Show the big demo window (Most of the sample code is in ImGui::ShowDemoWindow()! You can browse its code to learn more about Dear ImGui!).
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);

    // 2. Show a simple window that we create ourselves. We use a Begin/End pair to create a named window.
    {
        static float f = 0.0f;
        static int counter = 0;
        ImGuiIO& io = ImGui::GetIO(); (void)io;

        ImGui::Begin("Hello, world!");                          // Create a window called "Hello, world!" and append into it.

        ImGui::Text("This is some useful text.");               // Display some text (you can use a format strings too)
        ImGui::Checkbox("Demo Window", &show_demo_window);      // Edit bools storing our window open/close state


        ImGui::SliderFloat("float", &f, 0.0f, 1.0f);            // Edit 1 float using a slider from 0.0f to 1.0f
        ImGui::ColorEdit3("clear color", (float*)&clear_color); // Edit 3 floats representing a color

        if (ImGui::Button("Button"))                            // Buttons return true when clicked (most widgets return true when edited/activated)
            counter++;
        ImGui::SameLine();
        ImGui::Text("counter = %d", counter);

        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)", 1000.0f / io.Framerate, io.Framerate);
        ImGui::End();
    }


    // Set keys to true if pressed, false if released
    for (int key = 0; key < 1024; ++key) {
        if (glfwGetKey(window, key) == GLFW_PRESS)
            keys[key] = true;
        else if (glfwGetKey(window, key) == GLFW_RELEASE)
            keys[key] = false;
    }

    // Close window if escape key is pressed
    if (keys[GLFW_KEY_ESCAPE])
        glfwSetWindowShouldClose(window, true);

    // Mouse position saved to check for collisions
    glfwGetCursorPos(window, &MouseX, &MouseY);

    // Mouse position is inverted because the origin of the window is in the top left corner
    MouseY = height - MouseY; // invert y-axis of mouse position
    bool rButtonOverlapsMouse = restartButton->isOverlappingPoint(*restartButton, vec2(MouseX, MouseY));
    bool lButtonOverlapsMouse = leaderboardButton->isOverlappingPoint(*leaderboardButton, vec2(MouseX, MouseY));

    // Variables to keep track of whether the user clicked the mouse or jumped
    bool mousePressed = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    bool userPressedJump = mousePressed || glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;

    // Process input differently depending on game state
    if (screen == start) {
        // Start the game when user clicks the mouse or presses space
        if (mousePressed || keys[GLFW_KEY_SPACE]) {
            screen = play;
        }
    }
    else if (screen == end) {
        // If user hovers over restart button, highlight; if they click, reset game back to start screen
        if (rButtonOverlapsMouse) {
            restartButton->setColor(hoverFill);
            if (mousePressed) {
                restartButton->setColor(pressFill);
            }
            if (mousePressedLastFrame && !mousePressed) {
                screen = start;
            }
        }
        // If user hovers over leaderboard button, highlight; if they click, game state switches to leaderboard screen
        else if (lButtonOverlapsMouse) {
            leaderboardButton->setColor(hoverFill);
            if (mousePressed) {
                leaderboardButton->setColor(pressFill);
            }
            // If user presses "ADD TO LEADERBOARD" button, game state switches to leaderboard and popup opens
            if (mousePressedLastFrame && !mousePressed) {
                shouldPopupOpen = true;
                screen = leaderboard;
            }
        }
        else {
            restartButton->setColor(originalFill);
            leaderboardButton->setColor(originalFill);
        }
    }
    // After user clicks leaderboard button
    else if (screen == leaderboard) {
        // Set buttons back to their original color and stop detecting user input for them
        restartButton->setColor(originalFill);
        leaderboardButton->setColor(originalFill);

        // Always center this window when appearing
        ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(600, 200), ImGuiCond_Appearing);

        // GuiComponent playerNameInputBox(600, 145);
        // if (!playerNameInputBox.createPopUp()) {
        //     screen = end;
        // }

        // Stop popup from reopening every frame (so buttons can close popup)
        if (shouldPopupOpen) {
            ImGui::OpenPopup("Player Name?");
            shouldPopupOpen = false;
        }

        // Create modal popup (user input box) for the user to enter their name
        if (ImGui::BeginPopupModal("Player Name?", NULL, 0))
        {
            ImGui::Text("To add your score to the leaderboard, enter your name below :)");
            ImGui::Text("* must enter at least 1 char to submit");

            struct TextFilters {
                // Modify character input by altering 'data->Eventchar' (ImGuiInputTextFlags_CallbackCharFilter callback)
                static int FilterCasingSwap(ImGuiInputTextCallbackData* data)
                {
                    if (data->EventChar >= 'a' && data->EventChar <= 'z') {
                        data->EventChar -= 'a' - 'A'; // Lowercase becomes uppercase
                    }
                    return 0;
                }
            };

            // Make input box border black
            ImVec4 borderColor = {0.0f, 0.0f, 0.0f, 1.0f};
            float borderThickness = 1.0f;
            ImGui::PushStyleColor(ImGuiCol_Border, borderColor);
            ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, borderThickness);

            // Make input box the width of the window minus the padding
            float popupWidth = ImGui::GetWindowSize().x;
            ImGui::PushItemWidth(popupWidth - ImGui::GetStyle().WindowPadding.x * 2);

            // User input box only accepts 3 characters w/ no blank spaces, changes lowercase to uppercase
            static char buf4[4] = "";
            ImGui::InputText("##source", buf4, IM_ARRAYSIZE(buf4), ImGuiInputTextFlags_CharsUppercase | ImGuiInputTextFlags_CharsNoBlank);
            // Remove temporary style changes from the stack
            ImGui::PopStyleColor(1);
            ImGui::PopStyleVar(1);
            ImGui::PopItemWidth();

            // Calculate center alignment of a group of two buttons
            ImVec2 buttonSize = ImVec2(120, 0);
            float groupWidth = buttonSize.x * 2 + 50; // Two buttons + spacing
            float centerGroup = (popupWidth - groupWidth) / 2;
            // Move cursor to centered X before drawing the real group
            ImGui::SetCursorPosX(centerGroup);

            // Create group of two buttons centered under the input box
            ImGui::BeginGroup();
            if (ImGui::Button("Submit", ImVec2(120, 0))) {
                // If user clicked "Submit" button and their score is valid, submit their score and store entries from the database leaderboard table in a vector
                if (strlen(buf4) > 0 && scoreCount > lastSubmittedScore) {
                    lastSubmittedScore = scoreCount;
                    playerName = buf4;
                    postDataToServer(playerName, scoreCount);
                    getDataFromServer();
                    shouldLeaderboardWindowOpen = true;
                    ImGui::CloseCurrentPopup();
                }
                // If their score is invalid, open a popup which explains why they can't submit their score
                else {
                    ImGui::SetNextWindowSize(ImVec2(250, 150), ImGuiCond_Appearing);
                    ImGui::OpenPopup("Try again");
                }
            }
            ImGui::SameLine();

            // Create popup explaining why user can't submit their score
            if (ImGui::BeginPopup("Try again"))
            {
                ImGui::TextWrapped("Must enter a score that is greater than 0 or your previous submitted score.");
                ImGui::EndPopup();
            }
            ImGui::SetItemDefaultFocus();
            ImGui::SameLine(0, ImGui::GetStyle().ItemInnerSpacing.x + 50);

            // If user presses "Cancel" button, close popup and bring them back to the end screen
            if (ImGui::Button("Cancel", ImVec2(120, 0))) {
                ImGui::CloseCurrentPopup();
                screen = end;
            }
            ImGui::EndGroup();
            ImGui::EndPopup();
        }

        // Create Leaderboard Window
        if (shouldLeaderboardWindowOpen) {
            // Always center this window when appearing
            ImVec2 center = ImGui::GetMainViewport()->GetCenter();
            ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
            ImGui::SetNextWindowSize(ImVec2(600, 405), ImGuiCond_Appearing);
            // Make font size bigger
            ImGuiIO& io = ImGui::GetIO(); (void)io;
            io.FontGlobalScale = 1.7f;

            // Create table to hold the leaderboard entries
            ImGui::Begin("Leaderboard", NULL, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
            if (ImGui::BeginTable("Leaderboard", 3, ImGuiTableFlags_Borders))
            {
                // Create column headers
                ImGui::TableSetupColumn("Rank");
                ImGui::TableSetupColumn("Player");
                ImGui::TableSetupColumn("Score");
                ImGui::TableHeadersRow();

                // Populate 1st column w/ player rank (1-10), 2nd column w/ player names, and 3rd column w/ player scores
                int playerRank = 1;
                for (const auto& entry : leaderboardData) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%d", playerRank++);
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%s", entry.first.c_str());
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("%d", entry.second);
                }
                ImGui::EndTable();
            }

            // Create "Back" button which brings user back to the end screen
            float centerButton = (ImGui::GetWindowWidth() - 120) / 2;
            ImGui::SetCursorPosX(centerButton);
            if (ImGui::Button("Back", ImVec2(120, 0))) {
                // Reset variable so user can open the leaderboard again
                shouldLeaderboardWindowOpen = false;
                screen = end;
                // Reset font size just in case user input box pops up again
                io.FontGlobalScale = 1.3f;
            }
            ImGui::End();
        }
    }
    // Save mousePressed and userJumped for next frame
    mousePressedLastFrame = mousePressed;
    userJumpedThisFrame = userPressedJump && !userJumpedLastFrame;
    userJumpedLastFrame = userPressedJump;
}

// TODO: Figure out how to make obstacles move faster over time
void Engine::update() {
    // Calculate delta time
    float currentFrame = glfwGetTime();
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;
    // Calculate velocity and gravity (framerate dependent)
    float velocity = vertSpeed * deltaTime;
    float gravity = fallingConstant * deltaTime;

    // Update code differently depending on game state
    if (screen == start) {
        // Update clouds
        for (Cloud& c : clouds) {
            c.moveXWithinBounds(-1, width);
        }
        // Reset user position after restarting game
        user->setPos(vec2(width/2, height/2));
        // Reset user bounced variable
        hasBounced = false;
        // Reset score
        scoreCount = 0;

        float startPosX = width + 200;
        float gapWidth = 280.0f;
        // Reset obstacles
        for (int i = 0; i < topObst.size(); ++i) {
            // Top obstacles
            topObst[i]->setPosX(startPosX + i * gapWidth);
            // Reset each obstacle's wasPassed value after their position is reset
            topObst[i]->wasPassed = false;
            // Bottom obstacles
            bottomObst[i]->setPosX(startPosX + i * gapWidth);
        }
    }
    else if (screen == play) {
        // Update user
        if (userJumpedThisFrame) {
            vertSpeed = jumpSpeed; // verticle speed when the user is jumping
        }
        user->moveY(velocity); // update user's verticle position by adding the velocity
        vertSpeed += gravity; // verticle speed is constantly being decreased by force of gravity

        // Update clouds
        for (Cloud& c : clouds) {
            c.moveXWithinBounds(-1, width);
        }

        // Update top obstacles
        for (int i = 0; i < topObst.size(); ++i) {
            // Increase score one time after user successfully passes under top obstacle
            if (!topObst[i]->wasPassed && user->hasPassed(*topObst[i])) {
                scoreCount++;
                topObst[i]->wasPassed = true;
            }
            // Move all the obstacles to the left
            topObst[i]->moveX(-1.25);
            // If an obstacle has moved off the screen
            if (topObst[i]->getPosX() < -(topObst[i]->getSize().x/2)) {
                // Set it to the right of the screen so that it passes through again
                int buildingOnLeft = (topObst[i] == topObst[0]) ? topObst.size()-1 : i - 1;
                topObst[i]->setPosX(topObst[buildingOnLeft]->getPosX() + topObst[buildingOnLeft]->getSize().x/2 + topObst[i]->getSize().x/2 + 200);
                // Reset each obstacle's wasPassed value after they move off-screen, since they're being recycled
                topObst[i]->wasPassed = false;
            }
        }

        // Update bottom obstacles
        for (int i = 0; i < bottomObst.size(); ++i) {
            // Move all the obstacles to the left
            bottomObst[i]->moveX(-1.25);
            // If an obstacle has moved off the screen
            if (bottomObst[i]->getPosX() < -(bottomObst[i]->getSize().x/2)) {
                // Set it to the right of the screen so that it passes through again
                int buildingOnLeft = (bottomObst[i] == bottomObst[0]) ? bottomObst.size()-1 : i - 1;
                bottomObst[i]->setPosX(bottomObst[buildingOnLeft]->getPosX() + bottomObst[buildingOnLeft]->getSize().x/2 + bottomObst[i]->getSize().x/2 + 200);
            }
        }

        // Collision detection for top obstacles
        for (const unique_ptr<Rect>& o : topObst) {
            // End game if user collides with top obstacles
            if (o->isOverlapping(*user)) {
                screen = lose;
            }
        }

        // Collision detection for bottom obstacles
        for (const unique_ptr<Rect>& o : bottomObst) {
            // End game if user collides with bottom obstacles
            if (o->isOverlapping(*user)) {
                screen = lose;
            }
        }

        // Collision detection for grass, end game if user collides with grass
        if (grass->isOverlapping(*user)) {
            screen = lose;
        }
    }
    else if (screen == lose) {
        // Check for high score
        if (scoreCount > bestScore) {
            bestScore = scoreCount;
        }

        // If user has collided with the grass, it stops on top of the grass
        if (grass->isOverlapping(*user)) {
            // User pos is set so it won't phase through the grass
            user->setPosY(grass->getTop() + (user->getSizeY() / 2));
            // User has fallen to grass so verticle speed is set to 0
            vertSpeed = 0;
            screen = end;
        }

        // If the user has hit a bottom obstacle, it will bounce off of it before falling to grass
        for (const unique_ptr<Rect>& o : bottomObst) {
            if (o->isOverlapping(*user) && !hasBounced) {
                // User bounces with slightly less speed than a jump
                vertSpeed = jumpSpeed * 0.85f;
                // Make sure user only bounces once
                hasBounced = true;
                // Don't need to check other obstacles if user bounced
                break;
            }
        }
        // The user will continue falling after hitting an obstacle
        vertSpeed += gravity;
        user->moveY(velocity);
    }
}

// TODO: Figure out how to add pixel art to all shapes
void Engine::render() {
    glClearColor(skyBlue.red,skyBlue.green, skyBlue.blue, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Render differently depending on game state
    switch (screen) {
        case start: {
            // Set shader to draw shapes
            shapeShader.use();

            // Draw mountains
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            // Draw clouds
            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            // Draw grass
            grass->setUniforms();
            grass->draw();

            // Draw obstacles
            for (const unique_ptr<Rect>& o : topObst) {
                o->setUniforms();
                o->draw();
            }
            for (const unique_ptr<Rect>& o : bottomObst) {
                o->setUniforms();
                o->draw();
            }

            // Draw user
            user->setUniforms();
            user->draw();

            // Draw game title
            string message = "Flutter Fairy!";
            // (12 * message.length()) is the offset to center text. 12 pixels is the width of each character scaled by 1.
            this->fontRenderer->renderText(message, width/2 - (12 * message.length()), 600, projection, 1, vec3{1, 1, 1});

            break;
        }
        case play: {
            shapeShader.use();

            // Draw mountains
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            // Draw clouds
            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            // Draw grass
            grass->setUniforms();
            grass->draw();

            // Draw obstacles
            for (const unique_ptr<Rect>& o : topObst) {
                o->setUniforms();
                o->draw();
            }
            for (const unique_ptr<Rect>& o : bottomObst) {
                o->setUniforms();
                o->draw();
            }

            // Draw user
            user->setUniforms();
            user->draw();

            // Draw score
            string score = "Score: " + std::to_string(scoreCount);
            this->fontRenderer->renderText(score, width/2 - (12 * score.length()), 30, projection, 1, vec3{1, 1, 1});

            break;
        }
        case lose: {
            shapeShader.use();

            // Draw mountains
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            // Draw clouds
            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            // Draw grass
            grass->setUniforms();
            grass->draw();

            // Draw obstacles
            for (const unique_ptr<Rect>& o : topObst) {
                o->setUniforms();
                o->draw();
            }
            for (const unique_ptr<Rect>& o : bottomObst) {
                o->setUniforms();
                o->draw();
            }

            // Draw user
            user->setUniforms();
            user->draw();

            // Draw score
            string score = "Score: " + std::to_string(scoreCount);
            this->fontRenderer->renderText(score, width/2 - (12 * score.length()), 30, projection, 1, vec3{1, 1, 1});

            break;
        }
        case end: {
            shapeShader.use();

            // Draw mountains
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            // Draw clouds
            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            // Draw grass
            grass->setUniforms();
            grass->draw();

            // Draw obstacles
            for (const unique_ptr<Rect>& o : topObst) {
                o->setUniforms();
                o->draw();
            }
            for (const unique_ptr<Rect>& o : bottomObst) {
                o->setUniforms();
                o->draw();
            }

            // Draw user
            user->setUniforms();
            user->draw();

            // Draw rectangle shape for the score box
            scoreBox->setUniforms();
            scoreBox->draw();
            // Draw leaderboard button
            leaderboardButton->setUniforms();
            leaderboardButton->draw();
            // Draw restart button
            restartButton->setUniforms();
            restartButton->draw();

            // Render score font on top of box
            string scoreMessage = "SCORE";
            string score = std::to_string(scoreCount);
            this->fontRenderer->renderText(scoreMessage, width/2 - (12 * scoreMessage.length()), scoreBox->getPosY() + scoreBox->getSizeY()/2 - 10, projection, 1, vec3{1, 1, 1});
            this->fontRenderer->renderText(score, width/2 - (12 * score.length()), (scoreBox->getPosY() + scoreBox->getSizeY()/2) - 50, projection, 1, vec3{1, 1, 1});
            // Render best score font on top of box
            string bestMessage = "BEST";
            string best = std::to_string(bestScore);
            this->fontRenderer->renderText(bestMessage, width/2 - (12 * bestMessage.length()), scoreBox->getPosY() + scoreBox->getSizeY()/2 - 120, projection, 1, vec3{1, 1, 1});
            this->fontRenderer->renderText(best, width/2 - (12 * best.length()), (scoreBox->getPosY() + scoreBox->getSizeY()/2) - 160, projection, 1, vec3{1, 1, 1});
            // Render restart button font on top of button
            string leaderboard = "ADD TO LEADERBOARD";
            fontRenderer->renderText(leaderboard, width/2 - (12 * leaderboard.length() * 0.5), leaderboardButton->getPosY() - 5, projection, 0.5, vec3{1, 1, 1});
            // Render restart button font on top of button
            string restart = "RESTART";
            fontRenderer->renderText(restart, width/2 - (12 * restart.length() * 0.5), restartButton->getPosY() - 5, projection, 0.5, vec3{1, 1, 1});

            break;
        }
        case leaderboard: {
            shapeShader.use();

            // Draw mountains
            for (const unique_ptr<Triangle>& m : mountains) {
                m->setUniforms();
                m->draw();
            }

            // Draw clouds
            for (Cloud& c : clouds) {
                c.setUniformsAndDraw();
            }

            // Draw grass
            grass->setUniforms();
            grass->draw();

            // Draw obstacles
            for (const unique_ptr<Rect>& o : topObst) {
                o->setUniforms();
                o->draw();
            }
            for (const unique_ptr<Rect>& o : bottomObst) {
                o->setUniforms();
                o->draw();
            }

            // Draw user
            user->setUniforms();
            user->draw();

            // Draw rectangle shape for the score box
            scoreBox->setUniforms();
            scoreBox->draw();
            // Draw leaderboard button
            leaderboardButton->setUniforms();
            leaderboardButton->draw();
            // Draw restart button
            restartButton->setUniforms();
            restartButton->draw();

            // Render score font on top of box
            string scoreMessage = "SCORE";
            string score = std::to_string(scoreCount);
            this->fontRenderer->renderText(scoreMessage, width/2 - (12 * scoreMessage.length()), scoreBox->getPosY() + scoreBox->getSizeY()/2 - 10, projection, 1, vec3{1, 1, 1});
            this->fontRenderer->renderText(score, width/2 - (12 * score.length()), (scoreBox->getPosY() + scoreBox->getSizeY()/2) - 50, projection, 1, vec3{1, 1, 1});
            // Render best score font on top of box
            string bestMessage = "BEST";
            string best = std::to_string(bestScore);
            this->fontRenderer->renderText(bestMessage, width/2 - (12 * bestMessage.length()), scoreBox->getPosY() + scoreBox->getSizeY()/2 - 120, projection, 1, vec3{1, 1, 1});
            this->fontRenderer->renderText(best, width/2 - (12 * best.length()), (scoreBox->getPosY() + scoreBox->getSizeY()/2) - 160, projection, 1, vec3{1, 1, 1});
            // Render restart button font on top of button
            string leaderboard = "ADD TO LEADERBOARD";
            fontRenderer->renderText(leaderboard, width/2 - (12 * leaderboard.length() * 0.5), leaderboardButton->getPosY() - 5, projection, 0.5, vec3{1, 1, 1});
            // Render restart button font on top of button
            string restart = "RESTART";
            fontRenderer->renderText(restart, width/2 - (12 * restart.length() * 0.5), restartButton->getPosY() - 5, projection, 0.5, vec3{1, 1, 1});

            break;
        }
    }
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
}

bool Engine::postDataToServer(const string& playerName, int playerScore) {
    // Store data in a JSON object
    json dataJSON;
    dataJSON["player_name"] = playerName;
    dataJSON["score"] = playerScore;

    // Convert JSON object to a string
    string dataString = dataJSON.dump();
    cpr::Response r = cpr::Post(cpr::Url{"https://alexia.tibs.gay/post-score"},
                                cpr::Body{dataString},
                                cpr::Header{{"Content-Type", "application/json"}});
    cout << "Response: " << r.text << endl;

    return r.status_code == 201;
}

void Engine::getDataFromServer() {
    leaderboardData.clear();
    cpr::Response r = cpr::Get(cpr::Url{"https://alexia.tibs.gay/leaderboard"});
    cout << "Response: " << r.text << endl;
    string dataString = r.text;

    json dataArray = json::parse(dataString);
    cout << dataArray << endl;

    int numJObj = dataArray.size();
    cout << numJObj << endl;

    for (auto& jObj : dataArray) {
        string name = jObj["player_name"];
        int score = jObj["score"];
        leaderboardData.push_back({name, score});
    }
}

bool Engine::shouldClose() {
    return glfwWindowShouldClose(window);
}