#!/usr/bin/make -f
# JQ GAIN - Makefile do plugin (DPF)

NAME = JQGain

FILES_DSP = \
	PluginJQGain.cpp

FILES_UI = \
	UIJQGain.cpp

DPF_PATH = ../../dpf
DPF_TARGET_DIR = ../../bin
DPF_BUILD_DIR = ../../build/JQGain

include $(DPF_PATH)/Makefile.plugins.mk

# VST3 e o principal (Ableton/FL no Mac e Windows). VST2/CLAP/LV2 vem junto.
# AU ainda nao: suporte AUv2 do DPF esta em andamento; VST3 cobre o uso dele.
TARGETS = vst3 vst2 clap lv2

all: $(TARGETS)

include $(DPF_PATH)/Makefile.base.mk
