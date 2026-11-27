#pragma once

namespace ItemID {
	enum ItemID {
		OneUp = 0,
		HealthEnergyS = 1,
		HealthEnergyL = 2,
		WeaponEnergyS = 3,
		WeaponEnergyL = 4,
		SmallGearRefresh = 5,
		BigGearRefresh = 6,
		ETank = 7,
		MTank = 8,
		WTank = 9,
		SmallScrew = 12,
		BigScrew = 13,
	};
}

namespace ShopID {
	enum ShopID {
		OneUp = 0,
		ETank = 1,
		MTank = 2,
		WTank = 3,
		EnergyBalancer = 4,
		PierceProtect = 5,
		SuperGuard = 6,
		AutoCharge = 7,
		EddieCall = 8,
		BeatCall = 9,
		TankCapacity = 10,
		BuddyCallUp = 11,
		ScrewsUp = 12,
		EnergyUp = 13,
		WeaponUp = 14,
		ShockAbsorber = 15,
		BusterPlus = 16,
		BalancerNeo = 17,
		CoolingFan = 18,
		Awakener = 19,
		SpeedGearBoost = 20,
		PowerShield = 21,
		EnergyDispenser = 22,
		CoolingPlus = 23,
		SpikeShoes = 24,
		Mystery = 25,
	};
}

namespace APItem {
	enum APItem {
		BlockDropper = 0x1,
		AcidBarrier = 0x2,
		PileDriver = 0x3,
		BounceBall = 0x4,
		ScrambleThunder = 0x5,
		TundraStorm = 0x6,
		BlazingTorch = 0x7,
		ChainBlast = 0x8,
		RushCoil = 0x11,
		RushJet = 0x12,
		SpeedGear = 0x13,
		PowerGear = 0x14,
		ChargeBuster = 0x15,
		OneUp = 0x20,
		WeaponEnergy = 0x21,
		HealthEnergy = 0x22,
		ETank = 0x23,
		WTank = 0x24,
		SmallBolt = 0x25,
		BigBolt = 0x26,
		EnergyBalancer = 0x30,
		EnergyBalancerNeo = 0x31,
		AutoCharge = 0x32,
		BusterPlus = 0x33,
		PowerShield = 0x34,
		SpikeBoots = 0x35,
		ShockAbsorber = 0x36,
		SpeedGearBooster = 0x37,
		EnergyDispenser = 0x38,
		Awakener = 0x39,
		ScrewsUp = 0x3A,
		HealthUp = 0x3B,
		WeaponUp = 0x3C,
		CoolingFan = 0x3D,
		CoolingPlus = 0x3E,
		Mystery = 0x3F,
		BuddyPlus = 0x40,
		TankContainer = 0x41,
		LivesSchem = 0x42,
		ETankSchem = 0x43,
		MTankSchem = 0x44,
		WTankSchem = 0x45,
		PierceProtectSchem = 0x46,
		SuperGuardSchem = 0x47,
		EddieCallSchem = 0x48,
		BeatCallSchem = 0x49,
		GearMedal = 0x4A,

		BlockMan = 0x101,
		AcidMan = 0x102,
		ImpactMan = 0x103,
		BounceMan = 0x104,
		FuseMan = 0x105,
		TundraMan = 0x106,
		TorchMan = 0x107,
		BlastMan = 0x108,
	};
}

namespace StageNo {
	enum StageNo {
		None = 0,
		BlockMan = 1,
		AcidMan = 2,
		ImpactMan = 3,
		BounceMan = 4,
		FuseMan = 5,
		TundraMan = 6,
		TorchMan = 7,
		BlastMan = 8,
		Wily1 = 9,
		Wily2 = 10,
		Wily3 = 11,
		Wily4 = 12,
		IntroSequence = 13,
		WilySelect = 14,
		WilySequence = 16,

		TitleScreen = 19,
		Intro = 21,
		StageSelect = 22,
	};
}

namespace GoalFlags {
	enum GoalFlags {
		RobotMasters = 1,
		Weapons = 2,
		Medals = 4,
	};
}