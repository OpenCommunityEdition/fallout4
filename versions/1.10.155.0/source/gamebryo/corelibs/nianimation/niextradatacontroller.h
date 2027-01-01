#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nianimation/nisingleinterpcontroller.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiExtraData;
class NiExtraDataController;
class NiObject;
class NiObjectNET;
class NiRTTI;
class NiStream;

class NiExtraDataController : public NiSingleInterpController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiExtraDataController *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    virtual ~NiExtraDataController();
    const BSFixedString &GetExtraDataName() { return m_kExtraDataName; }
    NiExtraData *GetExtraDataPointer();
    virtual void SetTarget(NiObjectNET *pkTarget);
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &kStream);
    virtual const char *GetCtlrID();
protected:
    NiExtraDataController();
    NiExtraDataController(const BSFixedString &kExtraDataName);
    virtual bool InterpTargetIsCorrectType(NiObjectNET *pkTarget) const;
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
private:
    void GetExtraDataPointerFromName();
    void SetExtraDataName(const BSFixedString &kName) { m_kExtraDataName = kName; }
public:
    static const NiRTTI ms_RTTI;
protected:
    BSFixedString m_kExtraDataName;
    NiPointer<NiExtraData> m_spExtraData;
};

#include "gamebryo/corelibs/nianimation/niextradatacontroller.inl"
