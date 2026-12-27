// Teste do nucleo de DSP do JQ GAIN (compila e roda em qualquer lugar).
// g++ -std=c++11 -O2 -I../plugins/JQGain test_dsp.cpp -o test_dsp && ./test_dsp
#include "JQGainDSP.hpp"

#include <cmath>
#include <cstdio>
#include <vector>

static int failures = 0;
static void check(const char* name, bool ok, double got)
{
    std::printf("%-46s %s (%.4f)\n", name, ok ? "OK " : "FALHOU", got);
    if (!ok) ++failures;
}

int main()
{
    const unsigned N = 48000;
    std::vector<float> inL(N), inR(N), outL(N), outR(N);
    for (unsigned i = 0; i < N; ++i) {
        const float s = 0.9f * std::sin(2.0f * 3.14159265f * 60.0f * i / 48000.0f);
        inL[i] = s; inR[i] = s * 0.8f;
    }

    // 1) ganho maximo: pico nunca passa do teto -1 dB (0.8913)
    {
        jqgain::Processor p; p.prepare(48000);
        p.gainDb = 24.0f; p.ceilingDb = -1.0f;
        p.process(inL.data(), inR.data(), outL.data(), outR.data(), N);
        float peak = 0; for (float v : outL) peak = std::max(peak, std::fabs(v));
        check("ganho +24dB: pico <= teto -1dB", peak <= 0.8914f, peak);
        check("ganho +24dB: pico encosta no teto", peak > 0.88f, peak);
        check("medidor de pico ~ -1 dB", std::fabs(p.peakDb() + 1.0f) < 0.1f, p.peakDb());
    }
    // 2) ganho 0: quase transparente em sinal baixo
    {
        std::vector<float> a(N, 0.1f), b(N), c(N);
        jqgain::Processor p; p.prepare(48000);
        p.process(a.data(), a.data(), b.data(), c.data(), N);
        check("ganho 0, sinal 0.10 -> ~0.0999", std::fabs(b[N-1] - 0.0999f) < 0.001f, b[N-1]);
    }
    // 3) teto -3 dB respeitado
    {
        jqgain::Processor p; p.prepare(48000);
        p.gainDb = 24.0f; p.ceilingDb = -3.0f;
        p.process(inL.data(), inR.data(), outL.data(), outR.data(), N);
        float peak = 0; for (float v : outL) peak = std::max(peak, std::fabs(v));
        check("teto -3dB: pico <= 0.7079", peak <= 0.7080f, peak);
    }
    // 4) bypass: sai o seco
    {
        jqgain::Processor p; p.prepare(48000);
        p.gainDb = 24.0f; p.bypass = true;
        p.process(inL.data(), inR.data(), outL.data(), outR.data(), N);
        check("bypass: saida == entrada", std::fabs(outL[N-1] - inL[N-1]) < 1e-6f, outL[N-1]);
    }
    // 5) volume sobe de verdade (RMS com +12 dB > RMS seco)
    {
        auto rms = [](const std::vector<float>& v) {
            double s = 0; for (float x : v) s += x * x;
            return std::sqrt(s / v.size());
        };
        jqgain::Processor p; p.prepare(48000);
        p.gainDb = 12.0f;
        p.process(inL.data(), inR.data(), outL.data(), outR.data(), N);
        check("+12dB: RMS sobe", rms(outL) > rms(inL) * 1.05, rms(outL) / rms(inL));
    }

    std::printf(failures ? "\n%d FALHA(S)\n" : "\nTODOS OS TESTES PASSARAM\n", failures);
    return failures ? 1 : 0;
}
