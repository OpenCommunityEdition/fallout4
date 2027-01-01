#pragma once
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/niparticle/nipsysmeshupdatemodifier.h"

class BSFixedString;
class BSPSysHavokUpdateModifier;
class NiAVObject;
class NiCloningProcess;
class NiColorA;
class NiObject;
class NiPSysData;
class NiPSysRotationModifier;
class NiPoint3;
class NiRTTI;
class NiStream;

class BSPSysHavokUpdateModifier : public NiPSysMeshUpdateModifier {
public:
    class ICollisionObjectHandler {
    public:
        virtual ~ICollisionObjectHandler() {}
        virtual void AddToWorld(NiAVObject &, const NiPoint3 &, const NiPoint3 &) = 0;
        virtual void RemoveFromWorld(NiAVObject &) = 0;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(BSPSysHavokUpdateModifier *apDest, NiCloningProcess &arCloning);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    BSPSysHavokUpdateModifier();
    virtual ~BSPSysHavokUpdateModifier();
    void SetCollisionObjectHandler(ICollisionObjectHandler *apHandler);
    void SetRotationModifier(NiPointer<NiPSysRotationModifier> &aspRotationModifier);
    virtual bool Update(float, NiPSysData *, NiPoint3 *, NiPoint3 *, NiColorA *);
    virtual void Initialize(NiPSysData *apData, unsigned short ausNewParticle, NiPoint3 *apVerts);
    virtual void PostLinkObject(NiStream &arStream);
    virtual void ProcessClone(NiCloningProcess &arCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void CopyUpdateModifier(NiPSysMeshUpdateModifier &arMeshModifier);
    static const NiRTTI ms_RTTI;
    static BSFixedString HavokUpdateModTagS;
private:
    ICollisionObjectHandler *pCollisionObjectHandler;
    NiPointer<NiPSysRotationModifier> spRotationModifier;
};
