#include "mod.h"
#include "imgui.h"
#include "utils.h"
#include <sstream>


const char* getCurrentStageInfo() {
	if (IsIngame()) {
		std::ostringstream oss;
		int currCharacterID = GetCharacterID(0);
		if (characterNameMap.count(currCharacterID)) {
			oss << characterNameMap.at(currCharacterID);
		}
		else {
			oss << "Character " << currCharacterID;
		}
		oss << " ";
		if (levelNameMap.count(CurrentLevel)) {
			oss << levelNameMap.at(CurrentLevel) << " Act " << CurrentAct + 1;
		}
		else {
			oss << "Level " << CurrentLevel << " Act " << CurrentAct + 1;
		}
		return oss.str().c_str();
	}
	return "N/A";
}

void renderGeneralStatsTab() {
	if (ImGui::BeginTabItem("General")) {

		ImGui::Text("Current Stage: %s", getCurrentStageInfo());
		ImGui::Text("Current GameState: %d", GameState);
		ImGui::EndTabItem();
	}
}

