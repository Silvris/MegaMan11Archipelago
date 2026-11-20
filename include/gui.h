#pragma once
#include "mm11.hpp"
#include "mainext.hpp"
#include "Archipelago.h"
#include <string>

void InitializeIMGUIHooks(sRenderExt* render_singleton);

void APGUIMenu();
void ToggleMenu();
bool IsShowWindow();
bool IsImGuiInit();
void IMGUI_MessageLoop();
void PushMessage(AP_Message* message);
void PushSimpleMessage(std::string message);