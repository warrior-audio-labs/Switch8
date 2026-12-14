#include "plugin.hpp"
#include <osdialog.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>

// Switch8 (Warrior Audio Labs): mono 1-of-8 selector switch for sound
// sources and modulation. Selector knob + Previous/Next buttons +
// Select CV (absolute, 0V = Input 1) + Trigger Advance share one selector
// state; latching Mute switch and momentary Mute Gate silence the output
// without moving the selection. Fixed ~0.5 ms de-click output smoothing.
// Param/input/output enum order = panel creation (tab) order.

static float swSan(float v) { return std::isfinite(v) ? v : 0.f; }
static int swClampi(int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); }
static float swClampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
static bool parseFirstFloat(const std::string& s, float* out) {
	const char* c = s.c_str();
	while (*c && !((*c >= '0' && *c <= '9') || *c == '-' || *c == '+')) c++;
	if (!*c) return false;
	char* end = nullptr;
	float v = std::strtof(c, &end);
	if (end == c || !std::isfinite(v)) return false;
	*out = v;
	return true;
}

struct Switch8 : Module {
	enum ParamId {
		SELECTOR_PARAM,
		PREVIOUS_PARAM,
		NEXT_PARAM,
		MUTE_PARAM,
		PARAMS_LEN
	};
	enum InputId {
		SELECT_CV_INPUT,
		TRIGGER_ADVANCE_INPUT,
		MUTE_GATE_INPUT,
		ENUMS(INPUT_1, 8),
		INPUTS_LEN
	};
	enum OutputId {
		OUTPUT,
		OUTPUTS_LEN
	};
	enum LightId { LIGHTS_LEN };

	dsp::SchmittTrigger prevTrig;
	dsp::SchmittTrigger nextTrig;
	dsp::SchmittTrigger advTrig;
	float smoothState = 0.f;

	struct SelectorQuantity : ParamQuantity {
		std::string getDisplayValueString() override {
			auto* m = dynamic_cast<Switch8*>(module);
			int idx = m ? m->effIndex() : swClampi((int) std::round(getValue()), 0, 7);
			return string::f("Input %d", idx + 1);
		}
		void setDisplayValueString(std::string s) override {
			float v = 0.f;
			if (parseFirstFloat(s, &v))
				setValue(swClampf(std::round(v) - 1.f, getMinValue(), getMaxValue()));
		}
	};

	Switch8() {
		config(PARAMS_LEN, INPUTS_LEN, OUTPUTS_LEN, LIGHTS_LEN);
		configParam<SelectorQuantity>(SELECTOR_PARAM, 0.f, 7.f, 0.f, "Selector");
		getParamQuantity(SELECTOR_PARAM)->snapEnabled = true;
		configButton(PREVIOUS_PARAM, "Previous input");
		configButton(NEXT_PARAM, "Next input");
		configSwitch(MUTE_PARAM, 0.f, 1.f, 0.f, "Mute", {"Off", "On"});

		configInput(SELECT_CV_INPUT, "Select CV Input");
		configInput(TRIGGER_ADVANCE_INPUT, "Trigger Advance Input");
		configInput(MUTE_GATE_INPUT, "Mute Gate Input");
		for (int i = 0; i < 8; i++)
			configInput(INPUT_1 + i, string::f("Input %d", i + 1));
		configOutput(OUTPUT, "Output");
	}

	float paramVal(int pid) { return swSan(params[pid].getValue()); }
	bool connected(int iid) { return inputs[iid].isConnected(); }
	int knobIndex() { return swClampi((int) std::round(paramVal(SELECTOR_PARAM)), 0, 7); }
	int effIndex() {
		if (connected(SELECT_CV_INPUT))
			return swClampi((int) std::round(swSan(inputs[SELECT_CV_INPUT].getVoltage())), 0, 7);
		return knobIndex();
	}
	void setKnobIndex(int idx) {
		params[SELECTOR_PARAM].setValue((float) swClampi(idx, 0, 7));
	}

	void process(const ProcessArgs& args) override {
		int idx = knobIndex();
		if (prevTrig.process(paramVal(PREVIOUS_PARAM) > 0.5f ? 1.f : 0.f))
			idx = (idx + 7) % 8;
		if (nextTrig.process(paramVal(NEXT_PARAM) > 0.5f ? 1.f : 0.f))
			idx = (idx + 1) % 8;
		if (advTrig.process(inputs[TRIGGER_ADVANCE_INPUT].getVoltage()))
			idx = (idx + 1) % 8;
		setKnobIndex(idx);

		int eff = effIndex();
		bool muted = paramVal(MUTE_PARAM) > 0.5f
			|| (connected(MUTE_GATE_INPUT) && inputs[MUTE_GATE_INPUT].getVoltage() >= 1.f);

		float target = 0.f;
		if (!muted) {
			int iid = INPUT_1 + eff;
			target = connected(iid) ? swSan(inputs[iid].getVoltage()) : 0.f;
		}
		float sr = args.sampleRate > 0.f ? args.sampleRate : 48000.f;
		float c = 1.f - std::exp(-1.f / (0.0005f * sr));
		smoothState = swSan(smoothState + c * (target - smoothState));
		outputs[OUTPUT].setVoltage(swClampf(smoothState, -10.f, 10.f));
	}

	void onReset() override {
		Module::onReset();
		smoothState = 0.f;
		prevTrig.reset();
		nextTrig.reset();
		advTrig.reset();
	}

	json_t* dataToJson() override {
		json_t* rootJ = json_object();
		json_object_set_new(rootJ, "selector", json_integer(knobIndex()));
		json_object_set_new(rootJ, "mute", json_boolean(paramVal(MUTE_PARAM) > 0.5f));
		return rootJ;
	}
	void dataFromJson(json_t* rootJ) override {
		if (!rootJ) return;
		json_t* v;
		if ((v = json_object_get(rootJ, "selector")) && json_is_integer(v))
			setKnobIndex((int) json_integer_value(v));
		if ((v = json_object_get(rootJ, "mute")) && json_is_boolean(v))
			params[MUTE_PARAM].setValue(json_boolean_value(v) ? 1.f : 0.f);
	}
};

struct Switch8Widget : ModuleWidget {
	Switch8Widget(Switch8* module) {
		setModule(module);
		setPanel(createPanel(asset::plugin(pluginInstance, "res/Switch8.svg")));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
		addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, box.size.y - RACK_GRID_WIDTH)));
		addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, box.size.y - RACK_GRID_WIDTH)));

		// Selector cluster (top row)
		addParam(createParamCentered<RoundBlackSnapKnob>(Vec(45.f, 52.f), module, Switch8::SELECTOR_PARAM));
		addParam(createParamCentered<VCVButton>(Vec(110.f, 52.f), module, Switch8::PREVIOUS_PARAM));
		addParam(createParamCentered<VCVButton>(Vec(155.f, 52.f), module, Switch8::NEXT_PARAM));
		addParam(createParamCentered<CKSS>(Vec(220.f, 52.f), module, Switch8::MUTE_PARAM));

		// Control inputs + output (middle row)
		addInput(createInputCentered<PJ301MPort>(Vec(45.f, 140.f), module, Switch8::SELECT_CV_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(110.f, 140.f), module, Switch8::TRIGGER_ADVANCE_INPUT));
		addInput(createInputCentered<PJ301MPort>(Vec(175.f, 140.f), module, Switch8::MUTE_GATE_INPUT));
		addOutput(createOutputCentered<PJ301MPort>(Vec(235.f, 140.f), module, Switch8::OUTPUT));

		// Source inputs 1-4 (upper row), 5-8 (lower row)
		addInput(createInputCentered<PJ301MPort>(Vec(40.f, 235.f), module, Switch8::INPUT_1 + 0));
		addInput(createInputCentered<PJ301MPort>(Vec(105.f, 235.f), module, Switch8::INPUT_1 + 1));
		addInput(createInputCentered<PJ301MPort>(Vec(170.f, 235.f), module, Switch8::INPUT_1 + 2));
		addInput(createInputCentered<PJ301MPort>(Vec(235.f, 235.f), module, Switch8::INPUT_1 + 3));
		addInput(createInputCentered<PJ301MPort>(Vec(40.f, 320.f), module, Switch8::INPUT_1 + 4));
		addInput(createInputCentered<PJ301MPort>(Vec(105.f, 320.f), module, Switch8::INPUT_1 + 5));
		addInput(createInputCentered<PJ301MPort>(Vec(170.f, 320.f), module, Switch8::INPUT_1 + 6));
		addInput(createInputCentered<PJ301MPort>(Vec(235.f, 320.f), module, Switch8::INPUT_1 + 7));
	}

	void appendContextMenu(Menu* menu) override {
		auto* m = dynamic_cast<Switch8*>(module);
		if (!m) return;
		menu->addChild(new MenuSeparator);
		menu->addChild(createMenuItem("Export config...", "", [=]() {
			char* path = osdialog_file(OSDIALOG_SAVE, NULL, "switch8-config.json", NULL);
			if (!path) return;
			FILE* f = std::fopen(path, "w");
			free(path);
			if (!f) return;
			json_t* rootJ = m->dataToJson();
			json_dumpf(rootJ, f, JSON_INDENT(2));
			std::fclose(f);
			json_decref(rootJ);
		}));
		menu->addChild(createMenuItem("Import config...", "", [=]() {
			char* path = osdialog_file(OSDIALOG_OPEN, NULL, NULL, NULL);
			if (!path) return;
			json_error_t error;
			json_t* rootJ = json_load_file(path, 0, &error);
			free(path);
			if (!rootJ) return;
			m->dataFromJson(rootJ);
			json_decref(rootJ);
		}));
	}
};

Model* modelSwitch8 = createModel<Switch8, Switch8Widget>("Switch8");
