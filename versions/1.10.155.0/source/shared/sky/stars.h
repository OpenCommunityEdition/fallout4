#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sky/skyobject.h"

class NiNode;
class Sky;

class Stars : public SkyObject {
public:
    Stars();
    virtual ~Stars();
    void Init(NiNode * apSkyRoot);
    virtual void Update(Sky * apSky, float afSecondsPassed);
    void LoadGeometry(const char * apFilename);
    void UnloadGeometry();
    float GetVisibility() { return fAlpha; }
protected:
    NiPointer<NiNode> spStars;  // 0x10
    float fAlpha;  // 0x18
};
