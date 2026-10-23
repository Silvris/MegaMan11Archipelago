#pragma once
#include "stdafx.h"
class APWatcher {
public:
	int* RBMFlag;
	unsigned long long* ChipsBought;

	APWatcher();
	static APWatcher* instance();
	void Main();
	bool ConnectToAP(const char* host, const char* slot, const char* password);
	bool Connected();
	void ResetItems();
	void ReceiveItem(int item);
	void SendLocation(int location);
	bool HasRobotMaster(int robot_master);
	bool HasChargeBuster();
	bool GearStatus(int gear);
	void SendDeathlink(const char* reason);

private:
	void UpdateRBMGUI(BYTE rbm_flag);
	bool ChargeBuster = false;
	int DoubleGear = 0;
	float HealthEnergyPool = 0.0;
	float WeaponEnergyPool = 0.0;
};

DWORD WINAPI MainLoop(LPVOID lpParam);
