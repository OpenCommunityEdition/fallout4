#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1410c5800
// CombatBehaviorResource::CombatBehaviorResource   combatbehaviorresource.cpp:23
namespace f4m_1410c5810 {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};


extern unsigned int NiRefObject_ms_uiObjects;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&NiRefObject_ms_uiObjects)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 0x1410c5810
// Game/AI/Combat/CombatBehaviorResource.cpp

class BSFixedString
{
public:
    BSFixedString(const BSFixedString& kOther);

    void* pData;  // BSStringPool::Entry*
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class CombatBehaviorThread;
class CombatBehaviorResource;

class CombatBehaviorController
{
public:
    void AddResource(CombatBehaviorResource* apResource);
};

class CombatBehaviorResource : public NiRefObject
{
public:
    CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID);

    CombatBehaviorController* pController;
    BSFixedString ResourceID;
    CombatBehaviorThread* pOwner;
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> InterruptedThreadStack;
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;
};

CombatBehaviorResource::CombatBehaviorResource(CombatBehaviorController* apController, const BSFixedString& arResourceID)
    : pController(apController), ResourceID(arResourceID), pOwner(0)
{
    pController->AddResource(this);
}
}   // namespace f4m_1410c5810

// @f4 0x1410c6730
// CombatBehaviorAcquireResource::LoadGame   combatbehaviorresource.cpp:349
namespace f4m_1410c6740 {
// src: PC_PDB_2019 0x1410c6740
// CombatBehaviorAcquireResource::LoadGame

class BGSLoadGameBuffer;
class BGSLoadFormBuffer;
class BGSLoadFormData;
class CombatBehaviorResource;
class CombatBehaviorThread;
class CombatBehaviorController;
class CombatBehaviorTreeNode;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

extern void BGSLoadGameBuffer_LoadStringA(BGSLoadGameBuffer* buffer, BSFixedString* out);

class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* data, unsigned int size, unsigned int count);
};

class BGSLoadFormData {
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {
};

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T>
struct CombatFlagsT {
    T value;
    void LoadGame(BGSLoadGameBuffer* buffer);
};

struct CombatBehaviorBranch {
};

class CombatBehaviorController {
public:
    bool GetResource(const BSFixedString& resourceID, NiPointer<CombatBehaviorResource>& resource);
};

class CombatBehaviorThread {
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent);
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    char pad0[0x138];
    const CombatBehaviorTreeNode* pRootNode;
    char pad1[0x18];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern unsigned int DAT_1438cce00;

struct MemoryManager {
    void* Allocate(unsigned __int64 size, unsigned int alignment, bool clear);
    friend class CombatBehaviorAcquireResource;
protected:
    static void UpdateInitState(char* data, unsigned int* fence);
public:
};

extern MemoryManager DAT_1438cc980;

class CombatBehaviorAcquireResource : public CombatBehaviorBranch {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatBehaviorResource> spResource;
    unsigned int uiPriority;
    CombatFlagsT<int> Flags;
    CombatBehaviorThread* pChildThread;
};

void CombatBehaviorAcquireResource::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    BSFixedString resourceID;
    BGSLoadGameBuffer_LoadStringA(apLoadGameBuffer, &resourceID);
    apLoadGameBuffer->LoadDataEndian(&uiPriority, 4, 4);
    Flags.LoadGame(apLoadGameBuffer);

    CombatBehaviorThread* currentThread = CombatBehaviorController_pCurrentThread;
    currentThread->pController->GetResource(resourceID, spResource);

    if (Flags.value & 0x80000000) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

        void* memory = DAT_1438cc980.Allocate(0x198, 0, false);
        pChildThread = memory ? new (memory) CombatBehaviorThread(currentThread->pController, currentThread) : 0;
        pChildThread->Descend(currentThread->pRootNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, pChildThread);
    }
}
}   // namespace f4m_1410c6740
