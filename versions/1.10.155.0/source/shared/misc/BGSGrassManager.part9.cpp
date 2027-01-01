#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSNonReentrantSpinLock.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "BSTArray.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x140191c00
// BGSGrassManager::ProcessAttachQueue   bgsgrassmanager.cpp:1171
namespace f4m_140191c10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // Windows API

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;   // 0x0
};

class NiAVObject : public NiRefObject {};
class BSInstanceTriShape : public NiAVObject {};

class NiNode : public NiAVObject {
public:
    virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06();
    virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16();
    virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf20(); virtual void vf21();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26();
    virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf40(); virtual void vf41();
    virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46();
    virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf50(); virtual void vf51();
    virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56();
    virtual void vf57();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // slot 58 (+0x1d0)
};

class BSMultiStreamInstanceTriShape {
public:
    static void ProcessGroupAttachQueue();
};

class GrassType;

// src: PC_PDB_2019 BSTSDMTraits / BSTSingletonSDMOpStaticBuffer / BSTSingletonSDMBase / BSTSingletonSDM (empty, size 1)
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Op> struct BSTSDMTraits {};
template <class Traits> struct BSTSingletonSDMBase;
template <class T, class Op>
struct BSTSingletonSDMBase<BSTSDMTraits<T, Op> > : BSTSDMTraits<T, Op>, Op {};
template <class T, template <class> class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op<T> > > {};

// src: PC_PDB_2019 class layouts BSTHashMap / BSTHashMapBase / BSTScatterTable / BSTScatterTableBase / BSTScatterTableKernel
// (empty traits, hash policy and allocator bases; the kernel's counters and the table pointer)
template <class K, class V> struct BSTScatterTableEntry;
struct BSTScatterTableTraitsBase {};          // src: reasoned (empty traits base)
struct BSTScatterTableDefaultHashPolicyBase {};   // src: reasoned (empty hash policy base)
struct BSTScatterTableHeapAllocatorBase {};   // src: reasoned (empty allocator base)
template <class K, class V>
struct BSTScatterTableKernel : BSTScatterTableTraitsBase, BSTScatterTableDefaultHashPolicyBase {
    unsigned int uiSize;                        // 0x04
    unsigned int uiFree;                        // 0x08
    unsigned int uiLastFree;                    // 0x0c
    BSTScatterTableEntry<K, V>* pTerminator;    // 0x10
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V>, BSTScatterTableHeapAllocatorBase {
    BSTScatterTableEntry<K, V>* pTable;         // 0x20
};
struct BSTHashMapTraitsBase {};               // src: reasoned (empty traits base)
template <class K, class V>
struct BSTHashMap : BSTHashMapTraitsBase, BSTScatterTableBase<K, V> {};

class BGSGrassManager : public BSTSingletonSDM<BGSGrassManager, BSTSingletonSDMOpStaticBuffer> {
public:
    void ProcessAttachQueue();

    bool bSavingData;                                 // 0x01
    BSTHashMap<unsigned __int64, GrassType*> GrassTypeMap;   // 0x08
    BSNonReentrantSpinLock GrassTypeMapLock;          // 0x38
    BSNonReentrantSpinLock AttachQueueLock;           // 0x3c
    BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator> AttachQueue;   // 0x40
    float fGrassRadius;                               // 0x58
    NiPointer<NiNode> spGrassNode;                    // 0x60
    int iGrassEvalRadius;                             // 0x68
    int iGrassEvalSquared;                            // 0x6c
    unsigned int uiEvalChunkRadius;                   // 0x70
    unsigned short* pInstanceData;                    // 0x78
    bool bEnabled;                                    // 0x80
};


// BSNonReentrantSpinLock::Lock (0x140004c90): spin with a Sleep(0) back-off, then Sleep(1).
// src: reasoned (body from the disassembly of 0x140004c90)
inline void BSNonReentrantSpinLock_Lock(BSNonReentrantSpinLock* apLock)
{
    unsigned int uiSpin = 0;   // src: reasoned
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&apLock->uiLock), 1, 0) != 0) {
        if (uiSpin < 10000) {
            ++uiSpin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
}

// src: reasoned (the default policy calls the lock's own Lock and Unlock)
template <>
struct BSAutoLockDefaultPolicy<BSNonReentrantSpinLock> {
    static void Lock(BSNonReentrantSpinLock& arLock) { BSNonReentrantSpinLock_Lock(&arLock); }
    static void Unlock(BSNonReentrantSpinLock& arLock)
    {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&arLock.uiLock), 0);
    }
};

// src: exe symbols (??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z)
enum MEM_CONTEXT {
    MC_GRASS = 0x20   // src: reasoned (the grass manager's context)
};

// Files the allocations of its scope under a memory context; restores the previous one at scope exit.
// src: exe symbols (AutoMemContext, constructor 0x1400078e0; body from its disassembly)
class AutoMemContext {
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS);
        etMemContextS = aeContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }
    MEM_CONTEXT eOldContext;   // src: reasoned
};

// A cursor over the queue's items, held in a one-member struct.  src: reasoned
// Q14: the cursor lives in a struct so its register is picked before the lock's, as in the game's code
struct QueueCursor {
    NiPointer<BSInstanceTriShape>* pItem;   // src: reasoned
};

// src: PC_PDB_2019 0x140191c10
void BGSGrassManager::ProcessAttachQueue()
{
    AutoMemContext kMemContext(MC_GRASS, true, __FILE__, __LINE__);
    BSAutoLock<BSNonReentrantSpinLock> kLock(AttachQueueLock);
    for (unsigned int i = 0; i < AttachQueue.size; ++i)
        spGrassNode->AttachChild(static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data)[i], true);
    QueueCursor kItems = { static_cast<NiPointer<BSInstanceTriShape>*>(AttachQueue.data) };   // Q14: struct cursor (register order)
    if (kItems.pItem) {
        if (AttachQueue.size) {
            unsigned __int64 uiCount = AttachQueue.size;   // src: reasoned
            do {
                kItems.pItem->~NiPointer<BSInstanceTriShape>();
                ++kItems.pItem;
            } while (--uiCount);
        }
        AttachQueue.size = 0;
    }
    BSMultiStreamInstanceTriShape::ProcessGroupAttachQueue();
}
}   // namespace f4m_140191c10
