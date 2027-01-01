#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/ninode.h"

class BSMasterParticleSystem;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiPSysVolumeEmitter;
class NiParticles;
class NiRTTI;
class NiStream;
class NiUpdateData;
template <class T> class NiPointer;

class BSMasterParticleSystem : public NiNode {
public:
    class DebugInfo {
    public:
        static const unsigned int MAX_CHILDREN;
        unsigned int uiEmitterCount;  // 0x0
        unsigned int uiChildCount;  // 0x4
        unsigned int uiModifierCount;  // 0x8
        const char * pChildName[10];  // 0x10
        unsigned int uiChildMaxEmitterCount[10];  // 0x60
        unsigned int uiChildMaxParticleCount[10];  // 0x88
        unsigned int uiChildParticleCount[10];  // 0xb0
    };
    typedef BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> EmitterObjList;
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(BSMasterParticleSystem * apDest, NiCloningProcess & arCloneData);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject *);
    static NiObject * CreateObject();
    BSMasterParticleSystem();
    virtual ~BSMasterParticleSystem();
    virtual void UpdateDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void UpdateRigidDownwardPass(NiUpdateData & UpdateData, unsigned int uFlags);
    virtual void PostLinkObject(NiStream & kStream);
    void SetMaxEmitterObj(unsigned short ausMaxEmitterObj);
    void AddEmitterObj(NiAVObject * apEmitterObj);
    void ClearAllEmitterObj();
    void ClearAllParticles();
    void UpdateParticleSystemList();
    void EmitParticles(NiPSysVolumeEmitter * apEmitter, float afTime, unsigned int auiNumParticlesPerEmitter, const float * apfAges, unsigned int auiNumEmitters);
    unsigned short GetActiveEmitterObjCount() const { return usActiveEmitterObjCount; }
    bool QDestroyWhenNotInUse() const { return bDestroyWhenNotInUse; }
    void SetDestroyWhenNotInUse(bool abVal) { bDestroyWhenNotInUse = abVal; }
    void SetIndex(unsigned int auiIndex) { uiIndex = auiIndex; }
    unsigned int GetIndex() const { return uiIndex; }
    void SetMaxParticlesPerFrame(unsigned short ausMaxParticlesPerFrame) { usMaxParticlesPerFrame = ausMaxParticlesPerFrame; }
    void GetDebugInfo(BSMasterParticleSystem::DebugInfo & apInfo) const;
    static bool IsMasterParticleSystem(NiParticles * apSystem);
    unsigned int GetChildParticleCount() const;
protected:
    void ClearUnreferencedEmitters();
    bool ChildHasActiveParticles() const;
public:
    static const NiRTTI ms_RTTI;
    static const unsigned short MAX_ACTIVE_EMITTER_COUNT_DEFAULT;
    static const unsigned int INVALID_INDEX;
protected:
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> lEmitterObjList;  // 0x140
    BSTArray<NiParticles *, BSTArrayHeapAllocator> ChildParticles;  // 0x158
    unsigned int uiIndex;  // 0x170
    float fMasterPSysTime;  // 0x174
    unsigned short usActiveEmitterObjCount;  // 0x178
    unsigned short usMaxEmitterObj;  // 0x17a
    unsigned short usMaxParticlesPerFrame;  // 0x17c
    bool bDestroyWhenNotInUse;  // 0x17e
};
