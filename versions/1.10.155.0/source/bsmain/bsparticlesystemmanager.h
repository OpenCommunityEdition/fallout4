#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bsmasterparticlesystem.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSMasterParticleSystem;
class BSParticleSystemManager;
class BSTArrayHeapAllocator;
class BSValueNode;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
namespace BSModelDB { struct DBTraits; }
namespace BSResource { template <class T, class U> class Entry; template <class T> class EntryDB; }

class BSParticleSystemManager : public NiNode {
public:
    struct QueuedMPS {
        QueuedMPS(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &aHandle, BSValueNode *apValueNode, unsigned int auiParticleCap, unsigned int auiIndex, bool abAlwaysLoaded);
        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> pEmitters;
        BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > Handle;
        NiPointer<BSValueNode> spValueNode;
        unsigned int uiParticleCap;
        unsigned int uiIndex;
        bool bAlwaysLoaded;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void CopyMembers(BSParticleSystemManager *pDest, NiCloningProcess &arCloneData);
    BSParticleSystemManager();
    virtual ~BSParticleSystemManager();
    virtual void AttachChild(NiAVObject *, bool);
    virtual void DetachChild(NiAVObject *pkChild, NiPointer<NiAVObject> &aspAVObject);
    virtual void DetachChild(NiAVObject *pkChild);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject> &);
    virtual void DetachChildAt(unsigned int i);
    virtual void SetAt(unsigned int, NiAVObject *, NiPointer<NiAVObject> &);
    virtual void SetAt(unsigned int i, NiAVObject *pkChild);
    void AddEmitter(unsigned int auiMasterParticleSystemIndex, NiAVObject *apEmitter);
    void ClearAllParticles();
    static void ReadLock();
    static void ReadUnlock();
    void UpdateChild(NiUpdateData &updateData, unsigned int auiIndex);
    void UpdateAll(NiUpdateData &updateData);
    void FlushAddQueue();
    static BSMasterParticleSystem *MakeMasterParticleSystem(NiNode *apBaseNode);
    static bool IsValidMasterParticleSystem(NiAVObject *apObject);
    void QueueMPS(BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSModelDB::DBTraits> > &aHandle, bool abAlwaysLoaded, unsigned int auiIndex, unsigned int auiParticleCap, BSValueNode *apValueNode);
    void AddMasterParticleSystem(BSMasterParticleSystem *apMasterParticleSystem) { AttachChild(apMasterParticleSystem, true); }
    void RemoveMasterParticleSystem(unsigned int auiIndex);
    void RemoveMasterParticleSystem(BSMasterParticleSystem *auiIndex) {
        NiPointer<NiAVObject> spPointer(0);
        DetachChild(auiIndex, spPointer);
    }
    BSMasterParticleSystem *GetMasterParticleSystem(unsigned int auiIndex) const;
    static BSParticleSystemManager *GetMasterParticleSystemManager() { return spInstance; }
    static void SetMasterParticleSystemManager(BSParticleSystemManager *apInstance) { spInstance = apInstance; }
    static void FreeMasterParticleSystemManager() {
        spInstance->AttachParent(0);
        spInstance = 0;
    }
protected:
    unsigned int FindChildIndex(NiAVObject *apChild);
    static bool ReplaceEmitterRecurse(NiAVObject *apObject, BSMasterParticleSystem *apMasterSystem);
    static bool CheckEmitterRecurse(NiAVObject *apObject, BSMasterParticleSystem *apMasterSystem);
public:
    static const NiRTTI ms_RTTI;
    static const unsigned int INITIAL_INDEX_TO_CHILD_LOOKUP_SIZE;
    static const unsigned int INITIAL_INDEX_TO_CHILD_LOOKUP_SIZE_INCREMENT;
protected:
    static NiPointer<BSParticleSystemManager> spInstance;
    BSTArray<BSParticleSystemManager::QueuedMPS *, BSTArrayHeapAllocator> AddQueue;
};
