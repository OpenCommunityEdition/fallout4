#pragma once
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiCloningProcess;
class NiColorA;
class NiPSysData;
class NiPSysModifier;
class NiParticleSystem;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysModifier : public NiObject {
public:
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *) = 0;
    virtual void Initialize(NiPSysData *, unsigned short, NiPoint3 *);
    virtual void HandleReset();
    virtual void SetActive(bool bActive) { m_bActive = bActive; }
    virtual void SetSystemPointer(NiParticleSystem *pkTarget);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    bool UpdateModifier(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);
    const BSFixedString &GetName() const { return m_kName; }
    void SetName(const BSFixedString &kName) { m_kName = kName; }
    unsigned int GetOrder() const { return m_uiOrder; }
    NiParticleSystem *GetSystemPointer() const { return m_pkTarget; }
    bool GetActive() const { return m_bActive; }
    virtual void ProcessClone(NiCloningProcess &kCloning);
protected:
    NiPSysModifier(const BSFixedString &kName, unsigned int uiOrder);
    NiPSysModifier();
    virtual ~NiPSysModifier();
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    static const float ms_fEpsilon;
    BSFixedString m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem *m_pkTarget;
    bool m_bActive;
};

#include "gamebryo/corelibs/niparticle/nipsysmodifier.inl"
