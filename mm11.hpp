// Created with ReClass.NET 1.2 by KN4CK3R
typedef short int16_t;
typedef unsigned short uint16_t;
typedef int int32_t;
typedef unsigned int uint32_t;
typedef long int int64_t;
typedef long unsigned int uint64_t;
enum class EnemyID : int32_t
{
	em000 = 0,
	em001 = 1,
	em002 = 2,
	em003 = 3,
	em004 = 4,
	em005 = 5,
	em006 = 6,
	em007 = 10,
	em008 = 8,
	em009 = 9,
	em010 = 12,
	em011 = 11,
	em012 = 15,
	em013 = 17,
	em014 = 16,
	em015 = 13,
	em017 = 18,
	em018 = 29,
	em019 = 19,
	em020 = 20,
	em021 = 22,
	em022 = 24,
	em023 = 14,
	em024 = 21,
	em025 = 23,
	em026 = 27,
	em027 = 28,
	em028 = 45,
	em029 = 36,
	em030 = 35,
	em031 = 42,
	em032 = 34,
	em033 = 32,
	em034 = 43,
	em035 = 30,
	em036 = 26,
	em038 = 31,
	em039 = 37,
	em040 = 38,
	em041 = 47,
	em042 = 33,
	em043 = 40,
	em045 = 39,
	em046 = 41,
	em047 = 51,
	em048 = 44,
	em049 = 46,
	em050 = 48,
	em051 = 50,
	em052 = 25,
	em054 = 49,
	em800 = 52,
	em801 = 53,
	em802 = 54,
	em803 = 55,
	em804 = 56,
	em805 = 57,
	em806 = 58,
	em807 = 59,
	em900 = 60,
	em901 = 61,
	em903 = 62,
	em904 = 63,
	em999 = 7
};

class sMainExt
{
public:
	char pad_0008[48]; //0x0008
	int64_t mTimer; //0x0038
	char pad_0040[8]; //0x0040
	int32_t mFrameTimer; //0x0048
	char pad_004C[4]; //0x004C
	float mFps; //0x0050
	float mMaxFPS; //0x0054
	uint32_t N000080C8; //0x0058
	float mActualFps; //0x005C
	char pad_0060[24]; //0x0060
	uint32_t N000080CC; //0x0078
	bool mPause; //0x007C
	bool N0001208C; //0x007D
	bool N0001208F; //0x007E
	bool N0001208D; //0x007F
	float mDeltaTime; //0x0080
	float mDeltaTimeBorder; //0x0084
	float mDeltaTimeLimite; //0x0088
	float mGlobalSpeed; //0x008C
	char pad_0090[262400]; //0x0090
	void* N000100EF; //0x40190
	void* N000100F0; //0x40198
	void* N000100F1; //0x401A0
	void* N000100F2; //0x401A8
	void* N000100F3; //0x401B0
	char pad_401B8[264]; //0x401B8
	class sGame* mpGame; //0x402C0
	char pad_402C8[32]; //0x402C8
	class sPlayerManager* mpPlayerManager; //0x402E8
	class sEnemyManager* mpEnemyManager; //0x402F0
	char pad_402F8[520]; //0x402F8

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x40500

class MtReferenceArray
{
public:
	uint32_t mLength; //0x0008
	uint32_t mMaxLength; //0x000C
	char pad_0010[8]; //0x0010
	class rPropParam* (*mArray)[128]; //0x0018

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x0020

class sEnemyManager
{
public:
	char pad_0008[18824]; //0x0008
	class MtReferenceArray mArrayEmParam; //0x4990
	uint32_t N00010B40[256]; //0x49B0
	char pad_4DB0[24]; //0x4DB0
	class MtReferenceArray mArrayEnemy; //0x4DC8
	char pad_4DE8[88]; //0x4DE8
	bool mIsDestroyStageClearBoss; //0x4E40
	bool mIsClearMiddleBossChallenge; //0x4E41
	uint16_t N00012318; //0x4E42
	int32_t N00012319; //0x4E44
	char pad_4E48[32]; //0x4E48

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x4E68

class sGame
{
public:
	char pad_0008[72]; //0x0008
	uint32_t mStageNo; //0x0050
	uint32_t mDemoStageNo; //0x0054
	char pad_0058[344]; //0x0058

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x01B0

class sSaveDataExt
{
public:
	char pad_0008[14472]; //0x0008
	uint32_t ScrewTotal; //0x3890
	uint32_t StageCompletion; //0x3894
	char pad_3898[424]; //0x3898
	uint32_t Lives; //0x3A40
	char pad_3A44[4]; //0x3A44
	uint32_t ETanks; //0x3A48
	char pad_3A4C[4]; //0x3A4C
	uint32_t MTank; //0x3A50
	char pad_3A54[4]; //0x3A54
	uint32_t WTanks; //0x3A58
	char pad_3A5C[4]; //0x3A5C
	uint32_t EnergyBalancer; //0x3A60
	char pad_3A64[4]; //0x3A64
	uint32_t PierceProtect; //0x3A68
	char pad_3A6C[4]; //0x3A6C
	uint32_t SuperGuard; //0x3A70
	char pad_3A74[4]; //0x3A74
	uint32_t AutoCharge; //0x3A78
	char pad_3A7C[4]; //0x3A7C
	uint32_t EddieCall; //0x3A80
	char pad_3A84[4]; //0x3A84
	uint32_t BeatCall; //0x3A88
	char pad_3A8C[4]; //0x3A8C
	uint32_t TankCapacity; //0x3A90
	char pad_3A94[4]; //0x3A94
	uint32_t BuddyCallUp; //0x3A98
	char pad_3A9C[4]; //0x3A9C
	uint32_t ScrewsUp; //0x3AA0
	char pad_3AA4[4]; //0x3AA4
	uint32_t EnergyUp; //0x3AA8
	char pad_3AAC[4]; //0x3AAC
	uint32_t WeaponUp; //0x3AB0
	char pad_3AB4[4]; //0x3AB4
	uint32_t ShockAbsorber; //0x3AB8
	char pad_3ABC[4]; //0x3ABC
	uint32_t BusterUp; //0x3AC0
	char pad_3AC4[4]; //0x3AC4
	uint32_t BalancerNeo; //0x3AC8
	char pad_3ACC[4]; //0x3ACC
	uint32_t CoolingFan; //0x3AD0
	char pad_3AD4[4]; //0x3AD4
	uint32_t Awakener; //0x3AD8
	char pad_3ADC[4]; //0x3ADC
	uint32_t SpeedBoost; //0x3AE0
	char pad_3AE4[4]; //0x3AE4
	uint32_t PowerShield; //0x3AE8
	char pad_3AEC[4]; //0x3AEC
	uint32_t EnergyDispenser; //0x3AF0
	char pad_3AF4[4]; //0x3AF4
	uint32_t CoolingPlus; //0x3AF8
	char pad_3AFC[4]; //0x3AFC
	uint32_t SpikeShoes; //0x3B00
	char pad_3B04[4]; //0x3B04
	uint32_t MysteryChip; //0x3B08
	char pad_3B0C[4]; //0x3B0C
	bool EquippedChips[16]; //0x3B10
	char pad_3B20[336]; //0x3B20
	uint32_t WeaponStatus; //0x3C70
	char pad_3C74[3492]; //0x3C74

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x4A18

class rPropParam
{
public:
	char pad_0000[8]; //0x0000
	uint32_t N00012278; //0x0008
	char N00012310[60]; //0x000C
	uint32_t N00012280; //0x0048
	uint32_t mRefCount; //0x004C
	uint32_t mAttr; //0x0050
	uint32_t mFlags; //0x0054
	uint32_t mSize; //0x0058
	char pad_005C[4]; //0x005C
	uint64_t mID; //0x0060
	char pad_0068[24]; //0x0068
	void* mpEditObject; //0x0080
	char pad_0088[8]; //0x0088
}; //Size: 0x0090

class cPlParamCommon
{
public:
	char pad_0000[1040]; //0x0000
}; //Size: 0x0410

class sPlayerManager
{
public:
	char pad_0008[56]; //0x0008
	class cPlParamCommon mPlParamCommon; //0x0040
	char pad_0450[24]; //0x0450
	class uPl000* mpPlayer; //0x0468
	uint32_t mCtrlPlayerID; //0x0470
	uint32_t Weapons; //0x0474
	uint32_t N0001212B; //0x0478
	uint32_t BlockEnergy; //0x047C
	uint32_t AcidEnergy; //0x0480
	uint32_t ImpactEnergy; //0x0484
	uint32_t BounceEnergy; //0x0488
	uint32_t FuseEnergy; //0x048C
	uint32_t TundraEnergy; //0x0490
	uint32_t TorchEnergy; //0x0494
	uint32_t BlastEnergy; //0x0498
	uint32_t CoilEnergy; //0x049C
	uint32_t JetEnergy; //0x04A0
	char pad_04A4[452]; //0x04A4

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x0668

class N00012303
{
public:
	char pad_0000[8]; //0x0000
}; //Size: 0x0008

class uPl000
{
public:
	uint32_t N00012364; //0x0008
	uint32_t N00012C70; //0x000C
	char pad_0010[24]; //0x0010
	float N00012368; //0x0028
	char pad_002C[4820]; //0x002C
	float N000125C3; //0x1300
	float N00012C76; //0x1304
	float N000125C4; //0x1308
	float N00012C79; //0x130C
	char pad_1310[7328]; //0x1310
	float N00012959; //0x2FB0
	char pad_2FB4[1436]; //0x2FB4
	uint32_t AvailableWeapons[9]; //0x3550
	uint32_t N00012A0E; //0x3574
	char pad_3578[4]; //0x3578
	uint32_t N00012A0F; //0x357C
	float mChargeFrame; //0x3580
	uint32_t mChargeLevel; //0x3584
	float mChargeUnkn; //0x3588
	char pad_358C[4780]; //0x358C

	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Function4();
	virtual void Function5();
	virtual void Function6();
	virtual void Function7();
	virtual void Function8();
	virtual void Function9();
}; //Size: 0x4838