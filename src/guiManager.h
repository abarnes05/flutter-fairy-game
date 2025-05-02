//
// Created by Alexia Barnes on 4/27/25.
//
#ifndef GUIMANAGER_H
#define GUIMANAGER_H

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <imgui_stdlib.h>
#include <utility>
#include <string>
#include <nlohmann/json.hpp>
#include <cpr/cpr.h>

using std::string, std::vector, std::pair,
      cpr::Get, cpr::Post, cpr::Url, cpr::Response;
using json = nlohmann::json;

// forward declaration, so GUIManager can access code in Engine class
class Engine;

class GUIManager {
private:
    bool shouldPopupOpen = false;
    bool shouldLeaderboardOpen = false;

    // Variables to hold the player name received from user input, and that player's score
    string playerName;
    int playerScore;
    vector<pair<string, int>> leaderboardData;

public:
    /// @brief Default constructor for the GuiComponent class.
    GUIManager();

    /// @brief Destructor for the Engine class.
    ~GUIManager();

    void initImGuiWindow();
    void setupCustomStyle();
    void imguiNewFrame();


    void createPopup(Engine& engine);
    void createTable(Engine& engine);

    void setShouldPopupOpen(bool val);
    bool getShouldPopupOpen();
    void setShouldLeaderboardOpen(bool val);
    bool getShouldLeaderboardOpen();

    bool postDataToServer(const string& playerName, int playerScore);
    void getDataFromServer();
};

#endif //GUIMANAGER_H