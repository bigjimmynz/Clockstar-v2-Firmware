#include "TronBackground.h"

static lv_obj_t* tronBar(lv_obj_t* parent, int x, int y, int w, int h, lv_color_t color){
	lv_obj_t* bar = lv_obj_create(parent);
	lv_obj_remove_style_all(bar);
	lv_obj_add_flag(bar, LV_OBJ_FLAG_FLOATING);
	lv_obj_clear_flag(bar, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
	lv_obj_set_pos(bar, x, y);
	lv_obj_set_size(bar, w, h);
	lv_obj_set_style_bg_color(bar, color, 0);
	lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, 0);
	lv_obj_move_background(bar);
	return bar;
}

/** Tron grid floor, horizon and corner brackets. Plain rectangles only (LV_USE_LINE is off). */
void tronBackground(lv_obj_t* parent){
	const lv_color_t cyan = lv_color_make(0, 230, 255);
	const lv_color_t dim = lv_color_make(0, 62, 82);
	const lv_color_t orange = lv_color_make(255, 110, 0);

	// Floor grid: rows spread out towards the viewer, columns evenly spaced
	for(int x = 0; x <= 128; x += 16){
		tronBar(parent, x == 128 ? 127 : x, 84, 1, 44, dim);
	}
	static constexpr int Rows[] = { 90, 97, 106, 117 };
	for(int y : Rows){
		tronBar(parent, 0, y, 128, 1, dim);
	}

	// Horizon: cyan line with an orange core
	tronBar(parent, 0, 84, 128, 1, cyan);
	tronBar(parent, 40, 84, 48, 1, orange);

	// Bottom corner brackets
	tronBar(parent, 1, 126, 10, 1, cyan);
	tronBar(parent, 1, 117, 1, 10, cyan);
	tronBar(parent, 117, 126, 10, 1, cyan);
	tronBar(parent, 126, 117, 1, 10, cyan);
}

