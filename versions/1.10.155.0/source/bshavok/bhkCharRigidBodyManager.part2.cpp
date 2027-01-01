#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x141dd40b0
// bhkCharRigidBodyManager::~bhkCharRigidBodyManager   bhkcharrigidbodymanager.cpp:83
namespace f4m_141dd40c0 {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTAlignedHeapArrayAllocatorBase
{
public:
    void Deallocate();

    void* data;
    unsigned int capacity;
};

void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);

// The aligned allocator and BSTArrayBase with their out-of-line destructors.
struct BSTAlignedHeapArrayAllocatorOwner : BSTAlignedHeapArrayAllocatorBase
{
    ~BSTAlignedHeapArrayAllocatorOwner() { BSTAlignedHeapArrayAllocatorBase_dtor(this); }
};

struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSTAlignedArray
{
public:
    ~BSTAlignedArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTAlignedHeapArrayAllocatorOwner allocator;
    BSTArrayBaseOwner base;
};

class bhkCharRigidBodyController;
class bhkCharRigidBodyControllerIndexTable;
void BSTScatterTableBase_dtor(bhkCharRigidBodyControllerIndexTable* table);

// The scatter table behind BSTHashMap<bhkCharRigidBodyController*, unsigned int>; destructor out of line.
class bhkCharRigidBodyControllerIndexTable
{
public:
    ~bhkCharRigidBodyControllerIndexTable() { BSTScatterTableBase_dtor(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class bhkCharRigidBodyControllerIndexMap
{
public:
    unsigned __int64 uiPolicy;
    bhkCharRigidBodyControllerIndexTable table;
};

class bhkIWorldStepListener
{
public:
    virtual ~bhkIWorldStepListener() {}

    void* pWorld;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        char deferredState[0x48];
    };

    virtual ~bhkCharRigidBodyManager();

    BSTArray<bhkCharRigidBodyController*> RigidBodyControllersA;
    bhkCharRigidBodyControllerIndexMap mRigidBodyControllerIndex;
    BSTAlignedArray<ThreadLocalCharRBDeferredCmds> DeferredCommandsA;
};

// src: PC_PDB_2019 0x141dd40c0
bhkCharRigidBodyManager::~bhkCharRigidBodyManager()
{
}
}   // namespace f4m_141dd40c0
