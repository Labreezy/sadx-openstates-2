#include "savestate.h"
#include "imgui.h"
#include "mod.h"
//logic largely taken to emulate https://github.com/skewbmaster/sadx-open-states-mod


const char slot_count = 9;





void SaveStates::saveToSlot() {
	
	CharObj2* co2 = CharObj2Ptrs[0];
	EntityData1* data = EntityData1Ptrs[0];
	if (!data) return;
	this->slots[this->currentSaveState].position = data->Position;
	this->slots[this->currentSaveState].rotation = data->Rotation;
	this->slots[this->currentSaveState].speed = co2->Speed;
	this->slots[this->currentSaveState].hoverFrames = co2->JumpTime;
	
	this->slots[this->currentSaveState].timeF = TimeFrames;
	this->slots[this->currentSaveState].timeS = TimeSeconds;
	this->slots[this->currentSaveState].timeM = TimeMinutes;
	this->slots[this->currentSaveState].action = data->Action;
	this->slots[this->currentSaveState].next_action = data->NextAction;
	this->slots[this->currentSaveState].status = data->Status;
	this->slots[this->currentSaveState].unk_entitydata1 = data->Unknown;
	this->slots[this->currentSaveState].invuln_time = data->InvulnerableTime;

	this->slots[this->currentSaveState].freecamXRot = FreeCamXRotation;
	this->slots[this->currentSaveState].freecamYRot = FreeCamYRotation;
	this->slots[this->currentSaveState].camPosition = Camera_Data1->Position;
	this->slots[this->currentSaveState].camRotation = Camera_Data1->Rotation;

	this->slots[this->currentSaveState].level = CurrentLevel;
	this->slots[this->currentSaveState].character = CurrentCharacter;
	this->slots[this->currentSaveState].act = CurrentAct;

	this->slots[this->currentSaveState].lives = Lives;
	this->slots[this->currentSaveState].rings = Rings;

	AnimThing tempAnimData = co2->AnimationThing;
	memcpy(&(this->slots[this->currentSaveState].animationData), &tempAnimData, sizeof(PartialAnimThing));
	if (!this->slots[this->currentSaveState].initialized) {
		this->slots[this->currentSaveState].initialized = true;
	}
}

void SaveStates::loadFromSlot() {
	save_struct data = this->slots[this->currentSaveState];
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
		ImGui::Text("Current Slot: %d", this->currentSaveState + 1);
		if (ImGui::ArrowButton("##LeftArrow", ImGuiDir_Left)) {
			if (this->currentSaveState > 0) {
				this->currentSaveState--;
			}
		}
		ImGui::SameLine();
		if (ImGui::ArrowButton("##RightArrow", ImGuiDir_Right)) {
			if (this->currentSaveState < slot_count - 1) {
				this->currentSaveState++;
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
		

