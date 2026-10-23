#pragma once
#include "stdafx.h"
class APWatcher {
public:
	void Main();
	APWatcher();
	static APWatcher* instance();
	int* RBMFlag;
	unsigned long long* ChipsBought;
private:
	void UpdateRBMGUI(BYTE rbm_flag);
};

DWORD WINAPI MainLoop(LPVOID lpParam);
