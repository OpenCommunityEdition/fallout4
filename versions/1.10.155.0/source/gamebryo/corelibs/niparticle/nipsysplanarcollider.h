#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/niplane.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/corelibs/niparticle/nipsyscollider.h"

class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysPlanarCollider;
class NiPSysSpawnModifier;
class NiRTTI;
class NiStream;

class NiPSysPlanarCollider : public NiPSysCollider {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysPlanarCollider *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiAlignedNewDelete
    NiPSysPlanarCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier *pkSpawnModifier, NiAVObject *pkColliderObj, float fWidth, float fHeight, NiPoint3 kXAxis, NiPoint3 kYAxis);
    virtual NiPSysCollider *Resolve(float fInitialTime, float &fCollisionTime, NiPSysData *pkData, unsigned short usCurParticle, const NiPoint3 &arPosition);
    virtual void Update(float fTime, NiPSysData *pkData, unsigned short usCurParticle, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);
    virtual void SetResolveConstants();
    NiAVObject *GetColliderObj() const;
    void SetColliderObj(NiAVObject *);
    float GetWidth() const;
    void SetWidth(float);
    float GetHeight() const;
    void SetHeight(float);
    const NiPoint3 &GetXAxis() const;
    void SetXAxis(const NiPoint3 &);
    const NiPoint3 &GetYAxis() const;
    void SetYAxis(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *m_pkColliderObj;
    float m_fWidth;
    float m_fHeight;
    NiPoint3 m_kXAxis;
    NiPoint3 m_kYAxis;
    float m_fHalfSqScaledWidth;
    float m_fHalfSqScaledHeight;
    NiPlane m_kPlane;
    NiPoint3 m_kPosition;
    NiMatrix3 m_kRotation;
    NiTransform m_kLastColliderTransform;
    NiTransform m_kLastPSysTransform;
};
