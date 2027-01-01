#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include "BSTArray.h"
#include "NiObject.h"

// @f4 0x141cd5a60
// BSParticleSystemManager::BSParticleSystemManager   bsparticlesystemmanager.cpp:34
namespace f4m_141cd5a70 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A scene graph node with children.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiNode {
public:
    NiNode(uint32_t childCount);
    virtual ~NiNode();

    uint8_t unknown08[0x138];
};

// Keeps the particle systems drawn together.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSParticleSystemManager : public NiNode {
public:
    BSParticleSystemManager();

    ~BSParticleSystemManager();
    BSTArray systems;
};

// src: modding community (Buffout 4 PDB)
BSParticleSystemManager::BSParticleSystemManager() : NiNode(0)
{
}
}   // namespace f4m_141cd5a70

// @f4 0x141cd6450
// BSParticleSystemManager::MakeMasterParticleSystem   bsparticlesystemmanager.cpp:758
namespace f4m_141cd6460 {
class NiAVObject
{
public:
    virtual ~NiAVObject();
};

class NiNode : public NiAVObject
{
};

extern char DAT_1438cc980[1];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* apBuffer, unsigned int* apInitFence);

class BSMasterParticleSystem : public NiNode
{
public:
    uint8_t pad08[0x178];

    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void AttachEmitter(NiNode* apBaseNode, bool abFlag);

    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0x10, true);
    }

    BSMasterParticleSystem();
    void UpdateParticleSystemList();
};

extern bool BSParticleSystemManager_CheckEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);
extern bool BSParticleSystemManager_ReplaceEmitterRecurse(NiAVObject* apBaseNode, BSMasterParticleSystem* apMaster);

class BSParticleSystemManager : public NiNode
{
public:
    static BSMasterParticleSystem* MakeMasterParticleSystem(NiNode* apBaseNode);
};

// src: PC_PDB_2019 0x141cd6460
BSMasterParticleSystem* BSParticleSystemManager::MakeMasterParticleSystem(NiNode* apBaseNode)
{
    BSMasterParticleSystem* pMaster = nullptr;

    if (BSParticleSystemManager_CheckEmitterRecurse(apBaseNode, nullptr))
    {
        pMaster = new BSMasterParticleSystem();
        BSParticleSystemManager_ReplaceEmitterRecurse(apBaseNode, pMaster);
        pMaster->AttachEmitter(apBaseNode, true);
        pMaster->UpdateParticleSystemList();
    }

    return pMaster;
}
}   // namespace f4m_141cd6460

// @f4 0x141cd7050
// BSParticleSystemManager::QueuedMPS::~QueuedMPS
namespace f4m_141cd7060 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement((long*)&uiRefCount);
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t uiRefCount;
};

class NiAVObject : public NiRefObject {};
class NiNode : public NiAVObject {};
class BSValueNode : public NiNode {};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (pObject)
            pObject->DecRefCount();
    }

    T* pObject;
};

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    ~BSTArray();
};

namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        ~RHandleType();

        T* pEntry;
    };
}

typedef BSResource::EntryDB<BSModelDB::DBTraits> ModelDB;
typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, ModelDB>::CArgs> ModelEntry;

extern "C" ModelDB* DAT_1458cd0a0;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };

    template <>
    inline RHandleType<ModelEntry, ModelDB>::~RHandleType() {
        ModelEntry* pEntry = this->pEntry;
        if (pEntry) {
            ModelDB* pDB = DAT_1458cd0a0;
            if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEntry)) {
                // The ring slot before the current one; kept as add/and like the shipped code.
                const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                pDB->aQueues[ruiPrev & 511].Push(pEntry);
            }
        }
    }
}

class BSParticleSystemManager {
public:
    class QueuedMPS {
    public:
        ~QueuedMPS();

        BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> pEmitters;
        BSResource::RHandleType<ModelEntry, ModelDB> Handle;
        NiPointer<BSValueNode> spValueNode;
        uint32_t uiParticleCap;
        uint32_t uiIndex;
        bool bAlwaysLoaded;
    };
};

// src: PC_PDB_2019 0x141cd7060
BSParticleSystemManager::QueuedMPS::~QueuedMPS() {
}
}   // namespace f4m_141cd7060
