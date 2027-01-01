#pragma once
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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiPSysPlanarCollider * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 blocksize);
    static void operator delete(void *, void *);
    static void operator delete(void * ptr);
    NiPSysPlanarCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier * pkSpawnModifier, NiAVObject * pkColliderObj, float fWidth, float fHeight, NiPoint3 kXAxis, NiPoint3 kYAxis);
    virtual NiPSysCollider * Resolve(float fInitialTime, float & fCollisionTime, NiPSysData * pkData, unsigned short usCurParticle, const NiPoint3 & arPosition);
    virtual void Update(float fTime, NiPSysData * pkData, unsigned short usCurParticle, NiPoint3 * apVerts, NiPoint3 * apNormals, NiColorA * apColors);
    virtual void SetResolveConstants();
    NiAVObject * GetColliderObj() const;
    void SetColliderObj(NiAVObject *);
    float GetWidth() const;
    void SetWidth(float);
    float GetHeight() const;
    void SetHeight(float);
    const NiPoint3 & GetXAxis() const;
    void SetXAxis(const NiPoint3 &);
    const NiPoint3 & GetYAxis() const;
    void SetYAxis(const NiPoint3 &);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * m_pkColliderObj;  // 0x40
    float m_fWidth;  // 0x48
    float m_fHeight;  // 0x4c
    NiPoint3 m_kXAxis;  // 0x50
    NiPoint3 m_kYAxis;  // 0x5c
    float m_fHalfSqScaledWidth;  // 0x68
    float m_fHalfSqScaledHeight;  // 0x6c
    NiPlane m_kPlane;  // 0x70
    NiPoint3 m_kPosition;  // 0x80
    NiMatrix3 m_kRotation;  // 0x90
    NiTransform m_kLastColliderTransform;  // 0xc0
    NiTransform m_kLastPSysTransform;  // 0x100
};
