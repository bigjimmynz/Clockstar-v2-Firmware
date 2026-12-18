#include "ClockLabelBig.h"
#include "LV_Interface/FSLVGL.h"

ClockLabelBig::ClockLabelBig(lv_obj_t* parent) : ClockLabel(parent){
	lv_obj_set_size(obj, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
	lv_obj_set_flex_flow(obj, LV_FLEX_FLOW_ROW);
	lv_obj_set_flex_align(obj, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START);
	lv_obj_set_style_pad_gap(obj, 3, 0);

	for(auto& icon : icons){
		icon = lv_img_create(obj);
		// Tron: tint the digit glyphs electric cyan (alpha of the glyph is preserved)
		lv_obj_set_style_img_recolor(icon, lv_color_make(0, 230, 255), 0);
		lv_obj_set_style_img_recolor_opa(icon, LV_OPA_COVER, 0);
	}

	updateTime(ts.getTime());
}

void ClockLabelBig::updateUI(const char* clockText){
	for(uint8_t i = 0; i < NumIcons; i++){
		lv_img_set_src(icons[i], getPath(clockText[i]));
	}
}

constexpr const char* ClockLabelBig::getPath(char c){
	if(c >= '0' && c <= '9'){
		return IconPaths[c - '0'];
	}else if(c == ':'){
		return IconPaths[10];
	}else{
		return IconPaths[11];
	}
}

