#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLight;
class MenuLight;
class NiNode;

class MenuLight {
public:
    MenuLight(const NiColor &arColor, const NiPoint3 &arPosition, float afRadius, float afDimmer);
    MenuLight *QNext();
    void UpdateLights();
    void ClearLights();
    void AddLights();
    void AttachLightsToNode(NiNode *apNode);
    void DeleteChildren();
    void SetLast(MenuLight *apNext);
protected:
    NiColor Color;
    NiPoint3 Location;
    float fRadius;
    float fDimmerValue;
    NiPointer<BSLight> spLight;
    MenuLight *pNext;
    NiNode *pNode;
    bool bAttachedToNode;
};
