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
    virtual void SetActive(bool bActive);
    virtual void SetSystemPointer(NiParticleSystem * pkTarget);
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiPSysModifier * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    bool UpdateModifier(float fTime, NiPSysData * pkData, NiPoint3 * apVerts, NiPoint3 * apNormals, NiColorA * apColors);
    const BSFixedString & GetName() const;
    void SetName(const BSFixedString & kName);
    unsigned int GetOrder() const;
    NiParticleSystem * GetSystemPointer() const;
    bool GetActive() const;
    virtual void ProcessClone(NiCloningProcess & kCloning);
protected:
    NiPSysModifier(const BSFixedString & kName, unsigned int uiOrder);
    NiPSysModifier();
    virtual ~NiPSysModifier();
public:
    static const NiRTTI ms_RTTI;
protected:
    static const float ms_fEpsilon;
    BSFixedString m_kName;  // 0x10
    unsigned int m_uiOrder;  // 0x18
    NiParticleSystem * m_pkTarget;  // 0x20
    bool m_bActive;  // 0x28
};
