#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSLight;
class MenuLight;
class NiNode;

class MenuLight {
public:
    MenuLight(const NiColor & arColor, const NiPoint3 & arPosition, float afRadius, float afDimmer);
    MenuLight * QNext();
    void UpdateLights();
    void ClearLights();
    void AddLights();
    void AttachLightsToNode(NiNode * apNode);
    void DeleteChildren();
    void SetLast(MenuLight * apNext);
protected:
    NiColor Color;  // 0x0
    NiPoint3 Location;  // 0xc
    float fRadius;  // 0x18
    float fDimmerValue;  // 0x1c
    NiPointer<BSLight> spLight;  // 0x20
    MenuLight * pNext;  // 0x28
    NiNode * pNode;  // 0x30
    bool bAttachedToNode;  // 0x38
};
