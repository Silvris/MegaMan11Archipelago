#pragma once
#include "types.h"
// Created with ReClass.NET 1.2 by KN4CK3R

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
	class sRender* mpRender; //0x40190
	void* N000100F0; //0x40198
	void* N000100F1; //0x401A0
	void* N000100F2; //0x401A8
	void* N000100F3; //0x401B0
	char pad_401B8[8]; //0x401B8
	class sPad* mpPad; //0x401C0
	char pad_401C8[56]; //0x401C8
	class sMouse* mpMouse; //0x40200
	class sKeyboard* mpKeyboard; //0x40208
	char pad_40210[176]; //0x40210
	class sGame* mpGame; //0x402C0
	char pad_402C8[32]; //0x402C8
	class sPlayerManager* mpPlayerManager; //0x402E8
	class sEnemyManager* mpEnemyManager; //0x402F0
	char pad_402F8[24]; //0x402F8
	class sStage* mpStage; //0x40310
	char pad_40318[488]; //0x40318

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

class SaveFile
{
public:
	uint64_t SaveHash; //0x0000
	uint32_t GameTimer; //0x0008
	uint32_t Difficulty; //0x000C
	uint32_t ScrewTotal; //0x0010
	uint32_t StageCompletion; //0x0014
	uint32_t WilyStagesUnlocked; //0x0018
	uint32_t WeaponTutorials; //0x001C
	char pad_0020[28]; //0x0020
	uint32_t N00009EBB; //0x003C
	uint32_t BlockManConsumables[8]; //0x0040
	uint32_t AcidManConsumables[8]; //0x0060
	uint32_t ImpactManConsumables[8]; //0x0080
	uint32_t BounceManConsumables[8]; //0x00A0
	uint32_t FuseManConsumables[8]; //0x00C0
	uint32_t TundraManConsumables[8]; //0x00E0
	uint32_t TorchManConsumables[8]; //0x0100
	uint32_t BlastManConsumables[8]; //0x0120
	uint32_t Wily1Consumables[8]; //0x0140
	uint32_t Wily2Consumables[8]; //0x0160
	uint32_t Wily3Consumables[8]; //0x0180
	uint32_t Wily4Consumables[8]; //0x01A0
	uint32_t Lives; //0x01C0
	char pad_01C4[4]; //0x01C4
	uint32_t ETanks; //0x01C8
	uint32_t N00009EED; //0x01CC
	uint32_t MTank; //0x01D0
	uint32_t N00009EEE; //0x01D4
	uint32_t WTanks; //0x01D8
	uint32_t N00009EEF; //0x01DC
	uint32_t EnergyBalancer; //0x01E0
	uint32_t N00009EF0; //0x01E4
	uint32_t PierceProtect; //0x01E8
	uint32_t N00009EF1; //0x01EC
	uint32_t SuperGuard; //0x01F0
	uint32_t N00009EF2; //0x01F4
	uint32_t AutoCharge; //0x01F8
	uint32_t N00009EF3; //0x01FC
	uint32_t EddieCall; //0x0200
	uint32_t N00009EF4; //0x0204
	uint32_t BeatCall; //0x0208
	uint32_t N00009EF5; //0x020C
	uint32_t TankCapacity; //0x0210
	uint32_t N00009EF6; //0x0214
	uint32_t BuddyCallUp; //0x0218
	uint32_t N00009EF7; //0x021C
	uint32_t ScrewsUp; //0x0220
	uint32_t N00009EF8; //0x0224
	uint32_t EnergyUp; //0x0228
	uint32_t N00009EF9; //0x022C
	uint32_t WeaponUp; //0x0230
	uint32_t N00009EFA; //0x0234
	uint32_t ShockAbsorber; //0x0238
	uint32_t N00009EFB; //0x023C
	uint32_t BusterUp; //0x0240
	uint32_t N00009EFC; //0x0244
	uint32_t BalancerNeo; //0x0248
	uint32_t N00009FFA; //0x024C
	uint32_t CoolingFan; //0x0250
	uint32_t N00009FFE; //0x0254
	uint32_t Awakener; //0x0258
	uint32_t N00009FCB; //0x025C
	uint32_t SpeedBoost; //0x0260
	uint32_t N0000A004; //0x0264
	uint32_t PowerShield; //0x0268
	uint32_t N0000A007; //0x026C
	uint32_t EnergyDispenser; //0x0270
	uint32_t N0000A00A; //0x0274
	uint32_t CoolingPlus; //0x0278
	uint32_t N00009FC9; //0x027C
	uint32_t SpikeShoes; //0x0280
	uint32_t N00009FC7; //0x0284
	uint32_t MysteryChip; //0x0288
	uint32_t N00009FC5; //0x028C
	bool EquippedChips[16]; //0x0290
	char pad_02A0[332]; //0x02A0
	uint32_t N00009F2F; //0x03EC
	uint32_t Weapons2; //0x03F0
	char pad_03F4[4]; //0x03F4
}; //Size: 0x03F8

class sSaveDataExt
{
public:
	char pad_0008[6328]; //0x0008
	class SaveFile SaveSlot1; //0x18C0
	class SaveFile SaveSlot2; //0x1CB8
	class SaveFile SaveSlot3; //0x20B0
	class SaveFile SaveSlot4; //0x24A8
	class SaveFile SaveSlot5; //0x28A0
	class SaveFile SaveSlot6; //0x2C98
	class SaveFile SaveSlot7; //0x3090
	class SaveFile SaveSlot8; //0x3488
	class SaveFile CurrentSave; //0x3880
	uint32_t mCurrentSaveSlot; //0x3C78
	char pad_3C7C[3480]; //0x3C7C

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
}; //Size: 0x4A14

class rPropParam
{
public:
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
	float GearCharge; //0x04A4
	char pad_04A8[24]; //0x04A8
	float OverheatRecharge; //0x04C0
	char pad_04C4[420]; //0x04C4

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
	char pad_1310[1304]; //0x1310
	uint32_t N00012668; //0x1828
	char pad_182C[12]; //0x182C
	int32_t mHpMax; //0x1838
	int32_t mHp; //0x183C
	char pad_1840[6000]; //0x1840
	float N00012959; //0x2FB0
	char pad_2FB4[1436]; //0x2FB4
	uint32_t AvailableWeapons[9]; //0x3550
	uint8_t RushJet; //0x3574
	uint8_t RushCoil; //0x3575
	uint16_t N00009A9B; //0x3576
	uint32_t N00012CED; //0x3578
	char pad_357C[40]; //0x357C
	float N00012A0F; //0x35A4
	float mChargeFrame; //0x35A8
	uint32_t mChargeLevel; //0x35AC
	float mChargeUnkn; //0x35B0
	char pad_35B4[4720]; //0x35B4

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
	virtual void Function10();
	virtual void Function11();
	virtual void Function12();
	virtual void Function13();
	virtual void Function14();
	virtual void Function15();
	virtual void Function16();
	virtual void Function17();
	virtual void Function18();
	virtual void Function19();
	virtual void Function20();
	virtual void Function21();
	virtual void Function22();
	virtual void Function23();
	virtual void Function24();
	virtual void Function25();
	virtual void Function26();
	virtual void Function27();
	virtual void Function28();
	virtual void Function29();
	virtual void Function30();
	virtual void Function31();
	virtual void Function32();
	virtual void Function33();
	virtual void Function34();
	virtual void Function35();
	virtual void Function36();
	virtual void Function37();
	virtual void Function38();
	virtual void Function39();
	virtual void Function40();
	virtual void Function41();
	virtual void Function42();
	virtual void Function43();
	virtual void Function44();
	virtual void Function45();
	virtual void Function46();
	virtual void Function47();
	virtual void Function48();
	virtual void Function49();
	virtual void Function50();
	virtual void Function51();
	virtual void Function52();
	virtual void Function53();
	virtual void Function54();
	virtual void Function55();
	virtual void Function56();
	virtual void Function57();
	virtual void Function58();
	virtual void Function59();
	virtual void Function60();
	virtual void Function61();
	virtual void Function62();
	virtual void Function63();
	virtual void Function64();
	virtual void Function65();
	virtual void Function66();
	virtual void SetHPZero();
	virtual void Function68();
	virtual void Function69();
	virtual void PlayerHealth();
	virtual void Function71();
	virtual void Function72();
	virtual void Function73();
	virtual void Function74();
	virtual void Function75();
	virtual void Function76();
	virtual void Function77();
	virtual void Function78();
	virtual void Function79();
	virtual void Function80();
	virtual void Function81();
	virtual void Function82();
	virtual void Function83();
	virtual void Function84();
	virtual void Function85();
	virtual void Function86();
	virtual void Function87();
	virtual void Function88();
	virtual void Function89();
	virtual void Function90();
	virtual void Function91();
	virtual void Function92();
	virtual void Function93();
	virtual void Function94();
	virtual void Function95();
	virtual void Function96();
	virtual void Function97();
	virtual void Function98();
	virtual void Function99();
	virtual void Function100();
	virtual void Function101();
	virtual void Function102();
	virtual void Function103();
	virtual void Function104();
	virtual void Function105();
	virtual void Function106();
	virtual void Function107();
	virtual void Function108();
	virtual void Function109();
	virtual void KillMegaMan();
	virtual void Function111();
	virtual void Function112();
	virtual void Function113();
	virtual void Function114();
}; //Size: 0x4824

class uItem
{
public:
	char pad_0008[40]; //0x0008
	uint64_t mUnitGroup; //0x0030
	char pad_0038[5032]; //0x0038
	uint32_t mItemType; //0x13E0
	uint32_t N00009E31; //0x13E4
	uint32_t N00009DB2; //0x13E8
	char pad_13EC[980]; //0x13EC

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
}; //Size: 0x17C0

class sItemManager
{
public:
	char pad_0008[48]; //0x0008
	uint32_t mItemMax; //0x0038
	char pad_003C[524]; //0x003C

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
}; //Size: 0x0248

class sStage
{
public:
	char pad_0008[48]; //0x0008
	uint32_t State; //0x0038
	char pad_003C[548]; //0x003C
	uint32_t mWarpClearFlag; //0x0260
	char pad_0264[12]; //0x0264
	uint32_t mWarpClearEfcFlag; //0x0270
	char pad_0274[2732]; //0x0274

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
}; //Size: 0x0D20

class sRender
{
public:
	char pad_0000[176]; //0x0000
	void* m_device; //0x00B0
}; //Size: 0x00B8

class EnemyDamage
{
public:
	float MegaBuster; //0x0000
	float BlockDropper; //0x0004
	float AcidBarrier; //0x0008
	float PileDriver; //0x000C
	float BounceBall; //0x0010
	float ScrambleThunder; //0x0014
	float TundraStorm; //0x0018
	float BlazingTorch; //0x001C
	float ChainBlast; //0x0020
	float FinalBuster; //0x0024
}; //Size: 0x0028

class BossDamage
{
public:
	int32_t BusterLv0; //0x0000
	int32_t BusterLv1; //0x0004
	int32_t BusterLv2; //0x0008
	int32_t PowerShot1; //0x000C
	int32_t PowerShot2; //0x0010
	int32_t FinalBuster; //0x0014
	int32_t Block; //0x0018
	int32_t PowerBlock; //0x001C
	int32_t AcidBarrier; //0x0020
	int32_t AcidRain; //0x0024
	int32_t AcidBuster; //0x0028
	int32_t PowerAcidBarrier; //0x002C
	int32_t PowerAcidRain; //0x0030
	int32_t PowerAcidBuster; //0x0034
	int32_t PileDash; //0x0038
	int32_t PileBurst; //0x003C
	int32_t PowerPileDash; //0x0040
	int32_t PowerPileBurst; //0x0044
	int32_t BounceBall; //0x0048
	int32_t PowerBounceBall; //0x004C
	int32_t ThunderShot; //0x0050
	int32_t ThunderBulb; //0x0054
	int32_t ThunderBurst; //0x0058
	int32_t PowerThunderShot; //0x005C
	int32_t PowerThunderBulb; //0x0060
	int32_t PowerThunderBurst; //0x0064
	int32_t TundraStorm; //0x0068
	int32_t PowerTundraStorm; //0x006C
	int32_t TorchRising; //0x0070
	int32_t TorchShot; //0x0074
	int32_t PowerTorchRising; //0x0078
	int32_t PowerTorchShot; //0x007C
	int32_t Blast1; //0x0080
	int32_t Blast2; //0x0084
	int32_t Blast3; //0x0088
	int32_t Blast4; //0x008C
	int32_t PowerBlast; //0x0090
}; //Size: 0x0094

class cEnemyBossParam
{
public:
	uint16_t Version; //0x0008
	char pad_000A[6]; //0x000A
	uint32_t Health; //0x0010
	float Scale; //0x0014
	uint32_t ContactDamage; //0x0018
	float HitboxWidth; //0x001C
	float HitboxHeight; //0x0020
	char pad_0024[12]; //0x0024
	Vector3 HitboxOffset; //0x0030
	char pad_003C[4]; //0x003C
	float N0000A0AC; //0x0040
	float N0000A061; //0x0044
	uint32_t N0000A0AF; //0x0048
	uint32_t N0000A062; //0x004C
	Vector3 N0000A0B2; //0x0050
	char pad_005C[4]; //0x005C
	int32_t Judgement; //0x0060
	float N0000A064; //0x0064
	float N0000A0B8; //0x0068
	bool N0000A065; //0x006C
	char pad_006D[3]; //0x006D
	float Gravity; //0x0070
	uint32_t N0000A066; //0x0074
	bool GravityToggle; //0x0078
	bool WaitingOnPlayer; //0x0079
	bool N0000A0D0; //0x007A
	bool N0000A0CE; //0x007B
	int32_t Size; //0x007C
	int32_t ResistanceAttr; //0x0080
	int32_t WeaknessAttr; //0x0084
	int32_t EffectiveAttr; //0x0088
	class EnemyDamage DamageEnemy; //0x008C
	char pad_00B4[32]; //0x00B4
	int32_t N0000A072; //0x00D4
	int32_t Score; //0x00D8
	uint32_t EnableShadow; //0x00DC
	Vector3 ShadowPosOffset; //0x00E0
	uint32_t N0000A074; //0x00EC
	float ShadowAttenuation; //0x00F0
	char pad_00F4[120]; //0x00F4
	uint32_t N0000A084; //0x016C
	char Name[8]; //0x0170
	char Comment[8]; //0x0178
	char pad_0180[16]; //0x0180
	class BossDamage DamageBoss; //0x0190
	char pad_0224[12]; //0x0224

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
	virtual void Function10();
}; //Size: 0x0230

class KeyboardState
{
public:
	uint32_t On[8]; //0x0000
	uint32_t Old[8]; //0x0020
	uint32_t Trg[8]; //0x0040
	uint32_t Rel[8]; //0x0060
	uint32_t Chg[8]; //0x0080
	uint32_t Repeat[8]; //0x00A0
	char RepeatTime[256][8]; //0x00C0
}; //Size: 0x08C0

class sKeyboard
{
public:
	char pad_0008[304]; //0x0008
	class KeyboardState KeyboardState; //0x0138
	uint32_t mRepeatStartTime; //0x09F8
	uint32_t mRepeatTime; //0x09FC
	char pad_0A00[48]; //0x0A00
	bool mActive; //0x0A30
	char pad_0A31[15]; //0x0A31
	bool mUnkn; //0x0A40
	bool mTabbedOut; //0x0A41
	char pad_0A42[94]; //0x0A42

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
	virtual void Function10();
	virtual void Function11();
	virtual void Function12();
	virtual void Function13();
	virtual void Function14();
	virtual void Function15();
	virtual void Function16();
	virtual void Function17();
	virtual void Function18();
	virtual void Function19();
	virtual void Function20();
	virtual void Function21();
	virtual void Function22();
	virtual void Function23();
	virtual void Function24();
	virtual void Function25();
	virtual void Function26();
	virtual void Function27();
	virtual void Function28();
	virtual void Function29();
	virtual void Function30();
	virtual void Function31();
	virtual void Function32();
	virtual void Function33();
	virtual void Function34();
	virtual void Function35();
	virtual void Function36();
	virtual void Function37();
	virtual void Function38();
	virtual void Function39();
	virtual void Function40();
	virtual void Function41();
	virtual void Function42();
	virtual void Function43();
	virtual void Function44();
	virtual void Function45();
	virtual void Function46();
	virtual void Function47();
	virtual void Function48();
	virtual void Function49();
	virtual void Function50();
	virtual void Function51();
	virtual void Function52();
}; //Size: 0x0AA0

class sMouse
{
public:
	char pad_0008[56]; //0x0008
	bool mMouseVisible; //0x0040
	char pad_0041[103]; //0x0041
	bool mIsVisible; //0x00A8
	bool N0000A2C0; //0x00A9
	bool mActive; //0x00AA
	bool N0000A2C1; //0x00AB
	char pad_00AC[52]; //0x00AC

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
}; //Size: 0x00E0

class uEnemy
{
public:
	char pad_0000[11888]; //0x0000
	class rPropParam* enemyParam; //0x2E70
	char pad_2E78[296]; //0x2E78
}; //Size: 0x2FA0

class uGUIShop
{
public:
	char pad_0000[19704]; //0x0000
	bool ShopVisibleFlags[80]; //0x4CF8
	char pad_4D48[520]; //0x4D48
}; //Size: 0x4F50

class sPad
{
public:
	char pad_0008[3168]; //0x0008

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
}; //Size: 0x0C68

class sPadMap
{
public:
	char pad_0000[320]; //0x0000
}; //Size: 0x0140

class sApp
{
public:
	char pad_0008[10616]; //0x0008
	uint32_t N0000B8AB; //0x2980
	uint8_t N0000BC5D; //0x2984
	bool mFocus; //0x2985
	char pad_2986[330]; //0x2986
	bool N0000B8D5; //0x2AD0
	bool mCursorVisible; //0x2AD1
	bool mChangeCursorVisibility; //0x2AD2
	char pad_2AD3[5]; //0x2AD3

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
}; //Size: 0x2AD8

class N0000BE13
{
public:
	char pad_0000[8]; //0x0000
}; //Size: 0x0008