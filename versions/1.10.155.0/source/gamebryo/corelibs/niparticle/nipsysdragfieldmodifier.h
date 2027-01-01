#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/niparticle/nipsysfieldmodifier.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysDragFieldModifier;
class NiRTTI;
class NiStream;

class NiPSysDragFieldModifier : public NiPSysFieldModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysDragFieldModifier *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysDragFieldModifier();
public:
    NiPSysDragFieldModifier(const char *pcName, NiAVObject *pkFieldObj, float fMagnitude, float fAttenuation, bool bUseMaxDistance, float fMaxDistance, bool bUseDirection, NiPoint3 kDirection);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    const bool GetUseDirection() const;
    void SetUseDirection(bool);
    const NiPoint3 &GetDirection() const;
    void SetDirection(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    void UpdateNoAttenuationNoDirNoDist(float fTime, NiPSysData *pkData);
    void UpdateNoAttenuationNoDir(float fTime, NiPSysData *pkData, NiPoint3 *apVerts);
public:
    static const NiRTTI ms_RTTI;
protected:
    bool m_bUseDirection;
    NiPoint3 m_kDirection;
};
