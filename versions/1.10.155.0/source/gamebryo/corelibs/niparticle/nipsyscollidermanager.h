#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysmodifier.h"

class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysCollider;
class NiPSysColliderManager;
class NiPSysData;
class NiPoint3;
class NiRTTI;
class NiStream;

class NiPSysColliderManager : public NiPSysModifier {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiPSysColliderManager *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiPSysColliderManager();
public:
    NiPSysColliderManager(const char *pcName, NiPSysCollider *pkColliders);
    virtual bool Update(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors);
    NiPSysCollider *GetColliders();
    void SetColliders(NiPSysCollider *);
    void AddCollider(NiPSysCollider *);
    void RemoveCollider(NiPSysCollider *pkCollider);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<NiPSysCollider> m_spColliders;
};
