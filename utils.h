#pragma once
#include "SADXEnumsNew.h"
#include <map>
static std::map<int, const char*>characterNameMap = {
	{Characters_Amy, "Amy"},
	{Characters_Big, "Big"},
	{Characters_Gamma, "Gamma"},
	{Characters_Sonic, "Sonic"},
	{Characters_Knuckles, "Knuckles"},
	{Characters_Tails, "Tails"},
	{Characters_MetalSonic, "Metal Sonic"}
};

static std::map<int, const char*>levelNameMap = {
	{LevelIDs_Casinopolis, "Casinopolis"},
	{LevelIDs_EggCarrierInside, "Egg Carrier Interior"},
	{LevelIDs_EggCarrierOutside, "Egg Carrier Exterior"},
	{LevelIDs_EmeraldCoast, "Emerald Coast"},
	{LevelIDs_FinalEgg, "Final Egg"},
	{LevelIDs_HedgehogHammer, "Hedgehog Hammer"},
	{LevelIDs_HotShelter, "Hot Shelter"},
	{LevelIDs_IceCap, "Ice Cap"},
	{LevelIDs_LostWorld, "Lost World"},
	{LevelIDs_MysticRuins, "Mystic Ruins"},
	{LevelIDs_Past, "The Past"},
	{LevelIDs_RedMountain, "Red Mountain"},
	{LevelIDs_SandHill, "Sand Hill"},
	{LevelIDs_SpeedHighway, "Speed Highway"},
	{LevelIDs_StationSquare, "Station Square"},
	{LevelIDs_TwinklePark, "Twinkle Park"},
	{LevelIDs_WindyValley, "Windy Valley"}
};

const char* getCurrentStageInfo();

void renderGeneralStatsTab();