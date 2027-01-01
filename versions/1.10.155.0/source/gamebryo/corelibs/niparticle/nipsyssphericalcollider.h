#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysSpawnModifier;
class NiPSysSphericalCollider;
class NiRTTI;
class NiStream;

class NiPSysSphericalCollider : public NiPSysCollider {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysSphericalCollider *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiPSysSphericalCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier *pkSpawnModifier, NiAVObject *pkColliderObj, float fRadius);
    virtual NiPSysCollider *Resolve(float fInitialTime, float &fCollisionTime, NiPSysData *pkData, unsigned short usCurParticle, const NiPoint3 &arPosition);
    virtual void Update(float fTime, NiPSysData *pkData, unsigned short usCurParticle, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);
    virtual void SetResolveConstants();
    NiAVObject *GetColliderObj() const;
    void SetColliderObj(NiAVObject *);
    float GetRadius() const;
    void SetRadius(float fRadius) {
        if (fRadius >= 0.0f)
            m_fRadius = fRadius;
    }
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkColliderObj;
    float m_fRadius;
    float m_fScaledRadius;
    float m_fRadiusSq;
    NiPoint3 m_kPosition;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
};
