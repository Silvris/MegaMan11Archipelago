#include "Archipelago.h"
#include "hook_util.h"
#include "hooks.h"
#include "APWatcher.h"
#include "log.h"
#include "mm11.hpp"
#include <vector>

// I am trusting that Capcom probably isn't interested in updating MM11 much

int GUIRBM[9] = {0, 1, 7, 5, -1, 3, 4, 2, 6};
unsigned int ItemHandlingPtrs[15] = {0x2418AB, 0x2418E8, 0x2418F3, 0x2418FE, 0x24197E, 0x2419FE, 0x241AC2, 0x241B82, 0x241BA9, 0x241BD1, 0x241BF9, 0x241D73, 0x241C94, 0x241CED, 0x2418F3};

void PatchBytes(uintptr_t address, const std::vector<BYTE>& bytes) {
	DWORD oldProt = 0;
	VirtualProtect((void*)address, bytes.size(), PAGE_EXECUTE_READWRITE, &oldProt);
	memcpy((void*)address, bytes.data(), bytes.size());
	VirtualProtect((void*)address, bytes.size(), oldProt, &oldProt);
}

void ApplyEnergylinkStatus(bool status) {
	int* jmp_table = (int*)0x140241E54;
	DWORD oldProt = 0;
	VirtualProtect((void*)jmp_table, sizeof(int) * 15, PAGE_EXECUTE_READWRITE, &oldProt);
	if (status) {
		for (int i = 0; i < 15; i++) {
			jmp_table[i] = ItemHandlingPtrs[11];
		}
	}
	else {
		for (int i = 0; i < 15; i++) {
			jmp_table[i] = ItemHandlingPtrs[i];
		}
	}
	VirtualProtect((void*)jmp_table, sizeof(int) * 15, oldProt, &oldProt);
}

bool InitializeHooks() {
	MH_Initialize();

	Hook<void(int, int, int), line()>::hook((void*)0x1400FC2D0, [](auto original, int arg1, int arg2, int weapon) {
		LogToFile("HOOK", std::format("Weapon Grant Arguments: {0} {1} {2}", arg1, arg2, weapon));
		// don't call original because we want to see if anything breaks
		int weapon_location = 0x101 + GUIRBM[weapon];
		APWatcher::instance()->SendLocation(weapon_location);
	});

	Hook<void(void*), line()>::hook((void*)0x14025B510, [](auto original, void* arg1) {
		original(arg1);
		LogToFile("HOOK", std::format("Death called. Deathlink: {0}", IsDeathlinkOccurring));
		if (IsDeathlinkOccurring) {
			IsDeathlinkOccurring = false;
		}
		else {
			APWatcher::instance()->SendDeathlink("Mega Man was defeated.");
		}
	});

	Hook<void(void*), line()>::hook((void*)0x14021DDA0, [](auto original, void* instance) {
		// uGUIBossSelect block
		// lmao at this one
		// we just replace the callback to the normal one if it's invalid
		// the animation still plays, but it reverts back if you press a button and doesn't go anywhere
		original(instance);
		BYTE* gui = (BYTE*)instance;
		uintptr_t* pointer = (uintptr_t*)(gui + 0x2A8);
		int rbm = GUIRBM[gui[0x4680]];
		//LogToFile("HOOK", std::format("GUI Hook {0} {1}", *pointer, rbm));
		if (*pointer == 5370927488) {
			if (rbm >= 0) {
				if (!APWatcher::instance()->HasRobotMaster(rbm)) { //TODO: swap in HasRBM check
					*pointer = 5370928544;
				}
			}
		}

	});

	PatchBytes(0x140241E3B, {0xE8, 0x5B, 0x9D, 0x6B, 0x00}); // very silly, push the call a couple of bytes back so it hits properly
	Hook<void(sPlayerManager*, int), line()>::hook((void*)0x1408FBB9B, [](auto original, sPlayerManager* instance, int item_type) {
		//very weird, they call a stubbed function here?
		//maybe it was meant to be a callback that just never got finished
		LogToFile("HOOK", std::format("EnergyLink: {0}", item_type));
	});

	Hook<void(sPlayerManager*, int), line()>::hook((void*)0x1400FA3E0, [](auto original, sPlayerManager* instance, int gear_type) {
		if (APWatcher::instance()->GearStatus(gear_type)) {
			original(instance, gear_type);
		}
		//LogToFile("HOOK", std::format("Gear {0}", gear_type));
	});

	Hook<void(uPl000*), line()>::hook((void*)0x140248430, [](auto original, uPl000* instance) {
		original(instance);
		instance->RushCoil = false;
	});

	Hook<void(sEnemyManager*), line()>::hook((void*)0x1400E8AB0, [](auto original, sEnemyManager* instance) {
		original(instance);
		// Do enemy weakness here
	});

	/*
	Hook<void(int, int, int, int), line()>::hook((void*)0x140387270, [](auto original, int arg1, int arg2, int arg3, int arg4) {
		LogToFile("HOOK", std::format("Sound Args {0} {1} {2} {3}", arg1, arg2, arg3, arg4));
		original(arg1, arg2, arg3, arg4);
		});*/

	//these are the single most dangerous edits in the entire thing
	//RBM GUI
	long long flag = (long long)APWatcher::instance()->RBMFlag;
	std::vector<BYTE> ptr(4);
	for (int i = 0; i < 4; i++) {
		ptr[i] = (BYTE)(flag >> (i * 8));
	}
	PatchBytes(0x14021E960, { 0x8B ,0x04, 0x25, ptr[0], ptr[1], ptr[2], ptr[3] });

	//Chip Shop
	long long chips = (long long)APWatcher::instance()->ChipsBought;
	std::vector<BYTE> ptr2(4);
	for (int i = 0; i < 4; i++) {
		ptr2[i] = (BYTE)(chips >> (i * 8));
	}
	PatchBytes(0x1400FB806, { 0x01 ,0x2C, 0xF5, ptr2[0], ptr2[1], ptr2[2], ptr2[3] }); //Write
	PatchBytes(0x14023313B, { 0x42, 0x8B, 0x1C, 0xF5, ptr2[0], ptr2[1], ptr2[2], ptr2[3]});  // Visuals
	PatchBytes(0x14023392A, { 0x42, 0x8B, 0x1C, 0xFD, ptr2[0], ptr2[1], ptr2[2], ptr2[3]});
	PatchBytes(0x1402332CA, { 0x42, 0x8B, 0x1C, 0xE5, ptr2[0], ptr2[1], ptr2[2], ptr2[3]});

	// Init Save
	PatchBytes(0x1400CF3C4, { 0x01, 0x00, 0x00, 0x00 }); // Disable Rush Coil base

	// Enable All Consumables
	PatchBytes(0x1400F07A5, { 0xB8, 0x01, 0x00, 0x00, 0x00 }); // Remove Normal consumables from Superhero
	PatchBytes(0x1400F02D8, { 0xB8, 0x01, 0x00, 0x00, 0x00 }); // Remove Casual consumables from Normal+
	PatchBytes(0x1400F0641, { 0xB8, 0x01, 0x00, 0x00, 0x00 }); // Remove boss rush consumable from Superhero


	MH_ApplyQueued();

	return true;
};
