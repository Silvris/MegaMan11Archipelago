#include "gui.h"
#include "APWatcher.h"
#include "imgui.h"
#include <string>
#include <format>

static char hostname[128] = "localhost:38281";
static char slotname[16] = "Player1";
static char team[16] = "";
static char password[16] = "";
static char input[64] = "";

void ConnectMenu();

static bool show_window = true;

void ToggleMenu() {
	show_window = !show_window;
}

void APGUIMenu() {
	ImGuiWindowFlags window_flags = 0;
	if (!show_window) return;
	if (!ImGui::Begin("Archipelago Client", 0, window_flags)) {
		ImGui::End();
	}

	std::string connection_status = "Not connected to Archipelago.";
	ImGui::Text(connection_status.c_str());
	ImGui::SameLine();
	if (ImGui::Button("Connect")) {
		ImGui::OpenPopup("Connect");
	}
	ConnectMenu();
	ImGui::Separator();
	auto size = ImGui::GetWindowSize();
	ImGui::BeginChild("ScrollRegion", ImVec2(size.x-25, size.y-55), ImGuiChildFlags_AlwaysAutoResize | ImGuiChildFlags_AutoResizeX | ImGuiChildFlags_AutoResizeY | ImGuiChildFlags_Borders, 0);
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
	ImGui::TextColored(ImVec4(1, 0, 0, 1), "Test Message.");
	ImGui::PopStyleVar();
	ImGui::EndChild();
	ImGui::Text("Input:");
	ImGui::SameLine();
	ImGui::PushItemWidth((size.x / 4) * 3);
	ImGui::InputTextMultiline("##", input, IM_COUNTOF(input));
	ImGui::PopItemWidth();
	ImGui::End();
}

void ConnectMenu() {
	if (ImGui::BeginPopupModal("Connect", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
		ImGui::InputText("Host Name", hostname, IM_COUNTOF(hostname));
		ImGui::InputText("Slot", slotname, IM_COUNTOF(slotname));
		ImGui::SameLine();
		ImGui::InputText("Team", team, IM_COUNTOF(team), ImGuiInputTextFlags_CharsDecimal);
		ImGui::InputText("Password", password, IM_COUNTOF(password), ImGuiInputTextFlags_Password);
		ImGui::Separator();
		if (ImGui::Button("Connect?")) {
			std::string slot(slotname);
			if (strlen(team) > 0) {
				slot = std::format("{0}@Team{1}", slot, std::string(team));
			}
			APWatcher::instance()->ConnectToAP(hostname, slot.c_str(), password);
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}