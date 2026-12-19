#ifndef CLOCKSTAR_FIRMWARE_CLOCKLABELBIG_H
#define CLOCKSTAR_FIRMWARE_CLOCKLABELBIG_H

#include "ClockLabel.h"

/** Tron-style clock: thin seven-segment digits drawn from rectangles, lit segments in cyan, unlit ones barely visible. */
class ClockLabelBig : public ClockLabel {
public:
	explicit ClockLabelBig(lv_obj_t* parent);
	~ClockLabelBig() override = default;
private:
	void updateUI(const char* clockText) override;

	static constexpr uint8_t NumDigits = 4;
	static constexpr uint8_t NumSegs = 7;
	static constexpr uint8_t NumDots = 2;

	lv_obj_t* segs[NumDigits][NumSegs]{};
	lv_obj_t* dots[NumDots]{};
	char shown[NumDigits + 1]{};
};


#endif //CLOCKSTAR_FIRMWARE_CLOCKLABELBIG_H
