#include "imgui.h"
#include "gui.h"

void SetImGuiStyle() {
	auto& colors = ImGui::GetStyle().Colors;
	colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.12f, 0.18f, 1.0f);
	colors[ImGuiCol_TitleBg] = ImVec4(0.04f, 0.11f, 0.18f, 1.0f);
	colors[ImGuiCol_TitleBgActive] = ImVec4(0.16f, 0.50f, 0.66f, 1.0f);
}
