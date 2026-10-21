#include <vector>
#include "mm11.hpp"
#include "stdafx.h"
#include "APWatcher.h"
#include "Archipelago.h"
#include "hooks.h"
#include "log.h"
#include "types.h"
#include "gui.h"

#define SINGLETON_SAVEDATAEXT = 0x140C3F710;
#define SINGLETON_MAINEXT = 0x140C3F8F0;


static sSaveDataExt* SaveData = NULL;
static sMainExt* MainExt = NULL;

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

static auto watcher = new APWatcher();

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
			energylink_state = !energylink_state;
			ApplyEnergylinkStatus(energylink_state);
			for (int i = 0; i < 16; i++) {
				LogToFile("WATCHER", std::format("{0} {1}", this->ChipsBought[i], (long long)(this->ChipsBought + i)));
			}
		}
	}

};

APWatcher* APWatcher::instance() {
	return watcher;
}

void APWatcher::UpdateRBMGUI(BYTE rbm_flag) {
	*(this->RBMFlag) = rbm_flag;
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
	InitializeIMGUIHooks(MainExt->mpRender);
	while (true) {
		APWatcher::instance()->Main();
	}
}