#pragma once
#include "bsmain/bspointerhandle.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
class RefVisualizationController;
class TESObjectREFR;

class RefVisualizationController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(RefVisualizationController *pDest, NiCloningProcess &arCloneData);
private:
    RefVisualizationController() {}
public:
    RefVisualizationController(NiAVObject *apTarget, BSPointerHandle<TESObjectREFR> ahRef);
    virtual void Update(NiUpdateData &arUpdateData);
    virtual bool TargetIsRequiredType() const { return true; }
    NiAVObject *GetAVTarget() const;
    static RefVisualizationController *Add(NiAVObject *, BSPointerHandle<TESObjectREFR>);
    static void CreateIndicator(TESObjectREFR *apRef);
    static const NiRTTI ms_RTTI;
protected:
    BSPointerHandle<TESObjectREFR> hSource;
};
