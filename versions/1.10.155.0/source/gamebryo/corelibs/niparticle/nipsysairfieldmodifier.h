#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysAirFieldModifier;
class NiPSysData;
class NiRTTI;
class NiStream;

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysAirFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysAirFieldModifier();
public:
    NiPSysAirFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection, float fAirFriction, float fInheritVelocity, bool bInheritRotation, bool bComponentOnly, bool bEnableSpread, float fSpread);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    const NiPoint3 &GetLastFieldPosition() const;
    void SetLastFieldPosition(const NiPoint3 &);
    void ClearLastFieldPosition();
    const NiPoint3 &GetDirection() const;
    void SetDirection(const NiPoint3 &kDirection);
    float GetAirFriction() const { return m_fAirFriction; }
    void SetAirFriction(float fAirFriction);
    float GetInheritVelocity() const { return m_fInheritVelocity; }
    void SetInheritVelocity(float fInherit);
    bool GetInheritRotation() const;
    void SetInheritRotation(bool);
    bool GetComponentOnly() const;
    void SetComponentOnly(bool);
    bool GetEnableSpread() const;
    void SetEnableSpread(bool);
    float GetSpread() const { return m_fSpread; }
    void SetSpread(float fSpread);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateNoAttenuationNoInheritNoSpread(float fTime, NiPSysData *pkData, const NiPoint3 *apVerts);
    void UpdateNoAttenuationNoInheritNoSpreadNoMaxDistance(float fTime, NiPSysData *pkData);
public:
    static const NiRTTI ms_RTTI;
protected:
    static NiPoint3 m_ckUninitializePosition;
    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

#include "gamebryo/corelibs/niparticle/nipsysairfieldmodifier.inl"
