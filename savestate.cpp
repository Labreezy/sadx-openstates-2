#include "savestate.h"
#include "imgui.h"
#include "mod.h"
//logic largely taken to emulate https://github.com/skewbmaster/sadx-open-states-mod


const char slot_count = 9;
static uint8_t currentSaveState = 0;




void SaveStates::saveToSlot() {
	
	CharObj2* co2 = CharObj2Ptrs[0];
	EntityData1* data = EntityData1Ptrs[0];
	if (!data) return;
	this->slots[currentSaveState].position = data->Position;
	this->slots[currentSaveState].rotation = data->Rotation;
	this->slots[currentSaveState].speed = co2->Speed;
	this->slots[currentSaveState].hoverFrames = co2->JumpTime;
	
	this->slots[currentSaveState].timeF = TimeFrames;
	this->slots[currentSaveState].timeS = TimeSeconds;
	this->slots[currentSaveState].timeM = TimeMinutes;
	this->slots[currentSaveState].action = data->Action;
	this->slots[currentSaveState].next_action = data->NextAction;
	this->slots[currentSaveState].status = data->Status;
	this->slots[currentSaveState].unk_entitydata1 = data->Unknown;
	this->slots[currentSaveState].invuln_time = data->InvulnerableTime;

	this->slots[currentSaveState].freecamXRot = FreeCamXRotation;
	this->slots[currentSaveState].freecamYRot = FreeCamYRotation;
	this->slots[currentSaveState].camPosition = Camera_Data1->Position;
	this->slots[currentSaveState].camRotation = Camera_Data1->Rotation;

	this->slots[currentSaveState].level = CurrentLevel;
	this->slots[currentSaveState].character = CurrentCharacter;
	this->slots[currentSaveState].act = CurrentAct;

	this->slots[currentSaveState].lives = Lives;
	this->slots[currentSaveState].rings = Rings;

	AnimThing tempAnimData = co2->AnimationThing;
	memcpy(&(this->slots[currentSaveState].animationData), &tempAnimData, sizeof(PartialAnimThing));
	if (!this->slots[currentSaveState].initialized) {
		this->slots[currentSaveState].initialized = true;
	}
}

void SaveStates::loadFromSlot() {
	save_struct data = this->slots[currentSaveState];
	if (!data.initialized) {
		return;
	}
	if (!CharObj2Ptrs[0]) {
		return;
	}
	//unsure whether this is a good idea or not, probably?
	if (data.level != CurrentLevel) {
		PrintDebug("Level Mismatch!");
		return;
	}
	if (data.character != CurrentCharacter) {
		PrintDebug("Character Mismatch!");
		return;
	}
	if (data.act != CurrentAct) {
		PrintDebug("Act Mismatch!");
		return;
	}

	PositionPlayer(0, data.position.x, data.position.y, data.position.z);
	EntityData1Ptrs[0]->Rotation = data.rotation;
	CharObj2Ptrs[0]->Speed = data.speed;
	CharObj2Ptrs[0]->JumpTime = data.hoverFrames;
	
	Lives = data.lives;
	Rings = data.rings;

	TimeFrames = data.timeF;
	TimeSeconds = data.timeS;
	TimeMinutes = data.timeM;

	EntityData1Ptrs[0]->Action = data.action;
	EntityData1Ptrs[0]->NextAction = data.next_action;
	EntityData1Ptrs[0]->Unknown = data.unk_entitydata1;
	EntityData1Ptrs[0]->Status = data.status;
	EntityData1Ptrs[0]->InvulnerableTime = data.invuln_time;

	FreeCamXRotation = data.freecamXRot;
	FreeCamYRotation = data.freecamYRot;
	Camera_Data1->Position = data.camPosition;
	Camera_Data1->Rotation = data.camRotation;

}

void SaveStates::RenderTab() {
	if (ImGui::BeginTabItem("Savestate Controls")) {
		ImGui::Text("Current Slot: %d", currentSaveState + 1);
		if (ImGui::ArrowButton("##LeftArrow", ImGuiDir_Left)) {
			if (currentSaveState > 0) {
				currentSaveState--;
			}
		}
		ImGui::SameLine();
		if (ImGui::ArrowButton("##RightArrow", ImGuiDir_Right)) {
			if (currentSaveState < slot_count - 1) {
				currentSaveState++;
			}
		}
		if (!(IsIngame() && GameState == 15)) {
			ImGui::BeginDisabled();
		}
		if (ImGui::Button("Save")) {
			SaveStates::saveToSlot();
		}
		ImGui::SameLine();
		if (ImGui::Button("Load")) {
			SaveStates::loadFromSlot();
		}
		if (!(IsIngame() && GameState == 15)) {
			ImGui::EndDisabled();
		}
		ImGui::EndTabItem();
	}
}
		

