#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesform.h"

class TESFile;
namespace BSStreamer { class ScrapStreamer; }

class BGSGodRays : public TESForm {
public:
    struct GodRaysData {
        GodRaysData();
        void Clear();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        NiColor ColorAir;  // 0x0
        NiColor ColorBack;  // 0xc
        NiColor ColorFwd;  // 0x18
        float Intensity;  // 0x24
        float ScatterAir;  // 0x28
        float ScatterBack;  // 0x2c
        float ScatterFwd;  // 0x30
        float PhaseBack;  // 0x34
        float PhaseFwd;  // 0x38
    };
    BGSGodRays();
    virtual ~BGSGodRays();
    const NiColor & QColorAir() const;
    const NiColor & QColorBack() const;
    const NiColor & QColorFwd() const;
    float QIntensity() const;
    float QPhaseBack() const;
    float QPhaseFwd() const;
    float QScatterAir() const;
    float QScatterBack() const;
    float QScatterFwd() const;
    void SetColorBack(const NiColor &);
    void SetColorFwd(const NiColor &);
    void SetColorAir(const NiColor &);
    void SetPhaseBack(float);
    void SetPhaseFwd(float);
    void SetIntensity(float);
    void SetScatterAir(float);
    void SetScatterBack(float);
    void SetScatterFwd(float);
    virtual bool Load(TESFile * apFile);
    virtual void ClearData();
    static const unsigned int uiTypeID;
private:
    BGSGodRays::GodRaysData Data;  // 0x20
};
