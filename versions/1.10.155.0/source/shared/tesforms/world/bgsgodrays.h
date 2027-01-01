#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesform.h"

class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class BGSGodRays : public TESForm {
public:
    struct GodRaysData {
        GodRaysData()
            : ColorAir(0.18f, 0.46f, 1.0f), ColorBack(1.0f, 1.0f, 1.0f), ColorFwd(1.0f, 0.5f, 0.25f), Intensity(1.0f), ScatterAir(3.0f),
              ScatterBack(2.0f), ScatterFwd(4.0f), PhaseBack(0.0f), PhaseFwd(0.75f) {}
        void Clear() {
            GodRaysData data;
            memcpy_s(this, sizeof(GodRaysData), &data, sizeof(GodRaysData));
        }
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        NiColor ColorAir;
        NiColor ColorBack;
        NiColor ColorFwd;
        float Intensity;
        float ScatterAir;
        float ScatterBack;
        float ScatterFwd;
        float PhaseBack;
        float PhaseFwd;
    };
    BGSGodRays();
    virtual ~BGSGodRays();
    const NiColor &QColorAir() const;
    const NiColor &QColorBack() const { return Data.ColorBack; }
    const NiColor &QColorFwd() const { return Data.ColorFwd; }
    float QIntensity() const { return Data.Intensity; }
    float QPhaseBack() const { return Data.PhaseBack; }
    float QPhaseFwd() const { return Data.PhaseFwd; }
    float QScatterAir() const { return Data.ScatterAir; }
    float QScatterBack() const { return Data.ScatterBack; }
    float QScatterFwd() const { return Data.ScatterFwd; }
    void SetColorBack(const NiColor &);
    void SetColorFwd(const NiColor &);
    void SetColorAir(const NiColor &);
    void SetPhaseBack(float);
    void SetPhaseFwd(float);
    void SetIntensity(float);
    void SetScatterAir(float);
    void SetScatterBack(float);
    void SetScatterFwd(float);
    virtual bool Load(TESFile *apFile);
    virtual void ClearData();
    static const unsigned int uiTypeID = GDRY_ID;
private:
    BGSGodRays::GodRaysData Data;
};
