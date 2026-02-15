#pragma once
#include <vector>

class AmyStats {
public:
	AmyStats() {};
	float FSpeed;
	float VSpeed;
	bool isAirborne;
	std::vector<float> airFSpeedHistory;
	float lastAvgFspeed;
	char lastAction;
	void update(EntityData1 *data, CharObj2 *obj);
	void RenderTab();
};