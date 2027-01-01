#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/niparticle/niparticlesystem.h"

class NiCloningProcess;
class NiObject;
class NiObjectNET;
class NiPSysModifier;
class NiPSysModifierCtlr;
class NiRTTI;
class NiStream;

class NiPSysModifierCtlr : public NiSingleInterpController {
public:
    virtual void HandleReset();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysModifierCtlr *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiPSysModifierCtlr();
    virtual void SetTarget(NiObjectNET *pkTarget);
    const BSFixedString &GetModifierName() const;
    NiPSysModifier *GetModifierPointer() const { return m_pkModifier; }
    virtual const char *GetCtlrID();
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
protected:
    NiPSysModifierCtlr();
    NiPSysModifierCtlr(const BSFixedString &kModifierName);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
private:
    void GetModifierPointerFromName();
    void SetModifierName(const BSFixedString &kName) { m_kModifierName = kName; }
public:
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString m_kModifierName;
    NiPSysModifier *m_pkModifier;
};

#include "gamebryo/corelibs/niparticle/nipsysmodifierctlr.inl"
