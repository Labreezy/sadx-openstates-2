#pragma once
#include "mod.h"

//logic largely taken to emulate https://github.com/skewbmaster/sadx-open-states-mod


DataPointer(uint32_t, FreeCamXRotation, 0x3B2C968);
DataPointer(uint32_t, FreeCamYRotation, 0x3B2C96C);
static uint8_t currentSaveState = 0;
#pragma pack(push, 1)
struct PartialAnimThing
{
	short State;
	short field_2;
	short Index;
	short LastIndex;
	short LastIndex2;
	short field_A;
	short field_C;
	short field_E;
	float Frame;
	int dword14;
};
#pragma pack(pop)

struct save_struct {
	
	int lives;
	int rings;
	
	char timeF;
	char timeS;
	char timeM;
	NJS_VECTOR position;
	Rotation3 rotation;
	NJS_VECTOR speed;
	int hoverFrames;
	PartialAnimThing animationData;
	char action;
	char next_action;
	char unk_entitydata1;
	short status;
	short invuln_time;

	short freecamXRot;
	short freecamYRot;
	NJS_VECTOR camPosition;
	Rotation3 camRotation;

	unsigned short level;
	unsigned char act;
	unsigned char character;
	bool initialized;
};



class SaveStates {
	public: 
		SaveStates() {
			this->currentSaveState = 0;
		}
		static SaveStates* instance;
		uint8_t currentSaveState;
		save_struct slots[9];
		static bool isTabOpen;
		void saveToSlot();
		void loadFromSlot();
		void RenderTab();
};