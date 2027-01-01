#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/ninode.h"

class BSFixedString;
class NiCamera;
class NiNode;
class NiRTTI;
class NiTexture;
struct BSSplatterData;
template <class T> class NiPointer;

struct BSSplatterData {
    float fAge;  // 0x0
    float fDuration;  // 0x4
    float fAlpha;  // 0x8
    unsigned int uiCount;  // 0xc
};

class BSSplatterExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    BSSplatterExtraData(const BSSplatterData & aSplatterData) :
        NiExtraData(sTag) {
        SplatterData.fAge = aSplatterData.fAge;
        SplatterData.fDuration = aSplatterData.fDuration;
        SplatterData.fAlpha = aSplatterData.fAlpha;
        SplatterData.uiCount = aSplatterData.uiCount;
    }
    BSSplatterData & GetValue() { return SplatterData; }
    float * GetAlphaSource() { return &SplatterData.fAlpha; }
    static const BSFixedString & Tag() { return sTag; }
    static void InitSDM();
    static void KillSDM();
    static const NiRTTI ms_RTTI;
protected:
    static BSFixedString sTag;
    BSSplatterData SplatterData;  // 0x18
};

enum ScreenSplatterType {
    SCREENSPLATTER_BLOOD,
    SCREENSPLATTER_BLOOD2,
    SCREENSPLATTER_BLOOD3,
    SCREENSPLATTER_COUNT,
};

class ScreenSplatter {
public:
    enum SCREENSPLATTER_TEXTURES {
        TEXTURE_COLOR,
        TEXTURE_ALPHA,
        TEXTURE_FLARE,
        TEXTURE_COUNT,
    };
    static void Update();
    static void Activate(unsigned int, float, ScreenSplatterType);
    static void Clear();
    static void AdvanceTime(unsigned int, float);
    static bool IsExpired(unsigned int);
    static void Init();
    static void Shutdown();
    static NiNode * CreateGeometry(unsigned short auiCount);
    static bool IsActiveSplatter();
    static NiNode *GetCurrentRoot() { return spRoot; }
    static NiCamera *GetCamera() { return spCamera; }
private:
    ScreenSplatter();
protected:
    static NiPointer<NiNode> spRoot;
    static NiPointer<NiCamera> spCamera;
    static float fWRadius;
    static float fHRadius;
    static bool bEnabled;
    static unsigned int uiCount;
    static NiPointer<NiTexture> spTextures[3];
};
