#include "ClockLabelBig.h"

namespace {
constexpr int DigitW = 18;
constexpr int DigitH = 30;
constexpr int Thick = 3;
constexpr int DigitX[4] = { 0, 23, 58, 81 };
constexpr int DotX = 48;
constexpr int DotY[2] = { 8, 19 };
constexpr int DotSize = 4;
constexpr int TotalW = 99;

// x, y, w, h for segments a b c d e f g
constexpr int Geo[7][4] = {
		{ 2, 0, DigitW - 4, Thick },                      // a top
		{ DigitW - Thick, 2, Thick, 12 },                 // b upper right
		{ DigitW - Thick, 16, Thick, 12 },                // c lower right
		{ 2, DigitH - Thick, DigitW - 4, Thick },         // d bottom
		{ 0, 16, Thick, 12 },                             // e lower left
		{ 0, 2, Thick, 12 },                              // f upper left
		{ 2, 13, DigitW - 4, Thick },                     // g middle
};

// bit 0 = a ... bit 6 = g
constexpr uint8_t Masks[10] = {
		0b0111111, 0b0000110, 0b1011011, 0b1001111, 0b1100110,
		0b1101101, 0b1111101, 0b0000111, 0b1111111, 0b1101111
};

const lv_color_t On = LV_COLOR_MAKE(0, 230, 255);
const lv_color_t Off = LV_COLOR_MAKE(0, 30, 42);

lv_obj_t* makeBox(lv_obj_t* parent, int x, int y, int w, int h){
	lv_obj_t* o = lv_obj_create(parent);
	lv_obj_remove_style_all(o);
	lv_obj_clear_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_pos(o, x, y);
	lv_obj_set_size(o, w, h);
	lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
	lv_obj_set_style_bg_color(o, Off, 0);
	return o;
}
}

ClockLabelBig::ClockLabelBig(lv_obj_t* parent) : ClockLabel(parent){
	lv_obj_set_size(obj, TotalW, DigitH);
	lv_obj_clear_flag(obj, LV_OBJ_FLAG_SCROLLABLE);

	for(int d = 0; d < NumDigits; d++){
		for(int s = 0; s < NumSegs; s++){
			segs[d][s] = makeBox(obj, DigitX[d] + Geo[s][0], Geo[s][1], Geo[s][2], Geo[s][3]);
		}
	}
	for(int i = 0; i < NumDots; i++){
		dots[i] = makeBox(obj, DotX, DotY[i], DotSize, DotSize);
	}

	updateTime(ts.getTime());
}

void ClockLabelBig::updateUI(const char* clockText){
	static constexpr int DigitIdx[4] = { 0, 1, 3, 4 }; // positions in "HH:MM"

	for(int d = 0; d < NumDigits; d++){
		char c = clockText[DigitIdx[d]];
		if(c == shown[d]) continue;
		shown[d] = c;

		uint8_t mask = (c >= '0' && c <= '9') ? Masks[c - '0'] : 0;
		for(int s = 0; s < NumSegs; s++){
			lv_obj_set_style_bg_color(segs[d][s], (mask >> s) & 1 ? On : Off, 0);
		}
	}

	char colon = clockText[2];
	if(colon != shown[NumDigits]){
		shown[NumDigits] = colon;
		for(auto dot : dots){
			lv_obj_set_style_bg_color(dot, colon == ':' ? On : Off, 0);
		}
	}
}
