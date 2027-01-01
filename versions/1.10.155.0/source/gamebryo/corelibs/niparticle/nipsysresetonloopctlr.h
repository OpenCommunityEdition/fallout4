#pragma once
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiCloningProcess;
class NiObject;
class NiPSysResetOnLoopCtlr;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiPSysResetOnLoopCtlr : public NiTimeController {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysResetOnLoopCtlr * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    NiPSysResetOnLoopCtlr();
    virtual void Update(NiUpdateData & UpdateData);
protected:
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fLastScaledTime;  // 0x48
};
