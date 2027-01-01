#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiAVObject;
class NiCloningProcess;
class NiLookAtController;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLookAtController : public NiTimeController {
public:
    enum Axis {
        X,
        Y,
        Z,
    };
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiLookAtController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos);
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    virtual void Update(NiUpdateData & UpdateData);
    void SetLookAt(NiAVObject * pkLookAt);
    NiAVObject * GetLookAt() const;
    void SetFlip(bool bFlip);
    bool GetFlip() const;
    void SetAxis(NiLookAtController::Axis eAxis);
    NiLookAtController::Axis GetAxis() const;
    virtual bool IsTransformController() const;
protected:
    NiLookAtController();
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual bool TargetIsRequiredType() const;
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiLookAtController> m_uFlags;  // 0x48
    NiAVObject * m_pkLookAt;  // 0x50
};
