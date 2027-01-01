#pragma once
#include "bscore/bsstring.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

class BSTriShape;
class NiBillboardNode;
class NiNode;
class Sky;
template <class T, int U> class DynamicMemoryManagementPol;

class Moon : public SkyObject {
public:
    enum Phase {
        PH_FULL,
        PH_3Q_WAN,
        PH_HALF_WAN,
        PH_1Q_WAN,
        PH_NEW,
        PH_1Q_WAX,
        PH_HALF_WAX,
        PH_3Q_WAX,
        NUM_PHASES,
    };
    enum UpdateStatus {
        US_NOT_REQUIRED,
        US_WHEN_CULLED,
        US_INITIALIZE,
    };
protected:
    static bool UpdatePhase(const Sky * apSky);
public:
    Moon(const char * apMoonName, float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset, unsigned int aiSize);
    void UpdateGameSettings(float afAngleFadeStart, float afAngleFadeEnd, float afAngleShadowEarlyFade, float afSpeed, float afZOffset, unsigned int aiSize);
    virtual ~Moon();
    void Init(NiNode * apSkyRoot);
    void RecreateGeometry();
    virtual void Update(Sky * apSky, float afSecondsPassed);
    void RemoveTextures();
protected:
    static Moon::Phase eCurrentPhase;
    NiPointer<NiBillboardNode> spMoonBaseNode;  // 0x10
    NiPointer<NiNode> spMoonNode;  // 0x18
    NiPointer<NiNode> spShadowNode;  // 0x20
    NiPointer<BSTriShape> spMoonMesh;  // 0x28
    NiPointer<BSTriShape> spShadowMesh;  // 0x30
    BSStringT<char, -1, DynamicMemoryManagementPol> strTextures[8];  // 0x38
    float fAngleFadeStart;  // 0xb8
    float fAngleFadeEnd;  // 0xbc
    float fAngleShadowEarlyFade;  // 0xc0
    float fSpeed;  // 0xc4
    float fZOffset;  // 0xc8
    unsigned int iSize;  // 0xcc
    Moon::UpdateStatus eUpdateMoonTexture;  // 0xd0
};
