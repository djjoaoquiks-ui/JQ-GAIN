// JQ GAIN - nucleo de DSP (sem dependencia de framework, testavel sozinho)
// Receita: ganho suavizado -> clipper suave tanh -> teto (clip) -> saida.
// Identico a v1 Max for Live: 0.5*x -> tanh -> *2, teto padrao -1 dB.
#pragma once

#include <algorithm>
#include <cmath>

namespace jqgain {

inline float dbToLinear(float db) { return std::pow(10.0f, db / 20.0f); }
inline float linearToDb(float lin)
{
    return 20.0f * std::log10(std::max(lin, 1.0e-6f));
}

struct Processor {
    // parametros (valores-alvo, escritos pelo host/UI)
    float gainDb    = 0.0f;   // 0 .. +24
    float ceilingDb = -1.0f;  // -3 .. 0
    bool  bypass    = false;

    void prepare(double sampleRate)
    {
        sr = sampleRate > 0.0 ? sampleRate : 44100.0;
        // suavizacao ~5 ms (sem clique ao mexer no knob / bypass)
        smoothCoeff = 1.0f - std::exp(-1.0f / (0.005f * static_cast<float>(sr)));
        gainLinSmooth = dbToLinear(gainDb);
        ceilingLinSmooth = dbToLinear(ceilingDb);
        bypassMixSmooth = bypass ? 1.0f : 0.0f; // 1 = seco
        peakLin = 0.0f;
    }

    // processa um bloco estereo (in-place seguro: le antes de escrever)
    void process(const float* inL, const float* inR,
                 float* outL, float* outR, unsigned frames)
    {
        const float gainTarget = dbToLinear(gainDb);
        const float ceilTarget = dbToLinear(ceilingDb);
        const float bypassTarget = bypass ? 1.0f : 0.0f;
        float blockPeak = 0.0f;

        for (unsigned i = 0; i < frames; ++i) {
            gainLinSmooth += smoothCoeff * (gainTarget - gainLinSmooth);
            // teto: desce na hora (pico nunca passa), sobe suavizado
            if (ceilTarget < ceilingLinSmooth)
                ceilingLinSmooth = ceilTarget;
            else
                ceilingLinSmooth += smoothCoeff * (ceilTarget - ceilingLinSmooth);
            bypassMixSmooth  += smoothCoeff * (bypassTarget - bypassMixSmooth);

            const float dryL = inL[i];
            const float dryR = inR[i];

            float wetL = 2.0f * std::tanh(0.5f * dryL * gainLinSmooth);
            float wetR = 2.0f * std::tanh(0.5f * dryR * gainLinSmooth);

            wetL = std::max(-ceilingLinSmooth, std::min(ceilingLinSmooth, wetL));
            wetR = std::max(-ceilingLinSmooth, std::min(ceilingLinSmooth, wetR));

            const float m = bypassMixSmooth;
            outL[i] = wetL * (1.0f - m) + dryL * m;
            outR[i] = wetR * (1.0f - m) + dryR * m;

            blockPeak = std::max(blockPeak,
                                 std::max(std::fabs(outL[i]), std::fabs(outR[i])));
        }

        // medidor de pico com queda suave (~300 ms)
        const float decay = std::exp(-static_cast<float>(frames) /
                                     (0.300f * static_cast<float>(sr)));
        peakLin = std::max(blockPeak, peakLin * decay);
    }

    float peakDb() const { return linearToDb(peakLin); }

private:
    double sr = 44100.0;
    float smoothCoeff = 0.01f;
    float gainLinSmooth = 1.0f;
    float ceilingLinSmooth = 0.89125094f; // -1 dB
    float bypassMixSmooth = 0.0f;
    float peakLin = 0.0f;
};

} // namespace jqgain
