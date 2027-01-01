#pragma once
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"

class NiCloningProcess;
class NiLightColorController;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLightColorController : public NiPoint3InterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiLightColorController *pkDest, NiCloningProcess &kCloning);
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
    NiLightColorController();
    virtual ~NiLightColorController();
    virtual void Update(NiUpdateData &UpdateData);
    void SetAmbient(bool bIsAmbient);
    bool GetAmbient() const;
    virtual const char *GetCtlrID();
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
    virtual void GetTargetPoint3Value(NiPoint3 &kValue);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiLightColorController> m_uFlags;

protected:
    enum {
        AMBIENT_MASK = 0x1,
    };
};

#include "gamebryo/corelibs/nianimation/nilightcolorcontroller.inl"
