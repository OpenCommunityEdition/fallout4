#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class BSCriticalSection;
class BSDoorHavokController;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
class TESObjectREFR;

class BSDoorHavokController : public NiTimeController {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSDoorHavokController * pkDest, NiCloningProcess & kCloning);
    BSDoorHavokController();
    virtual ~BSDoorHavokController();
    static void AttachController(TESObjectREFR * apDoor);
    virtual void Update(NiUpdateData &);
    static void ReenableDoors();
    static void ReleaseDoor(TESObjectREFR * apDoor);
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    static BSCriticalSection ListCritSection;
    bool bFirst;  // 0x48
};
