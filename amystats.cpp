#include "mod.h"
#include "amystats.h"
#include "imgui.h"

bool actionIsAirborne(char action) {
	return (action == 5 || action == 8 || action == 21 || action == 22);
}

void AmyStats::update(EntityData1 *data, CharObj2 *obj)
{
	if (!data || GameState != 15) {
		return;
	}
	if (!this->isAirborne && actionIsAirborne(data->Action)) {
		this->isAirborne = true;
		this->airFSpeedHistory.clear();
	}
	else if (this->isAirborne && !actionIsAirborne(data->Action)) {
		this->isAirborne = false;
		float speedSum = 0.0;
		for (auto it = this->airFSpeedHistory.begin(); it != this->airFSpeedHistory.end(); it++) {
			speedSum += *it;
		}
		this->lastAvgFspeed = speedSum / this->airFSpeedHistory.size();
	}
	if (this->isAirborne) {
		this->airFSpeedHistory.push_back(obj->Speed.x);
	}
	
	this->lastAction = data->Action;
}
void AmyStats::RenderTab() {
	if (ImGui::BeginTabItem("Amy Stats")) {
		if (GameState == 15 || GameState == 16 && CurrentCharacter == Characters_Amy) {
			ImGui::Text("Current Action: %d", this->lastAction);
			ImGui::Text("Last Jump Average Speed: %.03f", this->lastAvgFspeed);
		}
		else if(IsIngame()) {
			ImGui::Text("Gamestate: %d", GameState);
		}
		else {
			ImGui::Text("Gamestate: %d", GameState);
		}
		ImGui::EndTabItem();
	}
}