#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiObjectNET;
class NiRTTI;
class NiUpdateData;
class TESObjectREFR;

namespace {

class BSAutoCloseController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const;
    BSAutoCloseController(BSPointerHandle<TESObjectREFR>);
    virtual ~BSAutoCloseController();
    void ResetTime();
    virtual void Update(NiUpdateData &);
    virtual void SetTarget(NiObjectNET *);
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
private:
    BSPointerHandle<TESObjectREFR> hRef;
    float fTimer;
};

}
