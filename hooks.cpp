#include "Archipelago.h"
#include "hook_util.h"
#include "hooks.h"

// I am trusting that Capcom probably isn't interested in updating MM11 much

void InitializeHooks() {
	Hook<void(int, int, int), line()>::hook((void*)0x1400FC2D0, [](auto original, int arg1, int arg2, int arg3) {
			
		});

};
