#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class NiCloningProcess;
class NiColorA;
class NiPSysCollider;
class NiPSysColliderManager;
class NiPSysData;
class NiPSysSpawnModifier;
class NiRTTI;
class NiStream;

class NiPSysCollider : public NiObject {
public:
    virtual NiPSysCollider *Resolve(float fInitialTime, float &fCollisionTime, NiPSysData *pkData, unsigned short usCurParticle, const NiPoint3 &arPosition) = 0;
    virtual void Update(float, NiPSysData *, unsigned short, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void SetResolveConstants() = 0;
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiPSysCollider *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    float GetBounce() const;
    void SetBounce(float);
    bool GetSpawnOnCollide() const;
    void SetSpawnOnCollide(bool);
    bool GetDieOnCollide() const;
    void SetDieOnCollide(bool);
    NiPSysSpawnModifier *GetSpawnModifier() const;
    void SetSpawnModifier(NiPSysSpawnModifier *);
    NiPSysColliderManager *GetManager() const;
    NiPSysCollider *GetNext() const;
    void SetNext(NiPSysCollider *pkNext);
    void SetManager(NiPSysColliderManager *pkManager) { m_pkManager = pkManager; }
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
protected:
    NiPSysCollider();
    NiPSysCollider(float fBounce, bool bSpawnOnCollide, bool bDieOnCollide, NiPSysSpawnModifier *pkSpawnModifier);
public:
    static const NiRTTI ms_RTTI;
protected:
    float m_fBounce;
    bool m_bSpawnOnCollide;
    bool m_bDieOnCollide;
    NiPSysSpawnModifier *m_pkSpawnModifier;
    NiPoint3 m_kCollisionPoint;
    float m_fCollisionTime;
    NiPSysColliderManager *m_pkManager;
    NiPointer<NiPSysCollider> m_spNext;
};

#include "gamebryo/corelibs/niparticle/nipsyscollider.inl"
