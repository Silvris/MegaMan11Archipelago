#include "Archipelago.h"
#include "hook_util.h"
#include "hooks.h"
#include "APWatcher.h"
#include "log.h"
#include <vector>

// I am trusting that Capcom probably isn't interested in updating MM11 much

int GUIRBM[9] = {0, 1, 7, 5, -1, 3, 4, 2, 6};

void PatchBytes(uintptr_t address, const std::vector<BYTE>& bytes) {
	DWORD oldProt = 0;
	VirtualProtect((void*)address, bytes.size(), PAGE_EXECUTE_READWRITE, &oldProt);
	memcpy((void*)address, bytes.data(), bytes.size());
	VirtualProtect((void*)address, bytes.size(), oldProt, &oldProt);
}

bool InitializeHooks() {
	MH_Initialize();

	Hook<void(int, int, int), line()>::hook((void*)0x1400FC2D0, [](auto original, int arg1, int arg2, int arg3) {
		LogToFile("HOOK", std::format("Weapon Grant Arguments: {0} {1} {2}", arg1, arg2, arg3));
		// don't call original because we want to see if anything breaks
	});

	Hook<void(), line()>::hook((void*)0x14025B510, [](auto original) {
		LogToFile("HOOK", std::format("Death called. Deathlink: {0}", IsDeathlinkOccurring));
		original();
		if (IsDeathlinkOccurring) {
			IsDeathlinkOccurring = false;
		}
		else {
			LogToFile("HOOK", "Send Deathlink here");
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
				if (((1 << rbm) & 0xFF) == 0) { //TODO: swap in HasRBM check
					*pointer = 5370928544;
				}
			}
		}

	});

	/*
	Hook<void(int, int, int, int), line()>::hook((void*)0x140387270, [](auto original, int arg1, int arg2, int arg3, int arg4) {
		LogToFile("HOOK", std::format("Sound Args {0} {1} {2} {3}", arg1, arg2, arg3, arg4));
		original(arg1, arg2, arg3, arg4);
		});*/

	//this is the single most dangerous edit in the entire thing
	long long flag = (long long)APWatcher::instance()->RBMFlag;
	std::vector<BYTE> ptr(4);
	LogToFile("HOOK", std::format("RBM Flag malloc: {0}", flag));
	for (int i = 0; i < 4; i++) {
		ptr[i] = (BYTE)(flag >> (i * 8));
	}
	std::vector<BYTE> target = { 0x8B ,0x04, 0x25, ptr[0], ptr[1], ptr[2], ptr[3]};
	for (int i = 0; i < target.size(); i++) {
		LogToFile("HOOK", std::format("{0} {1}", i, target.data()[i]));
	}
	LogToFile("HOOK", std::format("{0}", target.size()));
	PatchBytes(0x14021E960, target);

	MH_ApplyQueued();

	return true;
};
