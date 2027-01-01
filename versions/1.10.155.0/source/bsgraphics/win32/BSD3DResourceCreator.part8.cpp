#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d4d500
// BSSmallBlockAllocatorUtil::TLockingUserPool<64,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::`scalar deleting destructor'
namespace f4m_141d4d510 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d510

// @f4 0x141d4d560
// BSSmallBlockAllocatorUtil::TLockingUserPool<80,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::`scalar deleting destructor'
namespace f4m_141d4d570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d570

// @f4 0x141d4d5c0
// BSSmallBlockAllocatorUtil::TLockingUserPool<88,BSGraphics::ResourceCacheAllocator,BSNonReentrantSpinLock>::`scalar deleting destructor'
namespace f4m_141d4d5d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSSmallBlockAllocatorUtil_UserPoolBase_dtor(void*, int);

void* BSSmallBlockAllocatorUtil_TLockingUserPool_scalar_deleting_destructor_3(void* apArg1, int apArg2)
{
    BSSmallBlockAllocatorUtil_UserPoolBase_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d5d0

// @f4 0x141d4d620
// BSD3DResourceCreator::`scalar deleting destructor'
namespace f4m_141d4d630 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSD3DResourceCreator_dtor(void*, int);

void* BSD3DResourceCreator_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSD3DResourceCreator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d4d630

// @f4 0x141d4d680
// BSEventFlag::`scalar deleting destructor'
namespace f4m_141d4d690 {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* handle);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* imp_CloseHandle;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_141d4d690 {
    void* handle;
};

extern "C" Cls_141d4d690* BSEventFlag_scalar_deleting_destructor(Cls_141d4d690* self, uint32_t flags)
{
    CloseHandle(self->handle);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_141d4d690

// @f4 0x141d4d6e0
// BSD3DResourceCreator::BufferAllocator::`scalar deleting destructor'
namespace f4m_141d4d6f0 {
// src: PC_PDB_2019 0x141d4d6f0
// BSD3DResourceCreator::BufferAllocator::`scalar deleting destructor'(unsigned int)
//
// Runs the allocator's destructor (its small-block pool first, then the eight buffer heaps) and, when the
// low bit of the flags asks for it, hands the object's memory back to the memory manager.

// The engine's allocator front end. It sits in the executable's data (the memory manager's own block) and
// keeps the fence word that says whether the heap state is initialised.
extern unsigned int DAT_1438cce00;

class MemoryManager;
extern MemoryManager DAT_1438cc980;

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned);

    // Gives memory back: the heap state is brought up to date first when that has not happened yet.
    static void Free(void* p)
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(p, false);
    }

protected:
    static void UpdateInitState(char* block, unsigned int* fence);
};

namespace BSSmallBlockAllocatorUtil
{
    class UserPoolBase
    {
    public:
        virtual ~UserPoolBase();

        char m_poolData[0x38];
    };
}

class BSD3DResourceCreator
{
public:
    class BufferAllocator
    {
    public:
        // One heap of D3D buffers.
        class D3DBufferHeap
        {
        public:
            ~D3DBufferHeap();

            char m_heapData[0x130];
        };

        D3DBufferHeap HeapA[8];                                        // +0x000
        BSSmallBlockAllocatorUtil::UserPoolBase StoreBlockAllocator;   // +0x980 (a StoreBlockAlloc)
        unsigned int CurrAllocHeap;                                    // +0x9C0
        unsigned int HeapsInUse;                                       // +0x9C4
    };
};

void* BSD3DResourceCreator_BufferAllocator_scalar_deleting_destructor(BSD3DResourceCreator::BufferAllocator* self, unsigned int flags)
{
    self->~BufferAllocator();
    if (flags & 1)
        MemoryManager::Free(self);
    return self;
}
}   // namespace f4m_141d4d6f0
