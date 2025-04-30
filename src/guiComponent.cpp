//
// Created by Alexia Barnes on 4/27/25.
//

#include "guiComponent.h"

ImVec4 static titleColor = ImVec4(1.0f, 153.0f/255.0f, 1.0f, 1.0f);
ImVec4 static buttonColor = ImVec4{1.0f, 214.0f/255.0f, 1.0f, 1.0f};
ImVec4 static hoverColor = ImVec4{1.0f, 178.0f/255.0f, 1.0f, 1.0f};
ImVec4 static pressColor = ImVec4{239.0f/255.0f, 138.0f/255.0f, 239.0f/255.0f, 1.0f};
ImVec4 static borderColor = ImVec4{0.0f, 0.0f, 0.0f, 1.0f};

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

GuiComponent::GuiComponent() {
    // Always center this window when appearing
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
}

// call this function with ImVec2(600, 145) for popup
GuiComponent::GuiComponent(int width, int height) {
    // Always center this window when appearing
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Appearing);
}

GuiComponent::~GuiComponent() {}

void GuiComponent::setupCustomStyle() {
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


bool GuiComponent::createPopup() {
    ImGui::OpenPopup("Player Name?");

    ImGuiStyle& style = ImGui::GetStyle();
    style.FramePadding.y = 7.0f; // Increase vertical padding
    if (ImGui::BeginPopupModal("Player Name?", NULL, 0))
    {
        ImGui::Text("To add your score to the leaderboard, enter your name below :)");

        // Make input box border black
        ImVec4 borderColor = {0.0f, 0.0f, 0.0f, 1.0f}; // Black border color
        float borderThickness = 1.0f; // Thickness of the border

        // Push style for border color and border size
        ImGui::PushStyleColor(ImGuiCol_Border, borderColor); // Set border color
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, borderThickness); // Set border thickness

        float popupWidth = ImGui::GetWindowSize().x;
        ImGui::PushItemWidth(popupWidth - ImGui::GetStyle().WindowPadding.x * 2); // full width minus padding

        static char buf4[4] = "";
        ImGui::InputText("##source", buf4, IM_ARRAYSIZE(buf4), ImGuiInputTextFlags_CharsUppercase);
        ImGui::PopStyleColor(1);
        ImGui::PopStyleVar(1);
        ImGui::PopItemWidth();

        // Calculate center alignment of two buttons
        ImVec2 buttonSize = ImVec2(120, 0);
        float groupWidth = buttonSize.x * 2 + 50; // Two buttons + spacing
        float centerGroup = (popupWidth - groupWidth) / 2;
        // Move cursor to centered X before drawing the real group
        ImGui::SetCursorPosX(centerGroup);

        ImGui::BeginGroup();
        if (ImGui::Button("Submit", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
            return true;
        }
        ImGui::SetItemDefaultFocus();
        ImGui::SameLine(0, ImGui::GetStyle().ItemInnerSpacing.x + 50);
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
            return false;
            // screen = end;
        }
        ImGui::EndGroup();
        ImGui::EndPopup();
    }
}
