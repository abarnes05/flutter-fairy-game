//
// Created by Alexia Barnes on 4/27/25.
//
#ifndef GUICOMPONENT_H
#define GUICOMPONENT_H

#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <imgui_stdlib.h>

class GuiComponent {
private:

public:
    /// @brief Default constructor for the GuiComponent class.
    GuiComponent();

    /// @brief Constructor for the GuiComponent class.
    /// @details Centers window/popup and sets window/popup size.
    GuiComponent(int width, int height);

    /// @brief Destructor for the Engine class.
    ~GuiComponent();

    static void setupCustomStyle();

    bool createPopup();


};

#endif //GUICOMPONENT_H