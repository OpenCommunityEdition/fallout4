#pragma once
#include "havok/source/cloth/cloth/action/simplewind/hclsimplewindaction.h"

class hkBool;
class hkFinishLoadedObjectFlag;
class hkVector4f;

class hclBSClothParameterizedWindAction : public hclSimpleWindAction {
public:
    hclBSClothParameterizedWindAction(hkFinishLoadedObjectFlag &windDirection);
    hclBSClothParameterizedWindAction(const hkVector4f &windDirection);
    void setActive(bool abActive) { bActive = abActive; }
    void setNoiseFunction(float (*)(float));
    virtual hkBool isActive() const { return hkBool(bActive); }
    virtual void step(float timestep);
protected:
    void _updateAirVelocity();
    float (*aUpdateFunction)(float);
    bool bActive;
};
