#pragma once
#include "stdafx.h"
#include <vector>
#include <string>
#include "mm11.hpp"
class APWatcher {
public:
	int* RBMFlag;
	unsigned long long* ChipsBought;

	APWatcher();
	static APWatcher* instance();
	void Main();
	bool ConnectToAP(const char* host, const char* slot, const char* password);
	bool Connected();
	std::string GetAPConnection();
	void ResetItems();
	void ReceiveItem(int item);
	void SendLocation(int location);
	bool HasRobotMaster(int robot_master);
	bool HasChargeBuster();
	bool GearStatus(int gear);
	void SendDeathlink(const char* reason);
	bool HasShop(int shop_id);
	static bool HasClearedStage(int rbm);
	static sSaveDataExt* GetSaveData();
	static sMainExt* GetMainExt();
private:
	void UpdateRBMGUI();
	void RefreshChips();
	bool HasItem(int item_id);
	int UnlockedRBMs;
	bool ChargeBuster = false;
	int DoubleGear = 0;
	float HealthEnergyPool = 0.0;
	float WeaponEnergyPool = 0.0;
	const char* host;
	const char* slot;
	std::vector<int> ReceivedItems;
};

DWORD WINAPI MainLoop(LPVOID lpParam);
