#pragma once
#include "gamebryo/corelibs/nianimation/nimultitargettransformcontroller.h"

class NiAVObject;

class BSTransCon : public NiMultiTargetTransformController {
public:
    void UpdateTarget(unsigned short asIndex, float afTime);
    void UpdateAllButTarget(float afTime, bool abSkipSelectiveUpdateTest);
    void RemoveControlledItems(NiAVObject * apObject);
    void RemoveTreadControlledItems(NiAVObject * apObject);
};
