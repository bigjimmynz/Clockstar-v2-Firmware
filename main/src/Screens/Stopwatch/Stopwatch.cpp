#include "Stopwatch.h"
#include "Theme/TronBackground.h"
#include <cstdio>
#include <string>
#include "Util/Services.h"
#include "Util/stdafx.h"
#include "Devices/Input.h"
#include "Services/SleepMan.h"
#include "Screens/MainMenu/MainMenu.h"
#include "Theme/theme.h"

bool Stopwatch::running = false;
uint32_t Stopwatch::startMs = 0;
uint32_t Stopwatch::accumulated = 0;
std::vector<uint32_t> Stopwatch::laps;

Stopwatch::Stopwatch() : queue(4){
	bg = lv_obj_create(*this);
	lv_obj_set_pos(bg, 0, 0);
	lv_obj_set_size(bg, 128, 128);
	lv_obj_set_style_bg_color(bg, lv_color_black(), 0);
	lv_obj_set_style_bg_opa(bg, LV_OPA_COVER, 0);
	lv_obj_set_style_border_width(bg, 0, 0);
	lv_obj_set_style_pad_all(bg, 0, 0);
	lv_obj_clear_flag(bg, LV_OBJ_FLAG_SCROLLABLE);
	tronBackground(bg);

	timeLabel = lv_label_create(bg);
	lv_obj_set_style_text_font(timeLabel, &clockfont, 0);
	lv_obj_set_style_text_color(timeLabel, lv_color_white(), 0);
	lv_obj_set_pos(timeLabel, 8, 14);

	centiLabel = lv_label_create(bg);
	lv_obj_set_style_text_font(centiLabel, &devin, 0);
	lv_obj_set_style_text_color(centiLabel, lv_color_make(0xAA, 0xAA, 0xAA), 0);
	lv_obj_set_pos(centiLabel, 8, 44);

	lapLabel = lv_label_create(bg);
	lv_obj_set_style_text_font(lapLabel, &devin, 0);
	lv_obj_set_style_text_color(lapLabel, lv_color_white(), 0);
	lv_obj_set_style_text_line_space(lapLabel, 3, 0);
	lv_obj_set_pos(lapLabel, 8, 60);

	hintLabel = lv_label_create(bg);
	lv_obj_set_style_text_font(hintLabel, &devin, 0);
	lv_obj_set_style_text_color(hintLabel, lv_color_make(0x80, 0x80, 0x80), 0);
	lv_obj_set_pos(hintLabel, 8, 114);

	refresh(true);
}

Stopwatch::~Stopwatch(){}

uint32_t Stopwatch::elapsed(){
	return running ? accumulated + (uint32_t) (millis() - startMs) : accumulated;
}

void Stopwatch::onStart(){
	auto sleep = (SleepMan*) Services.get(Service::Sleep);
	sleep->enAutoSleep(false);
	Events::listen(Facility::Input, &queue);
}

void Stopwatch::onStop(){
	Events::unlisten(&queue);

	// Keep the screen on only while it is being used; a running stopwatch keeps counting in the background.
	auto sleep = (SleepMan*) Services.get(Service::Sleep);
	sleep->enAutoSleep(true);
}

void Stopwatch::toggle(){
	if(running){
		accumulated += (uint32_t) (millis() - startMs);
		running = false;
	}else{
		startMs = millis();
		running = true;
	}
	refresh(true);
}

void Stopwatch::lapOrReset(){
	if(running){
		if(laps.size() < MaxLaps){
			laps.push_back(elapsed());
		}
	}else{
		accumulated = 0;
		laps.clear();
	}
	refresh(true);
}

void Stopwatch::refresh(bool force){
	const uint32_t ms = elapsed();
	const uint32_t centi = ms / 10;
	if(!force && centi == lastShown) return;
	lastShown = centi;

	const uint32_t totalSec = ms / 1000;
	char buf[16];
	snprintf(buf, sizeof(buf), "%02lu:%02lu", (unsigned long) ((totalSec / 60) % 100), (unsigned long) (totalSec % 60));
	lv_label_set_text(timeLabel, buf);

	snprintf(buf, sizeof(buf), ".%02lu", (unsigned long) (centi % 100));
	lv_label_set_text(centiLabel, buf);

	if(!force) return; // laps and hint only change on button presses

	std::string lapText;
	const size_t n = laps.size();
	const size_t first = n > ShownLaps ? n - ShownLaps : 0;
	for(size_t i = n; i > first; i--){
		const uint32_t lapTotal = laps[i - 1];
		const uint32_t lapSplit = lapTotal - (i >= 2 ? laps[i - 2] : 0);
		const uint32_t s = lapSplit / 1000;
		snprintf(buf, sizeof(buf), "%02lu:%02lu.%02lu", (unsigned long) (s / 60 % 100), (unsigned long) (s % 60),
				 (unsigned long) (lapSplit % 1000 / 10));
		char line[32];
		snprintf(line, sizeof(line), "%2u  %s\n", (unsigned) i, buf);
		lapText += line;
	}
	lv_label_set_text(lapLabel, lapText.c_str());

	lv_label_set_text(hintLabel, running ? "SEL stop  DN lap" : "SEL start  DN reset");
}

void Stopwatch::loop(){
	Event evt{};
	while(queue.get(evt, 0)){
		if(evt.facility == Facility::Input){
			auto data = (Input::Data*) evt.data;
			if(data->action == Input::Data::Press){
				if(data->btn == Input::Select){
					toggle();
				}else if(data->btn == Input::Down){
					lapOrReset();
				}else if(data->btn == Input::Alt){
					free(evt.data);
					transition([](){ return std::make_unique<MainMenu>(); });
					return;
				}
			}
		}
		free(evt.data);
	}

	if(running){
		refresh(false);
	}
}
