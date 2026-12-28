/*
 * JQ GAIN - volume sem distorcer
 * Ganho (0..+24 dB, suavizado) -> clipper suave tanh -> teto (-1 dB padrao)
 * Copyright (C) 2026 DJ Joao Quiks
 */
#include "DistrhoPlugin.hpp"
#include "JQGainDSP.hpp"

START_NAMESPACE_DISTRHO

class PluginJQGain : public Plugin
{
public:
    PluginJQGain()
        : Plugin(kParameterCount, 0, 0)
    {
        fDSP.prepare(getSampleRate());
    }

protected:
    /* Information */
    const char* getLabel() const override       { return "JQGain"; }
    const char* getMaker() const override       { return "DJ Joao Quiks"; }
    const char* getLicense() const override     { return "Proprietary"; }
    const char* getDescription() const override
    {
        return "Volume sem distorcer: ganho + clipper suave + teto em -1 dB.";
    }
    uint32_t getVersion() const override { return d_version(1, 0, 0); }
    int64_t  getUniqueId() const override { return d_cconst('J', 'q', 'G', 'n'); }

    /* Init */
    void initParameter(const uint32_t index, Parameter& parameter) override
    {
        switch (index) {
        case kParamGain:
            parameter.hints   = kParameterIsAutomatable;
            parameter.name    = "Ganho";
            parameter.symbol  = "ganho";
            parameter.unit    = "dB";
            parameter.ranges.def = 0.0f;
            parameter.ranges.min = 0.0f;
            parameter.ranges.max = 24.0f;
            break;
        case kParamCeiling:
            parameter.hints   = kParameterIsAutomatable;
            parameter.name    = "Teto";
            parameter.symbol  = "teto";
            parameter.unit    = "dB";
            parameter.ranges.def = -1.0f;
            parameter.ranges.min = -3.0f;
            parameter.ranges.max = 0.0f;
            break;
        case kParamBypass:
            parameter.hints   = kParameterIsAutomatable | kParameterIsBoolean;
            parameter.name    = "Bypass";
            parameter.symbol  = "bypass";
            parameter.ranges.def = 0.0f;
            parameter.ranges.min = 0.0f;
            parameter.ranges.max = 1.0f;
            break;
        case kParamPeakOut:
            parameter.hints   = kParameterIsOutput;
            parameter.name    = "Pico Saida";
            parameter.symbol  = "pico_saida";
            parameter.unit    = "dB";
            parameter.ranges.def = -60.0f;
            parameter.ranges.min = -60.0f;
            parameter.ranges.max = 0.0f;
            break;
        }
    }

    /* Internal data */
    float getParameterValue(const uint32_t index) const override
    {
        switch (index) {
        case kParamGain:    return fDSP.gainDb;
        case kParamCeiling: return fDSP.ceilingDb;
        case kParamBypass:  return fDSP.bypass ? 1.0f : 0.0f;
        case kParamPeakOut: return fDSP.peakDb();
        default:            return 0.0f;
        }
    }

    void setParameterValue(const uint32_t index, const float value) override
    {
        switch (index) {
        case kParamGain:    fDSP.gainDb = value; break;
        case kParamCeiling: fDSP.ceilingDb = value; break;
        case kParamBypass:  fDSP.bypass = value > 0.5f; break;
        default: break; // pico e saida, host nao escreve
        }
    }

    /* Process */
    void activate() override
    {
        fDSP.prepare(getSampleRate());
    }

    void run(const float** const inputs, float** const outputs,
             const uint32_t frames) override
    {
        fDSP.process(inputs[0], inputs[1], outputs[0], outputs[1], frames);
    }

private:
    jqgain::Processor fDSP;

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginJQGain)
};

Plugin* createPlugin()
{
    return new PluginJQGain();
}

END_NAMESPACE_DISTRHO
