//
// Created by Alexia Barnes on 4/27/25.
//

#include "guiManager.h"
#include "../engine.h"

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

ImVec4 static titleColor = ImVec4(1.0f, 153.0f/255.0f, 1.0f, 1.0f);
ImVec4 static buttonColor = ImVec4{1.0f, 214.0f/255.0f, 1.0f, 1.0f};
ImVec4 static hoverColor = ImVec4{1.0f, 178.0f/255.0f, 1.0f, 1.0f};
ImVec4 static pressColor = ImVec4{239.0f/255.0f, 138.0f/255.0f, 239.0f/255.0f, 1.0f};
ImVec4 static borderColor = ImVec4{0.0f, 0.0f, 0.0f, 1.0f};

GUIManager::GUIManager() {
    this->initImGuiWindow();
}

GUIManager::~GUIManager() {}

void GUIManager::initImGuiWindow() {
    // Dear ImGui: Setup context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.FontGlobalScale = 1.3f;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    this->setupCustomStyle();
}

void GUIManager::setupCustomStyle() {
    // Dear ImGui: Setup style
    ImGui::StyleColorsLight();
    ImGuiStyle& style = ImGui::GetStyle();

    // Layout and sizing
    style.WindowPadding = ImVec2(15, 15);
    style.FramePadding = ImVec2(4, 7);
    style.ItemSpacing = ImVec2(8, 15);
    // style.ScrollbarSize = 15.0f;
    // style.WindowBorderSize = 1.0f;
    // style.FrameBorderSize = 1.0f;
    // style.WindowRounding = 6.0f;
    // style.FrameRounding = 4.0f;
    // style.GrabRounding = 4.0f;
    // style.TabRounding = 5.0f;

    // Color theme
    ImVec4* colors = style.Colors;

    // colors[ImGuiCol_WindowBg]           = ImVec4(0.1f, 0.1f, 0.12f, 1.0f);
    // colors[ImGuiCol_Border]              = ImVec4(0.4f, 0.4f, 0.4f, 0.4f);
    // colors[ImGuiCol_FrameBg]             = ImVec4(0.2f, 0.2f, 0.25f, 1.0f);
    // colors[ImGuiCol_FrameBgHovered]      = ImVec4(0.3f, 0.3f, 0.4f, 1.0f);
    // colors[ImGuiCol_FrameBgActive]       = ImVec4(0.4f, 0.4f, 0.5f, 1.0f);
    colors[ImGuiCol_TitleBg]             = titleColor;
    colors[ImGuiCol_TitleBgActive]       = titleColor;
    colors[ImGuiCol_Button]              = buttonColor;
    colors[ImGuiCol_ButtonHovered]       = hoverColor;
    colors[ImGuiCol_ButtonActive]        = pressColor;
    colors[ImGuiCol_TableBorderStrong]   = borderColor;
    colors[ImGuiCol_TableBorderLight]    = borderColor;
    colors[ImGuiCol_TableHeaderBg]       = buttonColor; // Table header background
    colors[ImGuiCol_Header]              = buttonColor;
    colors[ImGuiCol_HeaderHovered]       = hoverColor;
    colors[ImGuiCol_HeaderActive]        = pressColor;
    // colors[ImGuiCol_PopupBg]             = ImVec4(0.12f, 0.12f, 0.15f, 1.0f);
}

void GUIManager::imguiNewFrame() {
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GUIManager::createPopup(Engine& engine) {
    // Always center this window when appearing
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(600, 200), ImGuiCond_Appearing);

    if (shouldPopupOpen) {
        ImGui::OpenPopup("Player Name?");
        shouldPopupOpen = false;
    }

    // Create modal popup (user input box) for the user to enter their name
    if (ImGui::BeginPopupModal("Player Name?", NULL, 0))
    {
        ImGui::Text("To add your score to the leaderboard, enter your name below :)");
        ImGui::Text("* must enter at least 1 char to submit");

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
            if (strlen(buf4) > 0 && engine.scoreCount > engine.lastSubmittedScore) {
                engine.lastSubmittedScore = engine.scoreCount;
                playerName = buf4;
                postDataToServer(playerName, engine.scoreCount);
                getDataFromServer();
                shouldLeaderboardOpen = true;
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
            engine.screen = Engine::End;
        }
        ImGui::EndGroup();
        ImGui::EndPopup();
    }
}

void GUIManager::createTable(Engine& engine) {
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
        shouldLeaderboardOpen = false;
        engine.screen = Engine::End;
        // Reset font size just in case user input box pops up again
        io.FontGlobalScale = 1.3f;
    }
    ImGui::End();
}

void GUIManager::setShouldPopupOpen(bool val) {
    this->shouldPopupOpen = val;
}

bool GUIManager::getShouldPopupOpen() {
    return this->shouldPopupOpen;
}

void GUIManager::setShouldLeaderboardOpen(bool val) {
    this->shouldLeaderboardOpen = val;
}

bool GUIManager::getShouldLeaderboardOpen() {
    return this->shouldLeaderboardOpen;
}


bool GUIManager::postDataToServer(const string& playerName, int playerScore) {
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

void GUIManager::getDataFromServer() {
    leaderboardData.clear();
    cpr::Response r = cpr::Get(cpr::Url{"https://alexia.tibs.gay/leaderboard"});
    cout << "Response: " << r.text << endl;
    string dataString = r.text;

    json dataArray = json::parse(dataString);
    cout << dataArray << endl;

    int numJObj = dataArray.size();
    cout << numJObj << endl;

    for (auto &jObj : dataArray) {
        string name = jObj["player_name"];
        int score = jObj["score"];
        leaderboardData.push_back({name, score});
    }
}
