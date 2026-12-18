#ifndef CLOCKSTAR_FIRMWARE_STOPWATCH_H
#define CLOCKSTAR_FIRMWARE_STOPWATCH_H

#include <cstdint>
#include <vector>
#include "LV_Interface/LVScreen.h"
#include "Util/Events.h"

/**
 * Stopwatch with laps.
 * Select: start / stop. Down: lap while running, reset while stopped. Alt: back to menu.
 * State is static, so the stopwatch keeps running when the screen is left.
 */
class Stopwatch : public LVScreen {
public:
	Stopwatch();
	virtual ~Stopwatch();

private:
	void onStart() override;
	void onStop() override;
	void loop() override;

	void toggle();
	void lapOrReset();
	void refresh(bool force);
	static uint32_t elapsed();

	lv_obj_t* bg;
	lv_obj_t* timeLabel;
	lv_obj_t* centiLabel;
	lv_obj_t* lapLabel;
	lv_obj_t* hintLabel;

	EventQueue queue;

	// Persistent state
	static bool running;
	static uint32_t startMs;     // millis() when the current run began
	static uint32_t accumulated; // ms from earlier runs
	static std::vector<uint32_t> laps; // cumulative elapsed ms at each lap

	uint32_t lastShown = UINT32_MAX;
	static constexpr uint8_t MaxLaps = 99;
	static constexpr uint8_t ShownLaps = 4;
};

#endif //CLOCKSTAR_FIRMWARE_STOPWATCH_H
