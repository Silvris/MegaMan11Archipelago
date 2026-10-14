#include "mm11.hpp"
#include "stdafx.h"
#include "APWatcher.h"
#include "lib/APCpp/Archipelago.h"

#define SINGLETON_SAVEDATAEXT = 0x140CF710;
#define SINGLETON_MAINEXT = 0x140CF8F0;

class APWatcher {
	static APWatcher* instance;

	APWatcher() {
		instance = this;
	}

	void Main() {

	}
};