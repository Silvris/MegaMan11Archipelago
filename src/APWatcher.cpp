#include <string>
#include <mutex>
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
#include "enums.h"
#include "bigint.h"

const long long EnergyLinkNum = 500000000;

int Weapons[9] = { 0, 1, 2, 7, 5, 4, 8, 6, 3 }; // Why?
int Chips[26] = {-1, -1, -1, -1, 0x20, -1, -1, 0x22, -1, -1, 0x31, 0x30, 0x2A, 0x2B, 0x2C, 0x26, 0x23, 0x21, 0x2D, 0x29, 0x27, 0x24, 0x28, 0x2E, 0x25, 0x2F};
std::vector<std::vector<int>> ConsumableRemap = {
	{},
	{0x1006, 0x1008, 0x100B, 0x1001, 0x1002, 0x1007, 0x1003, 0x1004, 0x1009, 0x100A, 0x1005, 0x100C},
	{0x2004, 0x2011, 0x2009, 0x2008, 0x2001, 0x2003, 0x2002, 0x200B, 0x200C, 0x200D, 0x2010, 0x200F, 0x200E, 0x2007, 0x2006, 0x2005, 0x200A, 0x2012},
	{0x301B, 0x301A, 0x3015, 0x3011, 0x3014, 0x3002, 0x3003, 0x3007, 0x3017, 0x300C, 0x300F, 0x300D, 0x300E, 0x300A, 0x3009, 0x3001, 0x3008, 0x3010, 0x3013, 0x3012, 0x3019, 0x3004, 0x3005, 0x3006, 0x300B, 0x3016, 0x3018},
	{0x4002, 0x4005, 0x4004, 0x4006, 0x4003, 0x400C, 0x4001, 0x4008, 0x400A, 0x4009, 0x400E, 0x400B, 0x4007, 0x400D, 0x400F},
	{0x5004, 0x5003, 0x500A, 0x5001, 0x5002, 0x5006, 0x5007, 0x5005, 0x5008, 0x500B, 0x5009},
	{0x6002, 0x600D, 0x600C, 0x600B, 0x6001, 0x6003, 0x6007, 0x6006, 0x6005, 0x6008, 0x6011, 0x6016, 0x6014, 0x6015, 0x601A, 0x6019, 0x6017, 0x6004, 0x600A, 0x600E, 0x600F, 0x6009, 0x6010, 0x6012, 0x6013, 0x6018},
	{0x7009, 0x7007, 0x700D, 0x700E, 0x7010, 0x7012, 0x7004, 0x7005, 0x7006, 0x700C, 0x700F, 0x700B, 0x7013, 0x7014, 0x7001, 0x7002, 0x7003, 0x7008, 0x700A, 0x7011},
	{0x800B, 0x8009, 0x800A, 0x8008, 0x800D, 0x800E, 0x800F, 0x8014, 0x8005, 0x8006, 0x8004, 0x8003, 0x8001, 0x8002, 0x8007, 0x800C, 0x8010, 0x8011, 0x8012, 0x8013, 0x8015},
	{0x9003, 0x9002, 0x9004, 0x9008, 0x9007, 0x9006, 0x9001, 0x9005, 0x9009},
	{0xA00B, 0xA00A, 0xA006, 0xA001, 0xA002, 0xA003, 0xA004, 0xA005, 0xA007, 0xA008, 0xA009, 0xA00C, 0xA00D},
	{0xB001},
	{0xC002, 0xC001},
};

static auto watcher = new APWatcher();
static short last_f1_state = 0;
static short last_f2_state = 0;
static bool energylink_state = false;
static bool GameComplete = false;

static sSaveDataExt* SaveData = nullptr;
static sMainExt* MainExt = nullptr;
static sApp* App = nullptr;

static std::vector<int> LocationsChecked;

static BigInt::bigint EnergylinkLastKnown = 0;
static std::mutex EnergylinkAccess;
static bool AwaitingELUpdate = false;

APWatcher::APWatcher() {
	this->RBMFlag = (int*)malloc(sizeof(int));
	*(this->RBMFlag) = 0xFF;
	this->ChipsBought = (uint64_t*)malloc(sizeof(uint64_t) * 26);
	for (int i = 0; i < 26; i++) {
		this->ChipsBought[i] = 0;
	}
}

bool APWatcher::Connected() {
	if(!AP_IsInit()) return false;
	return AP_GetConnectionStatus() == AP_ConnectionStatus::Authenticated;
}

void APWatcher::Main() {
	short f1_state = GetKeyState(VK_F1);
	if (f1_state != last_f1_state) {
		last_f1_state = f1_state;
		if (f1_state & 0x8000) {
			// Key is pressed
			ToggleMenu();
		}
	}

	short f2_state = GetKeyState(VK_F2);
	if (f2_state != last_f2_state) {
		last_f2_state = f2_state;
		if (f2_state & 0x8000) {
			// Key is pressed
			std::unique_lock<std::mutex> test_lock(EnergylinkAccess, std::defer_lock);
			bool status = test_lock.try_lock();
			LogToFile("DEBUG", std::format("Awaiting: {0}, Last Known: {1}, Mutex: {2}", AwaitingELUpdate, std::string(EnergylinkLastKnown), status));
		}
	}

	for (int i = 0; i < 10; i++) {
		if (SaveData->CurrentSave.StageCompletion & (1 << i)) {
			this->SendLocation(i+1);
		}
	}

	if ((SaveData->CurrentSave.StageCompletion & (1 << 11)) && !GameComplete) {
		if (AP_IsInit())
		AP_StoryComplete();
		GameComplete = true;
	}

	for (int i = 0; i < 26; i++) {
		if (Chips[i] > 0) {
			if (this->ChipsBought[i] & 1) {
				this->SendLocation(Chips[i]);
			}
		}
		else {
			// this is a hack: since we retarget the shop checks, we need to mirror the items we want to happen normally
			switch ((ShopID::ShopID)i) {
			case ShopID::OneUp:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.Lives;
				break;
			case ShopID::ETank:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.ETanks;
				break;
			case ShopID::WTank:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.WTanks;
				break;
			case ShopID::MTank:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.MTank;
				break;
			case ShopID::PierceProtect:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.PierceProtect;
				break;
			case ShopID::SuperGuard:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.SuperGuard;
				break;
			case ShopID::BeatCall:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.BeatCall;
				break;
			case ShopID::EddieCall:
				this->ChipsBought[i] = (this->ChipsBought[i] & 0xFFFFFFFF00000000) + SaveData->CurrentSave.EddieCall;
				break;
			}
		}
	}

	if (MainExt->mpPlayerManager != NULL) {
		if (MainExt->mpPlayerManager->mpPlayer != NULL) {
			auto player = MainExt->mpPlayerManager->mpPlayer;
			if (player->mHp > 0) {
				auto missing_hp = player->mHpMax - player->mHp;
				if (missing_hp > 0) {
					// first pull from health energy
					if (this->HealthEnergyPool > 0) {
						auto recovering = missing_hp;
						if (recovering > this->HealthEnergyPool) {
							recovering = this->HealthEnergyPool;
						}
						player->mHp += recovering;
						this->HealthEnergyPool -= recovering;
					}
					else {
						// let an iteration pass if we have health pool
						if (this->EnergylinkEnabled && this->EnergylinkAutoHeal && !AwaitingELUpdate) {
							auto recovering = this->DrainEnergylink(missing_hp, 500000000);
							if (recovering > 0) player->mHp += recovering;
						}
					}
				}

				// while strictly access only needs the player manager
				// having a player is a way of telling that we're in a stage and is thus relevant to update weapon energies

				auto player_manager = MainExt->mpPlayerManager;
				if (this->WeaponEnergyPool > 0) {
					if (player_manager->BlockEnergy < 56) {
						auto missing = 56 - player_manager->BlockEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->BlockEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->AcidEnergy < 56) {
						auto missing = 56 - player_manager->AcidEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->AcidEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->ImpactEnergy < 56) {
						auto missing = 56 - player_manager->ImpactEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->ImpactEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->BounceEnergy < 56) {
						auto missing = 56 - player_manager->BounceEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->BounceEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->FuseEnergy < 56) {
						auto missing = 56 - player_manager->FuseEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->FuseEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->TundraEnergy < 56) {
						auto missing = 56 - player_manager->TundraEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->TundraEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->TorchEnergy < 56) {
						auto missing = 56 - player_manager->TorchEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->TorchEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->BlastEnergy < 56) {
						auto missing = 56 - player_manager->BlastEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->BlastEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
					else if (player_manager->CoilEnergy < 56) {
						auto missing = 56 - player_manager->CoilEnergy;
						auto recovering = missing;
						if (missing > this->WeaponEnergyPool) {
							recovering = this->WeaponEnergyPool;
						}
						player_manager->CoilEnergy += recovering;
						player_manager->JetEnergy += recovering;
						this->WeaponEnergyPool -= recovering;
					}
				}
			}
		}
	}

	if (MainExt->mpGame != NULL) {
		int current_stage = MainExt->mpGame->mStageNo;
		if (current_stage == StageNo::Wily3) {
			for (int i = 0; i < 8; i++) {
				if (MainExt->mpStage->mWarpClearFlag & (1 << i)) {
					this->SendLocation(0xB + i);
				}
			}
		}

		if (current_stage < ConsumableRemap.size()) {
			int consumables = 0;
			switch (current_stage) {
			case StageNo::BlockMan:
				consumables = SaveData->CurrentSave.BlockManConsumables[0];
				break;
			case StageNo::AcidMan:
				consumables = SaveData->CurrentSave.AcidManConsumables[0];
				break;
			case StageNo::ImpactMan:
				consumables = SaveData->CurrentSave.ImpactManConsumables[0];
				break;
			case StageNo::BounceMan:
				consumables = SaveData->CurrentSave.BounceManConsumables[0];
				break;
			case StageNo::FuseMan:
				consumables = SaveData->CurrentSave.FuseManConsumables[0];
				break;
			case StageNo::TundraMan:
				consumables = SaveData->CurrentSave.TundraManConsumables[0];
				break;
			case StageNo::TorchMan:
				consumables = SaveData->CurrentSave.TorchManConsumables[0];
				break;
			case StageNo::BlastMan:
				consumables = SaveData->CurrentSave.BlastManConsumables[0];
				break;
			case StageNo::Wily1:
				consumables = SaveData->CurrentSave.Wily1Consumables[0];
				break;
			case StageNo::Wily2:
				consumables = SaveData->CurrentSave.Wily2Consumables[0];
				break;
			case StageNo::Wily3:
				consumables = SaveData->CurrentSave.Wily3Consumables[0];
				break;
			case StageNo::Wily4:
				consumables = SaveData->CurrentSave.Wily4Consumables[0];
				break;
			default:
				break;
			}
			for (int i = 0; i < ConsumableRemap[current_stage].size(); i++) {
				if ((1 << i) & consumables) {
					APWatcher::instance()->SendLocation(ConsumableRemap[current_stage][i]);
				}
			}
		}
	}

	if (SaveData->CurrentSave.WeaponTutorials & 2) {
		// Weird trick here: this is a cutscene flag (of which weapon tutorials count)
		// so we check if 2 (opening cutscene) is set, which can only be set by game start
		// Attract mode is 1
		this->ProcessNextItem();
	}

	if (AP_IsInit()) {
		if (AP_IsMessagePending()) {
			PushMessage(AP_GetLatestMessage());
			AP_ClearLatestMessage();
		}
	}
};

APWatcher* APWatcher::instance() {
	return watcher;
}

sSaveDataExt* APWatcher::GetSaveData() {
	return SaveData;
}

sMainExt* APWatcher::GetMainExt() {
	return MainExt;
}

sApp* APWatcher::GetApp() {
	return App;
}

void APWatcher::UpdateRBMGUI() {
	*(this->RBMFlag) = (0xFF ^ this->UnlockedRBMs);
}

bool APWatcher::HasClearedStage(int rbm) {
	return SaveData->CurrentSave.StageCompletion & (1 << rbm);
}

void APWatcher::ResetItems() {
	GameComplete = false;
	this->ReceivedItems.clear();
}

void APWatcher::ReceiveItem(int item) {
	this->ReceivedItems.push_back(item);
}

void APWatcher::ProcessNextItem() {
	auto current_index = SaveData->CurrentSave.N00009F2F;  // TODO: rename this in reclass
	if (current_index < this->ReceivedItems.size()) {
		this->ProcessIndividualItem(this->ReceivedItems[current_index]);
		SaveData->CurrentSave.N00009F2F++;
	}
	this->RefreshMain();
	this->RefreshChips();
}

void APWatcher::ProcessIndividualItem(int item) {
	if (item < 0) {
		// Core item, we probably don't want to handle it at all
		return;
	}
	int etank_max = 6;
	if (SaveData->CurrentSave.TankCapacity) etank_max = 9;
	switch (item) {
		// Every remaining item is a special case
	case APItem::OneUp:
		// 1-Up
		if (SaveData->CurrentSave.Lives < 9) {
			SaveData->CurrentSave.Lives++;
		}
		break;
	case APItem::WeaponEnergy:
		this->WeaponEnergyPool += 10;
		break;
	case APItem::HealthEnergy:
		this->HealthEnergyPool += 10;
		break;
	case APItem::ETank:
		if (SaveData->CurrentSave.ETanks < etank_max) {
			SaveData->CurrentSave.ETanks++;
		}
		break;
	case APItem::WTank:
		if (SaveData->CurrentSave.WTanks < etank_max) {
			SaveData->CurrentSave.WTanks++;
		}
		break;
	case APItem::SmallBolt:
		if (SaveData->CurrentSave.ScrewTotal < 99999999) {
			SaveData->CurrentSave.ScrewTotal += 10;
		}
		break;
	case APItem::BigBolt:
		if (SaveData->CurrentSave.ScrewTotal < 99999999) {
			SaveData->CurrentSave.ScrewTotal += 100;
		}
		break;
	default:
		break;
	}
}

bool APWatcher::HasItem(int item_id) {
	for (int i = 0; i < this->ReceivedItems.size(); i++) {
		if (this->ReceivedItems[i] == item_id) return true;
	}
	return false;
}

int APWatcher::CountItem(int item_id) {
	int num = 0;
	for (int i = 0; i < this->ReceivedItems.size(); i++) {
		if (this->ReceivedItems[i] == item_id) num++;
	}
	return num;
}

void APWatcher::RefreshMain() {
	for (int i = 0; i < this->ReceivedItems.size(); i++) {
		int item = this->ReceivedItems[i];
		switch (item) {
		case APItem::BlockMan:
		case APItem::AcidMan:
		case APItem::ImpactMan:
		case APItem::BounceMan:
		case APItem::FuseMan:
		case APItem::TundraMan:
		case APItem::TorchMan:
		case APItem::BlastMan:
			// Robot Master Stage
			this->UnlockedRBMs |= (1 << ((item & 0xFF) - 1));
			this->UpdateRBMGUI();
			break;
		case APItem::BlockDropper:
		case APItem::AcidBarrier:
		case APItem::PileDriver:
		case APItem::BounceBall:
		case APItem::ScrambleThunder:
		case APItem::TundraStorm:
		case APItem::BlazingTorch:
		case APItem::ChainBlast:
			// Robot Master Weapon
			SaveData->CurrentSave.Weapons2 |= (1 << Weapons[item]);
			MainExt->mpPlayerManager->Weapons |= (1 << Weapons[item]);
			if (MainExt->mpPlayerManager->mpPlayer != NULL) {
				MainExt->mpPlayerManager->mpPlayer->AvailableWeapons[Weapons[item]] = item;
			}
			break;
		case APItem::RushCoil:
			// Rush Coil
			SaveData->CurrentSave.Weapons2 |= (1 << 9);
			MainExt->mpPlayerManager->Weapons |= (1 << 9);
			if (MainExt->mpPlayerManager->mpPlayer != NULL) {
				MainExt->mpPlayerManager->mpPlayer->RushCoil = true;
			}
			break;
		case APItem::RushJet:
			// Rush Jet
			SaveData->CurrentSave.Weapons2 |= (1 << 10);
			MainExt->mpPlayerManager->Weapons |= (1 << 10);
			if (MainExt->mpPlayerManager->mpPlayer != NULL) {
				MainExt->mpPlayerManager->mpPlayer->RushJet = true;
			}
			break;
		case APItem::SpeedGear:
			// Speed Gear
			this->DoubleGear |= 1;
			break;
		case APItem::PowerGear:
			// Power Gear
			this->DoubleGear |= 2;
			break;
		case APItem::ChargeBuster:
			// Charge Buster
			this->ChargeBuster = true;
			break;
		}
	}
}

void APWatcher::RefreshChips() {
	for (int i = 0; i < this->ReceivedItems.size(); i++) {
		switch (this->ReceivedItems[i]) {
		case APItem::EnergyBalancer:
			SaveData->CurrentSave.EnergyBalancer = 1;
			break;
		case APItem::EnergyBalancerNeo:
			SaveData->CurrentSave.BalancerNeo = 1;
			break;
		case APItem::AutoCharge:
			SaveData->CurrentSave.AutoCharge = 1;
			break;
		case APItem::BusterPlus:
			SaveData->CurrentSave.BusterUp = 1;
			break;
		case APItem::PowerShield:
			SaveData->CurrentSave.PowerShield = 1;
			break;
		case APItem::SpikeBoots:
			SaveData->CurrentSave.SpikeShoes = 1;
			break;
		case APItem::ShockAbsorber:
			SaveData->CurrentSave.ShockAbsorber = 1;
			break;
		case APItem::SpeedGearBooster:
			SaveData->CurrentSave.SpeedBoost = 1;
			break;
		case APItem::EnergyDispenser:
			SaveData->CurrentSave.EnergyDispenser = 1;
			break;
		case APItem::Awakener:
			SaveData->CurrentSave.Awakener = 1;
			break;
		case APItem::ScrewsUp:
			SaveData->CurrentSave.ScrewsUp = 1;
			break;
		case APItem::HealthUp:
			SaveData->CurrentSave.EnergyUp = 1;
			break;
		case APItem::WeaponUp:
			SaveData->CurrentSave.WeaponUp = 1;
			break;
		case APItem::CoolingFan:
			SaveData->CurrentSave.CoolingFan = 1;
			break;
		case APItem::CoolingPlus:
			SaveData->CurrentSave.CoolingPlus = 1;
			break;
		case APItem::Mystery:
			SaveData->CurrentSave.MysteryChip = 1;
			break;
		case APItem::BuddyPlus:
			SaveData->CurrentSave.BuddyCallUp = 1;
			break;
		case APItem::TankContainer:
			SaveData->CurrentSave.TankCapacity = 1;
			break;
		default:
			break;
		}
	}
}

bool APWatcher::HasShop(int shop_id) {
	switch (shop_id) {
	case ShopID::OneUp:
		return this->HasItem(APItem::LivesSchem);
	case ShopID::ETank:
		return this->HasItem(APItem::ETankSchem);
	case ShopID::MTank:
		return this->HasItem(APItem::MTankSchem);
	case ShopID::WTank:
		return this->HasItem(APItem::WTankSchem);
	case ShopID::PierceProtect:
		return this->HasItem(APItem::PierceProtectSchem);
	case ShopID::SuperGuard:
		return this->HasItem(APItem::SuperGuardSchem);
	case ShopID::EddieCall:
		return this->HasItem(APItem::EddieCallSchem);
	case ShopID::BeatCall:
		return this->HasItem(APItem::BeatCallSchem);
	default:
		return false;
	}
}

void APWatcher::SendLocation(int location) {
	if (!AP_IsInit()) return;
	for (int i = 0; i < LocationsChecked.size(); i++) {
		if (LocationsChecked[i] == location) return;
	}
	AP_SendItem(location);
	LocationsChecked.push_back(location);
}

void APWatcher::SendSay(std::string buffer) {
	if (!AP_IsInit()) return;
	AP_Say(buffer);
}

bool APWatcher::HasRobotMaster(int rbm) {
	return (bool)(this->UnlockedRBMs & (1 << rbm));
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

BigInt::bigint APWatcher::GetEnergylink() {
	return EnergylinkLastKnown;
}

void APWatcher::SendEnergylink(long long num) {
	if (!AP_IsInit()) return;
	std::unique_lock<std::mutex> lock(EnergylinkAccess);
	AP_SetServerDataRequest request;
	AP_DataStorageOperation main_op;
	auto convert = BigInt::bigint(num);
	auto team = AP_GetPlayerTeam();
	main_op.operation = "add";
	main_op.value = &convert;
	request.key = std::format("EnergyLink{0}", team);
	request.operations.emplace_back(main_op);
	request.default_value = 0;
	request.type = AP_DataType::Int;
	request.want_reply = true;
	AP_SetServerData(&request);
}

int APWatcher::DrainEnergylink(int num, long long price_per_num) {
	while (AwaitingELUpdate) {}
	auto num_possible = EnergylinkLastKnown / price_per_num;
	if (BigInt::bigint::is_negative(num_possible)) {
		return 0;
	}
	if (num_possible < num) {
		num = (int)num_possible;
	}
	if (num > 0) {
		this->SendEnergylink(-(num * price_per_num));
		EnergylinkLastKnown -= (num * price_per_num);
		AwaitingELUpdate = true;
		return num;
	}
	return 0;
}

void DeathlinkHandler(std::string source, std::string reason) {
	LogToFile("WATCHER", "Deathlink received.");
	if (MainExt->mpPlayerManager->mpPlayer == NULL) {
		// fall through if the player is not in a stage
		LogToFile("WATCHER", "Deathlink: Player not in stage.");
		return;
	}
	IsDeathlinkOccurring = true;
	MainExt->mpPlayerManager->mpPlayer->KillMegaMan();
	PushSimpleMessage("Deathlink from " + source + ": " + reason);
}

void ItemReceivedHandler(int item, bool notify) {
	APWatcher::instance()->ReceiveItem(item);
}

void ItemClearedHandler() {
	APWatcher::instance()->ResetItems();
}

void CollectHandler(int location) {
	// we want to handle a couple of these
	LocationsChecked.push_back(location); // always do this so we aren't sending duplicate locations on new connection
}

void EnergylinkSet(int energylink) {
	std::unique_lock<std::mutex> lock(EnergylinkAccess);
	APWatcher::instance()->EnergylinkEnabled = (bool)energylink;
	AP_SetServerDataRequest request;
	AP_DataStorageOperation noop;
	const BigInt::bigint zero = 0;
	auto team = AP_GetPlayerTeam();
	request.default_value = (void*)&zero;
	request.key = std::format("EnergyLink{0}", team);
	noop.operation = "add";
	noop.value = (void*)&zero;
	request.operations.emplace_back(noop);
	request.type = AP_DataType::Int;
	request.want_reply = true;
	AP_SetServerData(&request);
	ApplyEnergylinkStatus((bool)energylink);
}

void ConsumablesSet(int consumables) {
	// possible values are 0 1 2, so we can just safely bool it
	APWatcher::instance()->ConsumableChecks = (bool)consumables;
	ApplyConsumablesStatus((bool)consumables);
}

void GoalSet(int goal) {
	APWatcher::instance()->GoalFlags = goal;
}

void RBMReqSet(int rbms) {
	APWatcher::instance()->RBMReq = rbms;
}

void WeaponReqSet(int weapons) {
	APWatcher::instance()->WeaponReq = weapons;
}

void MedalReqSet(int medals) {
	APWatcher::instance()->MedalReq = medals;
}

void BlockManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em800, weakness);
}

void AcidManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em801, weakness);
}

void ImpactManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em802, weakness);
}

void BounceManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em803, weakness);
}

void FuseManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em804, weakness);
}

void TundraManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em805, weakness);
}

void TorchManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em806, weakness);
}

void BlastManWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em807, weakness);
}

void YellowDevilWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em900, weakness);
}

void MawverneWeakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em901, weakness);
}

void Wily1Weakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em903, weakness);
}

void Wily2Weakness(std::map<int, int> weakness) {
	APWatcher::instance()->AdjustedDamage.emplace((int)EnemyID::em904, weakness);
}

void SetReplyUpdate(AP_SetReply reply) {
	auto energylink_key = std::format("EnergyLink{0}", AP_GetPlayerTeam());
	if (reply.key == energylink_key) {
		EnergylinkLastKnown = *(BigInt::bigint*)reply.value;
		AwaitingELUpdate = false;
	}
}

bool APWatcher::ConnectToAP(const char* hostname, const char* slotname, const char* password) {
	if (AP_IsInit()) {
		AP_Shutdown();
	}; // don't try to immediately reconnect without disconnecting first
	AP_Init(hostname, "Mega Man 11", slotname, password);
	AP_NetworkVersion version{ 0, 6, 8 };
	AP_SetClientVersion(&version);
	AP_SetItemRecvCallback(ItemReceivedHandler);
	AP_SetItemClearCallback(ItemClearedHandler);
	AP_SetLocationCheckedCallback(CollectHandler);
	AP_SetDeathLinkRecvCallback(DeathlinkHandler);
	AP_SetDeathLinkSupported(true);
	AP_RegisterSlotDataIntCallback("energy_link", &EnergylinkSet);
	AP_RegisterSlotDataIntCallback("consumables", &ConsumablesSet);
	AP_RegisterSlotDataIntCallback("goal", &GoalSet);
	AP_RegisterSlotDataIntCallback("rbm_requirement", &RBMReqSet);
	AP_RegisterSlotDataIntCallback("weapon_requirement", &WeaponReqSet);
	AP_RegisterSlotDataIntCallback("medal_goal", &MedalReqSet);
	AP_RegisterSlotDataIntCallback("wily_3_requirement", &SetWily3Requirement);
	AP_RegisterSlotDataMapIntIntCallback("BlockManWeakness", &BlockManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("AcidManWeakness", &AcidManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("ImpactManWeakness", &ImpactManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("BounceManWeakness", &BounceManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("FuseManWeakness", &FuseManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("TundraManWeakness", &TundraManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("TorchManWeakness", &TorchManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("BlastManWeakness", &BlastManWeakness);
	AP_RegisterSlotDataMapIntIntCallback("YellowDevilWeakness", &YellowDevilWeakness);
	AP_RegisterSlotDataMapIntIntCallback("MawverneWeakness", &MawverneWeakness);
	AP_RegisterSlotDataMapIntIntCallback("WilyMachine1Weakness", &Wily1Weakness);
	AP_RegisterSlotDataMapIntIntCallback("WilyMachine2Weakness", &Wily2Weakness);
	AP_RegisterSetReplyCallback(&SetReplyUpdate);
	AP_Start();
	this->host = std::string(hostname);
	this->slot = std::string(slotname);
	AP_SetNotify(std::format("EnergyLink{0}", AP_GetPlayerTeam()), AP_DataType::Int, true);
	return AP_IsInit();
}

std::string APWatcher::GetAPConnectionString() {
	if (!AP_IsInit() || AP_GetConnectionStatus() == AP_ConnectionStatus::Disconnected) {
		return "Not connected to Archipelago.";
	}
	AP_ConnectionStatus connection_status = AP_GetConnectionStatus();
	if (connection_status == AP_ConnectionStatus::ConnectionRefused) {
		return std::string(std::format("Failed to connect to {0} as {1}.", this->host, this->slot));
	}
	return std::string(std::format("Connected to {0} as {1}.", this->host, this->slot));
}

DWORD WINAPI MainLoop(LPVOID lpParam) {
	LogToFile("WATCHER", "Starting watcher.");
	while (SaveData == nullptr) {
		SaveData = (sSaveDataExt*)(*(long*)0x140C3F710);
	}
	LogToFile("WATCHER", "Found SaveData.");
	while (MainExt == nullptr) {
		MainExt = (sMainExt*)(*(long*)0x140C3F8F0);
	}
	LogToFile("WATCHER", "Found MainExt.");
	while (App == nullptr) {
		App = (sApp*)(*(long*)0x140C41300);
	}
	LogToFile("WATCHER", "Found App.");
	LogToFile("INIT", "Initiating Hooks.");
	InitializeHooks();  // do it here, as we have to wait for the exe to be uncompressed
	InitializeIMGUIHooks((sRenderExt*)MainExt->mpRender);
	while (true) {
		APWatcher::instance()->Main();
	}
}