#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiLookAtController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    virtual void Update(NiUpdateData &UpdateData);
    void SetLookAt(NiAVObject *pkLookAt) { m_pkLookAt = pkLookAt; }
    NiAVObject *GetLookAt() const { return m_pkLookAt; }
    void SetFlip(bool bFlip);
    bool GetFlip() const;
    void SetAxis(Axis eAxis);
    Axis GetAxis() const;
    virtual bool IsTransformController() const { return true; }
protected:
    NiLookAtController();
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual bool TargetIsRequiredType() const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiLookAtController> m_uFlags;
    NiAVObject *m_pkLookAt;

protected:
    enum {
        FLIP_MASK = 0x1,
        AXIS_MASK = 0x6,
        AXIS_POS = 1,
    };
};

#include "gamebryo/corelibs/nianimation/nilookatcontroller.inl"
