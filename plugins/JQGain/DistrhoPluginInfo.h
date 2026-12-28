/*
 * JQ GAIN - volume sem distorcer (DPF: VST3/VST2/CLAP/LV2 do mesmo codigo)
 * Copyright (C) 2026 DJ Joao Quiks
 */
#ifndef DISTRHO_PLUGIN_INFO_H_INCLUDED
#define DISTRHO_PLUGIN_INFO_H_INCLUDED

#define DISTRHO_PLUGIN_NAME        "JQ GAIN"
#define DISTRHO_PLUGIN_URI         "urn:jq-gain:plugin"
#define DISTRHO_PLUGIN_CLAP_ID     "br.ogmusic.jq-gain"
#define DISTRHO_PLUGIN_HAS_UI      1
#define DISTRHO_PLUGIN_IS_RT_SAFE  1
#define DISTRHO_PLUGIN_NUM_INPUTS  2
#define DISTRHO_PLUGIN_NUM_OUTPUTS 2
#define DISTRHO_PLUGIN_WANT_LATENCY  0
#define DISTRHO_PLUGIN_WANT_PROGRAMS 0
#define DISTRHO_PLUGIN_WANT_STATE    0

#define DISTRHO_UI_USE_NANOVG 1

enum Parameters {
    kParamGain = 0,   // 0 .. +24 dB
    kParamCeiling,    // -3 .. 0 dB (padrao -1)
    kParamBypass,     // 0/1
    kParamPeakOut,    // saida: pico em dB (-60 .. 0), pro medidor
    kParameterCount
};

#endif // DISTRHO_PLUGIN_INFO_H_INCLUDED
