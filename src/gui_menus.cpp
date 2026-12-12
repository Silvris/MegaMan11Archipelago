#include "gui.h"
#include "APWatcher.h"
#include "imgui.h"
#include "Archipelago.h"
#include "enums.h"
#include <string>
#include <format>

static char hostname[129] = "localhost:38281";
static char slotname[17] = "Player1";
static char team[17] = "";
static char password[17] = "";
static char input[65] = "";

static std::vector<std::vector<std::pair<std::string, ImVec4>>> Messages;

void ConnectMenu();

static bool show_window = true;
static bool auto_scroll_next = false;
static bool enable_auto_scroll = true;
const long long BaseEnergylinkPrice = 250000000;

static bool demo = false;
static bool debug_log = false;
static bool style_editor = false;

void ToggleMenu() {
	show_window = !show_window;
}

bool IsShowWindow() {
	return show_window;
}

void PushMessage(AP_Message* message) {
	std::vector<std::pair<std::string, ImVec4>> out;
	ImVec4 item_color;
	ImVec4 send_color;
	ImVec4 recv_color;
	AP_ItemSendMessage* item_send;
	AP_ItemRecvMessage* item_recv;
	switch (message->type) {
	case AP_MessageType::ItemSend:
		item_send = (AP_ItemSendMessage*)message;
		send_color = ImVec4(0.98, 0.98, 0.824, 1);
		if (item_send->is_sender) {
			send_color = ImVec4(.933, 0, .933, 1);
		}
		out.push_back(std::make_pair(item_send->sendPlayer, send_color));
		out.push_back(std::make_pair(" sent ", ImVec4(1, 1, 1, 1)));
		item_color = ImVec4(0, .933, .933, 1);
		if ((item_send->item_flags & 3) == 3) {
			item_color = ImVec4(1, .847, 0, 1);
		}
		else {
			if ((item_send->item_flags & 7) == 1){
				item_color = ImVec4(.686, .6, .937, 1);
			}
			if ((item_send->item_flags & 7) == 2) {
				item_color = ImVec4(.427, .545, .91, 1);
			}
			if ((item_send->item_flags & 7) == 4) {
				item_color = ImVec4(.98, .502, .447, 1);
			}
		}
		out.push_back(std::make_pair(item_send->item, item_color));
		out.push_back(std::make_pair(" to ", ImVec4(1, 1, 1, 1)));
		out.push_back(std::make_pair(item_send->recvPlayer, ImVec4(0.98, 0.98, 0.824, 1)));
		out.push_back(std::make_pair(" (", ImVec4(1, 1, 1, 1)));
		out.push_back(std::make_pair(item_send->location, ImVec4(0, 1, 0.5, 1)));
		out.push_back(std::make_pair(").", ImVec4(1, 1, 1, 1)));
		break;
	case AP_MessageType::ItemRecv:
		item_recv = (AP_ItemRecvMessage*)message;
		out.push_back(std::make_pair("Received ", ImVec4(1, 1, 1, 1)));
		item_color = ImVec4(0, .933, .933, 1);
		if ((item_recv->item_flags & 3) == 3) {
			item_color = ImVec4(1, .847, 0, 1);
		}
		else {
			if ((item_recv->item_flags & 7) == 1) {
				item_color = ImVec4(.686, .6, .937, 1);
			}
			if ((item_recv->item_flags & 7) == 2) {
				item_color = ImVec4(.427, .545, .91, 1);
			}
			if ((item_recv->item_flags & 7) == 4) {
				item_color = ImVec4(.98, .502, .447, 1);
			}
		}
		out.push_back(std::make_pair(item_recv->item, item_color));
		out.push_back(std::make_pair(" from ", ImVec4(1, 1, 1, 1)));
		out.push_back(std::make_pair(item_recv->sendPlayer, ImVec4(0.98, 0.98, 0.824, 1)));
		out.push_back(std::make_pair(" (", ImVec4(1, 1, 1, 1)));
		out.push_back(std::make_pair(item_recv->location, ImVec4(0, 1, 0.5, 1)));
		out.push_back(std::make_pair(").", ImVec4(1, 1, 1, 1)));
		break;
	case AP_MessageType::Countdown:
		out.push_back(std::make_pair(message->text + "!", ImVec4(1, 1, 1, 1)));
		break;
	default:
		out.push_back(std::make_pair(message->text, ImVec4(1, 1, 1, 1)));
		break;
	}
	// parse here for any necessary escapes
	for (int i = 0; i < out.size(); i++) {
		size_t ofs = 0;
		while (out[i].first.find("%", ofs) != std::string::npos) {
			ofs = out[i].first.find("%", ofs);
			out[i].first.insert(ofs, "%");
			ofs += 2;
		}
	}
	Messages.push_back(out);
	auto_scroll_next = true;
}

void PushSimpleMessage(std::string message) {
	std::vector<std::pair<std::string, ImVec4>> out;
	out.push_back(std::make_pair(message, ImVec4(1, 1, 1, 1)));
	Messages.push_back(out);
	auto_scroll_next = true;
}

void ClearMessages() {
	Messages.clear();
	auto_scroll_next = true;
}

void SendAPMessage(const char* buffer) {
	APWatcher::instance()->SendSay(std::string(buffer));
}

void APGUIMenu() {
	ImGuiWindowFlags window_flags = 0;
	auto io = ImGui::GetIO();
	auto style = ImGui::GetStyle();
	if (!io.NavActive) {
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.09f, 0.12f, 0.18f, 0.3f));
	}
	else {
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.09f, 0.12f, 0.18f, 1.0f));
	}
	if (!show_window) {
		ImGui::PopStyleColor();
		return;
	};
	if (!ImGui::Begin("Archipelago Client", 0, window_flags)) {
		io.MouseDrawCursor = false;
		ImGui::End();
		ImGui::PopStyleColor();
		return;
	}
	io.MouseDrawCursor = true;

	ImGui::BeginTabBar("Archipelago", ImGuiTabBarFlags_NoCloseWithMiddleMouseButton);

	if (ImGui::BeginTabItem("Server")) {
		ImGui::Text(APWatcher::instance()->GetAPConnectionString().c_str());
		ImGui::SameLine();
		if (!APWatcher::instance()->Connected()) {
			if (ImGui::Button("Connect")) {
				ImGui::OpenPopup("Connect");
			}
			ConnectMenu();
		}
		ImGui::SameLine();
		ImGui::Checkbox("Auto-scroll", &enable_auto_scroll);
		ImGui::Separator();
		auto size = ImGui::GetWindowSize();
		ImGui::BeginChild("ScrollRegion", ImVec2(size.x - 25, size.y - 130), ImGuiChildFlags_Borders, 0);
		ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(0, 0));
		ImGui::PushTextWrapPos(0.0f);
		for (int i = 0; i < Messages.size(); i++) {
			auto message = Messages[i];
			for (int j = 0; j < message.size(); j++) {
				ImGui::TextColored(message[j].second, message[j].first.c_str());
				if (j < message.size() - 1) {
					ImGui::SameLine();
				}
			}
		}
		if (enable_auto_scroll && auto_scroll_next) {
			ImGui::SetScrollHereY(1.0f);
			auto_scroll_next = false;
		}
		ImGui::PopTextWrapPos();
		ImGui::PopStyleVar();
		ImGui::EndChild();
		ImGui::Text("Input:");
		ImGui::SameLine();
		ImGui::PushItemWidth((size.x / 4) * 3);
		if (ImGui::InputText("##", input, IM_COUNTOF(input), ImGuiInputTextFlags_EnterReturnsTrue)) {
			SendAPMessage(input);
			for (int i = 0; i < IM_COUNTOF(input); i++) {
				input[i] = 0;
			}
		}
		ImGui::PopItemWidth();
		ImGui::EndTabItem();
	}

	if (ImGui::BeginTabItem("Goal")) {
		if (APWatcher::instance()->GoalFlags == 0) {
			ImGui::Text("No Goal known.");
		}
		if (APWatcher::instance()->GoalFlags & GoalFlags::RobotMasters) {
			int defeated = std::popcount(APWatcher::GetSaveData()->CurrentSave.StageCompletion & 0xFF);
			bool completed = defeated >= APWatcher::instance()->RBMReq;
			ImVec4 rbm_color(1, 0, 0, 1);
			std::string rbm_text = std::format("Robot Masters Defeated: {0} / {1}", defeated, APWatcher::instance()->RBMReq);
			if (completed) {
				rbm_color = ImVec4(0, 1, 0, 1);
			}
			ImGui::TextColored(rbm_color, rbm_text.c_str());
		}
		if (APWatcher::instance()->GoalFlags & GoalFlags::Weapons) {
			int sum = 0;
			for (int i = 1; i <= 8; i++) {
				if (APWatcher::instance()->HasItem(i)) {
					sum++;
				}
			}
			bool completed = sum >= APWatcher::instance()->WeaponReq;
			ImVec4 wep_color(1, 0, 0, 1);
			std::string wep_text = std::format("Weapons: {0} / {1}", sum, APWatcher::instance()->WeaponReq);
			if (completed) {
				wep_color = ImVec4(0, 1, 0, 1);
			}
			ImGui::TextColored(wep_color, wep_text.c_str());
		}
		if (APWatcher::instance()->GoalFlags & GoalFlags::Medals) {
			int num = APWatcher::instance()->CountItem(APItem::GearMedal);
			bool completed = num >= APWatcher::instance()->MedalReq;
			ImVec4 medal_color(1, 0, 0, 1);
			std::string medal_text = std::format("Gear Medals: {0} / {1}", num, APWatcher::instance()->MedalReq);
			if (completed) {
				medal_color = ImVec4(0, 1, 0, 1);
			}
			ImGui::TextColored(medal_color, medal_text.c_str());
		}
		ImGui::EndTabItem();
	}

	if (APWatcher::instance()->EnergylinkEnabled) {
		if (ImGui::BeginTabItem("EnergyLink")) {
			ImGui::Text(std::format("Available Bolts: {0}", std::string(APWatcher::instance()->GetEnergylink() / 140000000)).c_str());
			if (ImGui::Button("Health")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto player = playerManager->mpPlayer;
					if (player != NULL) {
						auto missing = player->mHpMax - player->mHp;
						auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice * 2);
						player->mHp += recover;
					}
				}
			}
			ImGui::SameLine();
			if (ImGui::Button("Toggle Auto Heal")) {
				auto instance = APWatcher::instance();
				instance->EnergylinkAutoHeal = !(instance->EnergylinkAutoHeal);
				PushSimpleMessage(std::format("Auto Heal: {0}", instance->EnergylinkAutoHeal));
			}
			if (ImGui::Button("Block Dropper")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->BlockEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->BlockEnergy += recover;
				}
			}
			if (ImGui::Button("Acid Barrier")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->AcidEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->AcidEnergy += recover;
				}
			}
			if (ImGui::Button("Chain Blast")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->BlastEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->BlastEnergy += recover;
				}
			}
			if (ImGui::Button("Scramble Thunder")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->FuseEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->FuseEnergy += recover;
				}
			}
			if (ImGui::Button("Bounce Ball")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->BounceEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->BounceEnergy += recover;
				}
			}
			if (ImGui::Button("Blazing Torch")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->TorchEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->TorchEnergy += recover;
				}
			}
			if (ImGui::Button("Pile Driver")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->ImpactEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->ImpactEnergy += recover;
				}
			}
			if (ImGui::Button("Tundra Storm")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->TundraEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->TundraEnergy += recover;
				}
			}
			if (ImGui::Button("Rush Coil/Jet")) {
				auto playerManager = APWatcher::GetMainExt()->mpPlayerManager;
				if (playerManager != NULL) {
					auto missing = 56 - playerManager->CoilEnergy;
					auto recover = APWatcher::instance()->DrainEnergylink(missing, BaseEnergylinkPrice);
					playerManager->CoilEnergy += recover;
					playerManager->JetEnergy += recover;
				}
			}
			if (ImGui::Button("10 Bolts")) {
				auto savedata = APWatcher::GetSaveData();
				auto recover = APWatcher::instance()->DrainEnergylink(10, 140000000);
				if (recover >= 1) {
					savedata->CurrentSave.ScrewTotal += recover;
				}
			}
			if (ImGui::Button("100 Bolts")) {
				auto savedata = APWatcher::GetSaveData();
				auto recover = APWatcher::instance()->DrainEnergylink(100, 140000000);
				if (recover >= 1) {
					savedata->CurrentSave.ScrewTotal += recover;
				}
			}

			ImGui::EndTabItem();
		}
	}
#if DEBUG
	if (ImGui::BeginTabItem("Debug")) {
		if (ImGui::TreeNode("Main")) {
			if (ImGui::Button("Unlock All RBM")) {
				APWatcher::instance()->ReceiveItem(APItem::BlockMan);
				APWatcher::instance()->ReceiveItem(APItem::AcidMan);
				APWatcher::instance()->ReceiveItem(APItem::ImpactMan);
				APWatcher::instance()->ReceiveItem(APItem::BounceMan);
				APWatcher::instance()->ReceiveItem(APItem::FuseMan);
				APWatcher::instance()->ReceiveItem(APItem::TundraMan);
				APWatcher::instance()->ReceiveItem(APItem::TorchMan);
				APWatcher::instance()->ReceiveItem(APItem::BlastMan);
			}
			if (ImGui::Button("Unlock All Weapon")) {
				APWatcher::instance()->ReceiveItem(APItem::BlockDropper);
				APWatcher::instance()->ReceiveItem(APItem::AcidBarrier);
				APWatcher::instance()->ReceiveItem(APItem::PileDriver);
				APWatcher::instance()->ReceiveItem(APItem::BounceBall);
				APWatcher::instance()->ReceiveItem(APItem::ScrambleThunder);
				APWatcher::instance()->ReceiveItem(APItem::TundraStorm);
				APWatcher::instance()->ReceiveItem(APItem::BlazingTorch);
				APWatcher::instance()->ReceiveItem(APItem::ChainBlast);
			}
			if (ImGui::Button("Unlock Rush")) {
				APWatcher::instance()->ReceiveItem(APItem::RushCoil);
				APWatcher::instance()->ReceiveItem(APItem::RushJet);
			}
			if (ImGui::Button("Unlock Extras")) {
				APWatcher::instance()->ReceiveItem(APItem::ChargeBuster);
				APWatcher::instance()->ReceiveItem(APItem::SpeedGear);
				APWatcher::instance()->ReceiveItem(APItem::PowerGear);
			}
			if (ImGui::Button("Kill Mega Man")) {
				auto Player = APWatcher::GetMainExt()->mpPlayerManager->mpPlayer;
				if (Player != NULL) {
					Player->KillMegaMan();
				}
			}
			if (ImGui::Button("Demo Window")) {
				demo = true;
			}
			ImGui::TreePop();
		}
		if (ImGui::TreeNode("Individual Gear")) {
			if (ImGui::Button("Block Dropper")) {
				APWatcher::instance()->ReceiveItem(APItem::BlockDropper);
			}
			if (ImGui::Button("Acid Barrier")) {
				APWatcher::instance()->ReceiveItem(APItem::AcidBarrier);
			}
			if (ImGui::Button("Pile Driver")) {
				APWatcher::instance()->ReceiveItem(APItem::PileDriver);
			}
			if (ImGui::Button("Bounce Ball")) {
				APWatcher::instance()->ReceiveItem(APItem::BounceBall);
			}
			if (ImGui::Button("Scramble Thunder")) {
				APWatcher::instance()->ReceiveItem(APItem::ScrambleThunder);
			}
			if (ImGui::Button("Tundra Storm")) {
				APWatcher::instance()->ReceiveItem(APItem::TundraStorm);
			}
			if (ImGui::Button("Blazing Torch")) {
				APWatcher::instance()->ReceiveItem(APItem::BlazingTorch);
			}
			if (ImGui::Button("Chain Blast")) {
				APWatcher::instance()->ReceiveItem(APItem::ChainBlast);
			}
			if (ImGui::Button("Rush Coil")) {
				APWatcher::instance()->ReceiveItem(APItem::RushCoil);
			}
			if (ImGui::Button("Rush Jet")) {
				APWatcher::instance()->ReceiveItem(APItem::RushJet);
			}
			if (ImGui::Button("Speed Gear")) {
				APWatcher::instance()->ReceiveItem(APItem::SpeedGear);
			}
			if (ImGui::Button("Power Gear")) {
				APWatcher::instance()->ReceiveItem(APItem::PowerGear);
			}
			if (ImGui::Button("Charge Buster")) {
				APWatcher::instance()->ReceiveItem(APItem::ChargeBuster);
			}
			ImGui::TreePop();
		}
		ImGui::EndTabItem();
	}
#endif
	ImGui::EndTabBar();

#if DEBUG
	if (demo) {
		ImGui::ShowDemoWindow(&demo);
	}
#endif
	ImGui::End();
	ImGui::PopStyleColor();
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
		ImGui::SameLine();
		if (ImGui::Button("Close")) {
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}