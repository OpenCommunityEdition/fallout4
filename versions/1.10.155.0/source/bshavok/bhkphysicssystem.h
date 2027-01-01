#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "havok/common/base/types/hkrefptr.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkPhysicsSystem;
class bhkRagdollSystem;
class bhkWorld;
class hkTransformf;
class hkaPose;
class hkaSkeleton;
class hkbnpRagdollInterface;
class hknpBSWorld;
class hknpConstraintCinfo;
class hknpMaterial;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpRagdollData;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpMotionCinfo;
template <class T> class BSScrapArray;
template <class T> class hkLocalArray;

class bhkPhysicsSystem : public NiObject {
public:
    virtual bhkPhysicsSystem *CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA);
    virtual bool RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId> &arBodyIdA);
protected:
    virtual hknpPhysicsSystem *CreateInstanceImpl(bhkWorld &arWorld, const hkTransformf &arInitialTransf);
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloning);
    void CopyMembers(bhkPhysicsSystem *apDest, NiCloningProcess &arCloning);
    bhkPhysicsSystem(hknpPhysicsSystemData &arSystemData);
    bhkPhysicsSystem();
    bool CreateInstance(bhkWorld &arWorld, const hkTransformf &arInitialTransf);
    bool ReleaseInstance();
    bool HasInstance() const { return spSystemInstance != nullptr; }
    bool HasInstanceInWorld(bhkWorld &arWorld) const;
    bool IsSameInstance(hknpPhysicsSystem *apSystemInstance) const;
    hknpBodyId GetBodyId(unsigned int auiBodyIdx) const;
    bool ContainsBodyId(hknpBodyId aBodyId) const;
    hknpBSWorld *accessWorld();
    bhkWorld *accessBhkWorld();
    const hknpBSWorld *getWorld() const;
    const bhkWorld *getBhkWorld() const;
    void SetActivateOnAdd(bool aActivate) { ActivateOnAdd = aActivate; }
    bool AddToWorld();
    bool RemoveFromWorld();
    bool ChangeWorld(bhkWorld &arWorld, const hkTransformf &arInitialTransf);
    const hknpBodyCinfo &GetBodyCinfo(unsigned int auiBodyIdx) const;
    const hknpMotionCinfo &GetMotionCinfo(unsigned int auiMotionIdx) const;
    const hknpMaterial &GetMaterialCinfo(unsigned int auiMaterialIdx) const;
    const hknpConstraintCinfo &GetConstraintCinfo(unsigned int auiConstraintIdx) const;
    unsigned int GetNumBodies() const;
    unsigned int GetNumConstraintCinfo() const;
    unsigned int GetNumMotionCinfo() const;
    hknpPhysicsSystemData *AccessSystemData();
    static const NiRTTI ms_RTTI;
protected:
    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    hkRefPtr<hknpPhysicsSystem> spSystemInstance;
    bool ActivateOnAdd;
};

class bhkRagdollSystem : public bhkPhysicsSystem {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pStrings);
#endif
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloning);
    void CopyMembers(bhkRagdollSystem *apDest, NiCloningProcess &arCloning);
    bhkRagdollSystem(hknpRagdollData &arSystemData);
    bhkRagdollSystem();
    hkbnpRagdollInterface *CreateRagdollInterface() const;
    const hkaSkeleton *GetSkeleton() const;
    bool GetPoseWorldSpace(hkaPose &arPoseOut) const;
    virtual bhkPhysicsSystem *CreateUniqueSystem(const BSScrapArray<unsigned int> &arBodyIdxA);
    virtual bool RemoveSubSystemFromWorld(const hkLocalArray<hknpBodyId> &arBodyIdA);
protected:
    virtual hknpPhysicsSystem *CreateInstanceImpl(bhkWorld &arWorld, const hkTransformf &arInitialTransf);
public:
    static const NiRTTI ms_RTTI;
};
