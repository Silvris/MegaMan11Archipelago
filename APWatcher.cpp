#include <vector>
#include "mm11.hpp"
#include "stdafx.h"
#include "APWatcher.h"
#include "Archipelago.h"
#include "hooks.h"
#include "log.h"
#include "types.h"
#include "gui.h"
#include "mainext.hpp"

int Weapons[9] = { 0, 1, 2, 8, 5, 4, 7, 3, 6 }; // Why?
int Chips[22] = {0x20, -1, -1, 0x22, -1, -1, 0x31, 0x30, 0x2A, 0x2B, 0x2C, 0x26, 0x23, 0x21, 0x2D, 0x29, 0x27, 0x24, 0x28, 0x2E, 0x25, 0x2F};

static auto watcher = new APWatcher();
static short last_f1_state = 0;
static short last_f2_state = 0;
static bool energylink_state = false;

APWatcher::APWatcher() {
	this->RBMFlag = (int*)malloc(sizeof(int));
	*(this->RBMFlag) = 0;
	this->ChipsBought = (uint64_t*)malloc(sizeof(uint64_t) * 16);
	for (int i = 0; i < 16; i++) {
		this->ChipsBought[i] = 0;
	}
}

bool APWatcher::Connected() {
	return AP_IsInit();
}

void APWatcher::Main() {
	short f1_state = GetKeyState(VK_F1);
	if (f1_state != last_f1_state) {
		last_f1_state = f1_state;
		if (f1_state & 0x8000) {
			// Key is pressed
			auto Player = MainExt->mpPlayerManager->mpPlayer;
			if (Player != NULL) {
				Player->KillMegaMan();
			}
		}
	}
	short f2_state = GetKeyState(VK_F2);
	if (f2_state != last_f2_state) {
		last_f2_state = f2_state;
		if (f2_state & 0x8000) {
			// Key is pressed
			show_window = !show_window;
		}
	}

	auto completed_stages = SaveData->CurrentSave.StageCompletion;
	for (int i = 0; i < 11; i++) {
		if (completed_stages & (1 << i)) {
			this->SendLocation(i);
		}
	}

	if (completed_stages & (1 << 11)) {
		if (AP_IsInit())
		AP_StoryComplete();
	}

	for (int i = 0; i < 16; i++) {
		if (this->ChipsBought[i] & 1) {
			this->SendLocation(i);
		}
	}

};

APWatcher* APWatcher::instance() {
	return watcher;
}

void APWatcher::UpdateRBMGUI(BYTE rbm_flag) {
	*(this->RBMFlag) = rbm_flag;
}

void APWatcher::ResetItems() {
	this->ChargeBuster = false;
	this->DoubleGear = 0;
	*(this->RBMFlag) = 0;
	auto current = SaveData->CurrentSave;
	current.Weapons2 = 1;
	current.EnergyBalancer = 0;
	current.BalancerNeo = 0;
	current.AutoCharge = 0;
	current.TankCapacity = 0;
	current.BuddyCallUp = 0;
	current.ScrewsUp = 0;
	current.EnergyUp = 0;
	current.WeaponUp = 0;
	current.ShockAbsorber = 0;
	current.BusterUp = 0;
	current.CoolingFan = 0;
	current.Awakener = 0;
	current.SpeedBoost = 0;
	current.PowerShield = 0;
	current.EnergyDispenser = 0;
	current.CoolingPlus = 0;
	current.SpikeShoes = 0;
	current.MysteryChip = 0;
	for (int i = 0; i < 16; i++)
		current.EquippedChips[i] = 0;
	if (MainExt->mpPlayerManager->mpPlayer != NULL) {
		// Strip an active Mega Man
		auto player = MainExt->mpPlayerManager->mpPlayer;
		for (int i = 0; i < 9; i++) {
			player->AvailableWeapons[i] = 0;
		}
		player->RushCoil = 0;
		player->RushJet = 0;
	}
}

void APWatcher::ReceiveItem(int item) {
	if (item < 0) {
		// Core item, we probably don't want to handle it at all
		return;
	}
	if (item & 0x100) {
		// Robot Master Stage
		auto rbm = (item & 0xFF) - 1;
		*(APWatcher::instance()->RBMFlag) |= (1 << rbm);
		return;
	}
	if (item < 9) {
		// Robot Master Weapon
		auto weapon = Weapons[item];
		SaveData->CurrentSave.Weapons2 |= (1 << weapon);
		if (MainExt->mpPlayerManager->mpPlayer != NULL) {
			MainExt->mpPlayerManager->mpPlayer->AvailableWeapons[item] = weapon;
		}
		return;
	}
	int etank_max = 6;
	if (SaveData->CurrentSave.TankCapacity) etank_max = 9;
	switch (item) {
		// Every remaining item is a special case
	case 0x11:
		// Rush Coil
		SaveData->CurrentSave.Weapons2 |= (1 << 8);
		if (MainExt->mpPlayerManager->mpPlayer != NULL) {
			MainExt->mpPlayerManager->mpPlayer->RushCoil = true;
		}
		break;
	case 0x12:
		// Rush Jet
		SaveData->CurrentSave.Weapons2 |= (1 << 9);
		if (MainExt->mpPlayerManager->mpPlayer != NULL) {
			MainExt->mpPlayerManager->mpPlayer->RushJet = true;
		}
		break;
	case 0x13:
		// Speed Gear
		APWatcher::instance()->DoubleGear |= 1;
		break;
	case 0x14:
		// Power Gear
		APWatcher::instance()->DoubleGear |= 2;
		break;
	case 0x15:
		// Charge Buster
		this->ChargeBuster = true;
		break;
	case 0x20:
		// 1-Up
		if (SaveData->CurrentSave.Lives < 9) {
			SaveData->CurrentSave.Lives++;
		}
		break;
	case 0x21:
		this->WeaponEnergyPool += 10;
		break;
	case 0x22:
		this->HealthEnergyPool += 10;
		break;
	case 0x23:
		if (SaveData->CurrentSave.ETanks < etank_max) {
			SaveData->CurrentSave.ETanks++;
		}
		break;
	case 0x24:
		if (SaveData->CurrentSave.WTanks < etank_max) {
			SaveData->CurrentSave.WTanks++;
		}
		break;
	case 0x25:
		if (SaveData->CurrentSave.ScrewTotal < 99999999) {
			SaveData->CurrentSave.ScrewTotal += 10;
		}
		break;
	case 0x26:
		if (SaveData->CurrentSave.ScrewTotal < 99999999) {
			SaveData->CurrentSave.ScrewTotal += 100;
		}
		break;
	case 0x30:
		SaveData->CurrentSave.EnergyBalancer = 1;
		break;
	case 0x31:
		SaveData->CurrentSave.BalancerNeo = 1;
		break;
	case 0x32:
		SaveData->CurrentSave.AutoCharge = 1;
		break;
	case 0x33:
		SaveData->CurrentSave.BusterUp = 1;
		break;
	case 0x34:
		SaveData->CurrentSave.PowerShield = 1;
		break;
	case 0x35:
		SaveData->CurrentSave.SpikeShoes = 1;
		break;
	case 0x36:
		SaveData->CurrentSave.ShockAbsorber = 1;
		break;
	case 0x37:
		SaveData->CurrentSave.SpeedBoost = 1;
		break;
	case 0x38:
		SaveData->CurrentSave.EnergyDispenser = 1;
		break;
	case 0x39:
		SaveData->CurrentSave.Awakener = 1;
		break;
	case 0x3A:
		SaveData->CurrentSave.ScrewsUp = 1;
		break;
	case 0x3B:
		SaveData->CurrentSave.EnergyUp = 1;
		break;
	case 0x3C:
		SaveData->CurrentSave.WeaponUp = 1;
		break;
	case 0x3D:
		SaveData->CurrentSave.CoolingFan = 1;
		break;
	case 0x3E:
		SaveData->CurrentSave.CoolingPlus = 1;
		break;
	case 0x3F:
		SaveData->CurrentSave.MysteryChip = 1;
		break;
	case 0x40:
		SaveData->CurrentSave.BuddyCallUp = 1;
		break;
	case 0x41:
		SaveData->CurrentSave.TankCapacity = 1;
		break;
	}
}

void APWatcher::SendLocation(int location) {
	if (!AP_IsInit()) return;
	AP_SendItem(location);
}

bool APWatcher::HasRobotMaster(int rbm) {
	return (bool)(*(this->RBMFlag) & (1 << rbm));
}

bool APWatcher::HasChargeBuster() {
	return this->ChargeBuster;
}

bool APWatcher::GearStatus(int gear) {
	if (gear == 2) {
		return (bool)this->DoubleGear & 0x3;
	}
	return (bool)(this->DoubleGear & (1 << gear));
}

void APWatcher::SendDeathlink(const char* reason) {
	if (!AP_IsInit()) return;
	AP_DeathLinkSend(std::string(reason));
}

void DeathlinkHandler(std::string source, std::string reason) {
	if (MainExt->mpPlayerManager->mpPlayer == NULL) {
		// fall through if the player is not in a stage
		return;
	}
	IsDeathlinkOccurring = true;
	MainExt->mpPlayerManager->mpPlayer->KillMegaMan();
}

void ItemReceivedHandler(int item, bool notify) {
	APWatcher::instance()->ReceiveItem(item);
}

void ItemClearedHandler() {
	APWatcher::instance()->ResetItems();
}

void CollectHandler(int location) {
	// we want to handle a couple of these
}

bool APWatcher::ConnectToAP(const char* hostname, const char* slotname, const char* password) {
	AP_Init(hostname, "Mega Man 11", slotname, password);
	AP_SetItemRecvCallback(ItemReceivedHandler);
	AP_SetItemClearCallback(ItemClearedHandler);
	AP_SetLocationCheckedCallback(CollectHandler);
	AP_SetDeathLinkSupported(true);
	AP_SetDeathLinkRecvCallback(DeathlinkHandler);
	AP_Start();
	return AP_IsInit();
}

DWORD WINAPI MainLoop(LPVOID lpParam) {
	LogToFile("WATCHER", "Starting watcher.");
	while (SaveData == NULL) {
		SaveData = (sSaveDataExt*)(*(long*)0x140C3F710);
	}
	while (MainExt == NULL) {
		MainExt = (sMainExt*)(*(long*)0x140C3F8F0);
	}
	LogToFile("INIT", "Initiating Hooks.");
	InitializeHooks();  // do it here, as we have to wait for the exe to be uncompressed
	InitializeIMGUIHooks((sRenderExt*)MainExt->mpRender);
	while (true) {
		APWatcher::instance()->Main();
	}
}