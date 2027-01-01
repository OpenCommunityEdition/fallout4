#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiObjectNET;
class NiRTTI;
class NiUpdateData;
class TESObjectREFR;
template <int T, int U> class BSUntypedPointerHandle;

namespace {

class BSAutoCloseController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const;
    BSAutoCloseController(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >);
    virtual ~BSAutoCloseController();
    void ResetTime();
    virtual void Update(NiUpdateData &);
    virtual void SetTarget(NiObjectNET *);
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
private:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    float fTimer;
};

}
