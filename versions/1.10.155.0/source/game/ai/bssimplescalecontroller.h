#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSSimpleScaleController;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSSimpleScaleController : public NiTimeController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSSimpleScaleController * pkDest, NiCloningProcess & kCloning);
    BSSimpleScaleController();
    virtual ~BSSimpleScaleController();
    virtual void Update(NiUpdateData &);
    void SetStartScale(float afStartScale) { fStartScale = afStartScale; }
    void SetEndScale(float afEndScale) { fEndScale = afEndScale; }
    void SetEndTime(float afEndTime) { fEndTime = afEndTime; }
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    float fStartScale;  // 0x48
    float fEndScale;  // 0x4c
    float fEndTime;  // 0x50
};
