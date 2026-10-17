#include <vector>
#include "mm11.hpp"
#include "stdafx.h"
#include "APWatcher.h"
#include "Archipelago.h"
#include "hooks.h"
#include "log.h"

#define SINGLETON_SAVEDATAEXT = 0x140C3F710;
#define SINGLETON_MAINEXT = 0x140C3F8F0;

static auto watcher = new APWatcher();
static sSaveDataExt* SaveData = NULL;
static sMainExt* MainExt = NULL;

static short last_f1_state = 0;

APWatcher::APWatcher() {
	this->RBMFlag = (int*)malloc(sizeof(int));
	*(this->RBMFlag) = 0;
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
	while (true) {
		APWatcher::instance()->Main();
	}
}