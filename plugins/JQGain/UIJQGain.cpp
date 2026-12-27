/*
 * JQ GAIN - UI preto e dourado premium (design 1 aprovado pelo Joao)
 * Knobs dourados: arrasta pra cima/baixo. BYPASS compara com/sem.
 */
#include "DistrhoUI.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <initializer_list>

START_NAMESPACE_DISTRHO

namespace {
// layout (760x460)
constexpr float kW = 760.0f, kH = 460.0f;
constexpr float kGainX = 185.0f, kGainY = 222.0f, kGainR = 82.0f;
constexpr float kCeilX = 445.0f, kCeilY = 222.0f, kCeilR = 58.0f;
constexpr float kMeterX = 612.0f, kMeterY = 112.0f, kMeterW = 104.0f, kMeterH = 248.0f;
constexpr float kBypassX = 36.0f, kBypassY = 398.0f, kBypassW = 128.0f, kBypassH = 34.0f;
const Color kGold(212, 175, 95);
const Color kGoldLight(246, 220, 160);
const Color kGoldDark(122, 90, 38);
const Color kDim(150, 138, 112);
float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
} // namespace

class UIJQGain : public UI
{
public:
    UIJQGain()
        : UI(760, 460),
          fGain(0.0f), fCeiling(-1.0f), fBypass(0.0f), fPeakDb(-60.0f),
          fDragParam(-1), fDragStartY(0.0f), fDragStartVal(0.0f)
    {
        loadSharedResources();
    }

protected:
    void parameterChanged(const uint32_t index, const float value) override
    {
        switch (index) {
        case kParamGain:    fGain = value; break;
        case kParamCeiling: fCeiling = value; break;
        case kParamBypass:  fBypass = value; break;
        case kParamPeakOut: fPeakDb = value; break;
        default: break;
        }
        repaint();
    }

    void uiIdle() override { repaint(); }

    void onNanoDisplay() override
    {
        // fundo preto com leve degradê + moldura dourada
        beginPath(); rect(0, 0, kW, kH);
        fillPaint(linearGradient(0, 0, 0, kH, Color(24, 22, 19), Color(5, 5, 6)));
        fill();
        beginPath(); roundedRect(6, 6, kW - 12, kH - 12, 14);
        strokeColor(Color(212, 175, 95, 140)); strokeWidth(1.5f); stroke();

        fontFace(NANOVG_DEJAVU_SANS_TTF);

        // título
        textAlign(ALIGN_LEFT | ALIGN_MIDDLE);
        fontSize(40.0f); fillColor(kGoldLight);
        text(96, 52, "J Q   G A I N", nullptr);
        fontSize(12.0f); fillColor(kDim);
        text(98, 84, "P R E C I S I O N   C L I P P E R", nullptr);
        // monograma JQ
        beginPath(); circle(58, 58, 27);
        strokeColor(kGold); strokeWidth(1.5f); stroke();
        fontSize(19.0f); textAlign(ALIGN_CENTER | ALIGN_MIDDLE); fillColor(kGold);
        text(58, 59, "JQ", nullptr);
        fontSize(13.0f); textAlign(ALIGN_RIGHT | ALIGN_MIDDLE); fillColor(kDim);
        text(kW - 34, 44, "VST3", nullptr);

        drawKnob(kGainX, kGainY, kGainR, fGain / 24.0f, "GAIN", fGain);
        drawKnob(kCeilX, kCeilY, kCeilR, (fCeiling + 3.0f) / 3.0f, "CEILING", fCeiling);
        drawTicks(kGainX, kGainY, kGainR + 18, {"0", "+6", "+12", "+18", "+24"});
        drawTicks(kCeilX, kCeilY, kCeilR + 16, {"-3", "-2", "-1", "0"});
        drawMeter();

        // bypass
        const bool on = fBypass > 0.5f;
        beginPath(); roundedRect(kBypassX, kBypassY, kBypassW, kBypassH, 17);
        if (on) { fillColor(Color(120, 40, 32)); fill(); }
        strokeColor(kGold); strokeWidth(1.5f); stroke();
        fontSize(14.0f); textAlign(ALIGN_CENTER | ALIGN_MIDDLE);
        fillColor(on ? Color(255, 230, 220) : kGoldLight);
        text(kBypassX + kBypassW / 2, kBypassY + kBypassH / 2 + 1, "BYPASS", nullptr);

        fontSize(11.0f); textAlign(ALIGN_RIGHT | ALIGN_MIDDLE); fillColor(kDim);
        text(kW - 34, kH - 28, "JQ GAIN  v1.0", nullptr);
    }

    bool onMouse(const MouseEvent& ev) override
    {
        const float x = static_cast<float>(ev.pos.getX());
        const float y = static_cast<float>(ev.pos.getY());
        if (ev.button != 1) return false;
        if (!ev.press) {
            if (fDragParam >= 0) {
                editParameter(static_cast<uint32_t>(fDragParam), false);
                fDragParam = -1;
            }
            return true;
        }
        if (x >= kBypassX && x <= kBypassX + kBypassW &&
            y >= kBypassY && y <= kBypassY + kBypassH) {
            fBypass = fBypass > 0.5f ? 0.0f : 1.0f;
            editParameter(kParamBypass, true);
            setParameterValue(kParamBypass, fBypass);
            editParameter(kParamBypass, false);
            repaint();
            return true;
        }
        if (std::hypot(x - kGainX, y - kGainY) <= kGainR + 14) fDragParam = kParamGain;
        else if (std::hypot(x - kCeilX, y - kCeilY) <= kCeilR + 14) fDragParam = kParamCeiling;
        if (fDragParam >= 0) {
            fDragStartY = y;
            fDragStartVal = (fDragParam == kParamGain) ? fGain : fCeiling;
            editParameter(static_cast<uint32_t>(fDragParam), true);
            return true;
        }
        return false;
    }

    bool onMotion(const MotionEvent& ev) override
    {
        if (fDragParam < 0) return false;
        const float dy = fDragStartY - static_cast<float>(ev.pos.getY()); // cima = mais
        if (fDragParam == kParamGain) {
            fGain = clampf(fDragStartVal + dy * 24.0f / 180.0f, 0.0f, 24.0f);
            setParameterValue(kParamGain, fGain);
        } else {
            fCeiling = clampf(fDragStartVal + dy * 3.0f / 180.0f, -3.0f, 0.0f);
            setParameterValue(kParamCeiling, fCeiling);
        }
        repaint();
        return true;
    }

private:
    void drawKnob(float cx, float cy, float r, float norm, const char* label, float value)
    {
        norm = clampf(norm, 0.0f, 1.0f);
        // arco de progresso dourado
        const float a0 = 2.356f; // 135 graus (canto inferior esquerdo)
        const float sweep = 4.712f; // 270 graus
        beginPath(); arc(cx, cy, r + 9, a0, a0 + sweep, CW);
        strokeColor(Color(70, 62, 48)); strokeWidth(3.0f); stroke();
        if (norm > 0.001f) {
            beginPath(); arc(cx, cy, r + 9, a0, a0 + sweep * norm, CW);
            strokeColor(kGold); strokeWidth(3.0f); stroke();
        }
        // corpo dourado
        beginPath(); circle(cx, cy, r);
        fillPaint(linearGradient(cx - r, cy - r, cx + r, cy + r, kGoldLight, kGoldDark));
        fill();
        beginPath(); circle(cx, cy, r);
        strokeColor(Color(60, 44, 18)); strokeWidth(2.0f); stroke();
        beginPath(); circle(cx, cy, r * 0.78f);
        strokeColor(Color(255, 240, 200, 90)); strokeWidth(1.0f); stroke();
        // indicador
        const float ang = a0 + sweep * norm;
        beginPath();
        moveTo(cx + std::cos(ang) * r * 0.55f, cy + std::sin(ang) * r * 0.55f);
        lineTo(cx + std::cos(ang) * r * 0.88f, cy + std::sin(ang) * r * 0.88f);
        strokeColor(Color(30, 22, 8)); strokeWidth(4.0f); stroke();

        // label + caixa de valor
        fontSize(17.0f); textAlign(ALIGN_CENTER | ALIGN_MIDDLE); fillColor(kGoldLight);
        text(cx, cy + r + 34, label, nullptr);
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%+.1f dB", static_cast<double>(value));
        beginPath(); roundedRect(cx - 58, cy + r + 50, 116, 34, 6);
        fillColor(Color(10, 10, 10)); fill();
        strokeColor(kGold); strokeWidth(1.2f); stroke();
        fontSize(19.0f); fillColor(kGoldLight);
        text(cx, cy + r + 68, buf, nullptr);
    }

    void drawTicks(float cx, float cy, float r, std::initializer_list<const char*> labels)
    {
        fontSize(12.0f); textAlign(ALIGN_CENTER | ALIGN_MIDDLE); fillColor(kDim);
        size_t i = 0;
        for (const char* label : labels) {
            const float ang = 2.356f + 4.712f * static_cast<float>(i) /
                              static_cast<float>(labels.size() - 1);
            text(cx + std::cos(ang) * (r + 12), cy + std::sin(ang) * (r + 12), label, nullptr);
            ++i;
        }
    }

    void drawMeter()
    {
        beginPath(); roundedRect(kMeterX, kMeterY, kMeterW, kMeterH, 10);
        fillColor(Color(8, 8, 9)); fill();
        strokeColor(Color(212, 175, 95, 160)); strokeWidth(1.2f); stroke();
        fontSize(13.0f); textAlign(ALIGN_CENTER | ALIGN_MIDDLE); fillColor(kGoldLight);
        text(kMeterX + 32, kMeterY + 18, "L", nullptr);
        text(kMeterX + 72, kMeterY + 18, "R", nullptr);

        const float norm = clampf((fPeakDb + 60.0f) / 60.0f, 0.0f, 1.0f);
        const int segs = 24;
        const float segH = (kMeterH - 64) / segs;
        for (int i = 0; i < segs; ++i) {
            const bool lit = norm * segs > i;
            const float y = kMeterY + kMeterH - 34 - (i + 1) * segH;
            for (int ch = 0; ch < 2; ++ch) {
                beginPath();
                roundedRect(kMeterX + 18 + ch * 40, y + 1, 28, segH - 2, 2);
                if (!lit) fillColor(Color(38, 34, 28));
                else if (i >= segs - 2) fillColor(Color(230, 80, 60));
                else fillColor(i > segs * 2 / 3 ? kGoldLight : kGold);
                fill();
            }
        }
        char buf[32];
        std::snprintf(buf, sizeof(buf), "%.1f dB", static_cast<double>(fPeakDb));
        fontSize(12.0f); fillColor(kDim);
        text(kMeterX + kMeterW / 2, kMeterY + kMeterH - 16, buf, nullptr);
    }

    float fGain, fCeiling, fBypass, fPeakDb;
    int fDragParam;
    float fDragStartY, fDragStartVal;

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(UIJQGain)
};

UI* createUI() { return new UIJQGain(); }

END_NAMESPACE_DISTRHO
