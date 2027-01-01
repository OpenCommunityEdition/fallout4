#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSPlayerDistanceCheckController;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;

class BSPlayerDistanceCheckController : public NiTimeController {
public:
    enum DISTANCE_THRESHOLDS {
        DT_ONE,
        DT_TWO,
        DT_COUNT,
    };
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> * pkStrings);
#endif
    void CopyMembers(BSPlayerDistanceCheckController * pkDest, NiCloningProcess & kCloning);
    BSPlayerDistanceCheckController();
    virtual ~BSPlayerDistanceCheckController();
    float GetCheckDistance(unsigned int auiThresholdIndex) const;
    void SetCheckDistance(float afDist, unsigned int auiThresholdIndex);
    void (*GetCallback())(NiAVObject *, unsigned int, bool);
    void SetCallback(void (*apfnCallback)(NiAVObject *, unsigned int, bool));
    virtual void Update(NiUpdateData &);
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    float fCheckDistance[2];  // 0x48
    float fLastDistance;  // 0x50
    void (*pfnCallback)(NiAVObject *, unsigned int, bool);  // 0x58
};
