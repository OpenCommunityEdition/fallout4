#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/extradata/extradataobjects.h"

class NiAVObject;
class NiNode;
class TESObjectLIGH;
class TESObjectREFR;

class MagicLight {
public:
    MagicLight(unsigned int aiLightID, NiAVObject * apRef);
    MagicLight(unsigned int aiLightID, TESObjectREFR * apRef);
    ~MagicLight();
    void Update(float afDelta);
    void Fade(bool abIn, float afTime);
    void Transfer(NiAVObject * apRef);
    void Transfer(TESObjectREFR * apRef);
    float GetFadeTimer();
    void SetFadeTimer(float);
    bool IsFading();
private:
    void Init(unsigned int aiLightID, NiAVObject * apObj);
    NiPointer<NiNode> pParent;  // 0x0
    TESObjectLIGH * pLightObject;  // 0x8
    REFR_LIGHT LightData;  // 0x10
    float fFadeTimer;  // 0x28
    float fFadeTargetTime;  // 0x2c
    bool bFadeIn;  // 0x30
};
