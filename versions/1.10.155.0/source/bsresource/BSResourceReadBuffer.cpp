#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <windows.h>
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "NiPoint3.h"

// @f4 0x141b8ee60
// BSResource::ReadBuffer::InitSDM   bsresourcereadbuffer.cpp:153
namespace f4m_141b8ee70 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* BufferDesc_ctor(void*);

void BSResource_ReadBuffer_InitSDM()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = BufferDesc_ctor(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8ee70

// @f4 0x141b8ee90
// BSResource::ReadBuffer::KillSDM   bsresourcereadbuffer.cpp:157
namespace f4m_141b8eea0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void BSResource_ReadBuffer_KillSDM()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8eea0

// @f4 0x141b8ef00
// BSResource::ReadBuffer::AllocateAlign   bsresourcereadbuffer.cpp:166
namespace f4m_141b8ef10 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

namespace
{
    // src: reasoned names for the allocation header and its link and size.
    struct ReadBufferAllocation
    {
        ReadBufferAllocation* previous;
        size_t size;
    };

    // src: PC_PDB_2019 0x141b8f0b0 for BufferDesc, reasoned names for its fields.
    struct BufferDesc
    {
        void* backingAllocation;
        unsigned char* buffer;
        unsigned char* next;
        unsigned char* end;
        ReadBufferAllocation* lastAllocation;
        BSSpinLock lock;
    };
}

extern BufferDesc* DAT_145c08d50;

namespace BSResource
{
namespace ReadBuffer
{
    // src: PC_PDB_2019 0x141b8ef10
    void* AllocateAlign(unsigned __int64 aSize, unsigned __int64 aAlignment)
    {
        BufferDesc* desc = DAT_145c08d50;
        void* allocation = 0;

        do {
            if (desc->lock.owningThread != GetCurrentThreadId()) {
                const unsigned long threadId = GetCurrentThreadId();
                if (desc->lock.owningThread == threadId) {
                    _InterlockedIncrement(reinterpret_cast<volatile long*>(&desc->lock.lockCount)); // Q14: BSSpinLock.h:31
                } else {
                    const bool acquired =
                        _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&desc->lock.lockCount), 1, 0) == 0; // Q14: BSSpinLock.h:31
                    if (!acquired)
                        break;
                    desc->lock.owningThread = threadId;
                    _mm_mfence();
                }
            }

            unsigned int alignment = 16;
            if (static_cast<unsigned int>(aAlignment) < alignment)
                alignment = static_cast<unsigned int>(aAlignment);

            if (desc->buffer != allocation) {
                ReadBufferAllocation* header = reinterpret_cast<ReadBufferAllocation*>(desc->next);
                unsigned char* data = reinterpret_cast<unsigned char*>(header + 1);

                if (alignment) {
                    const unsigned int misalignment = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(data)) & (alignment - 1);
                    if (misalignment) {
                        data += alignment - misalignment;
                        header = reinterpret_cast<ReadBufferAllocation*>(data) - 1;
                    }
                }

                const unsigned int size = static_cast<unsigned int>(aSize);
                unsigned char* next = data + size;
                if (next < desc->end) {
                    header->size = size;
                    ReadBufferAllocation* previous = desc->lastAllocation;
                    allocation = data;
                    header->previous = previous;
                    desc->lastAllocation = header;
                    desc->next = next;
                }
            }

        } while (false);

        return allocation;
    }
}
}
}   // namespace f4m_141b8ef10

// @f4 0x141b8efd0
// BSResource::ReadBuffer::Allocate   bsresourcereadbuffer.cpp:180
namespace f4m_141b8efe0 {
void BSResource_ReadBuffer_AllocateAlign(void*, int);

void BSResource_ReadBuffer_Allocate(void* apArg1)
{
    BSResource_ReadBuffer_AllocateAlign(apArg1, 0x10);
}
}   // namespace f4m_141b8efe0

// @f4 0x141b8efe0
// BSResource::ReadBuffer::Deallocate   bsresourcereadbuffer.cpp:190
namespace f4m_141b8eff0 {
namespace BSResource {
namespace ReadBuffer {

struct BufferNode {
    BufferNode* next;       // src: reasoned name
    int32_t flags;
};

struct BufferDescriptors {
    void* pad0;
    BufferNode* endMarker;      // src: reasoned name
    BufferNode* scanCursor;     // src: reasoned name
    void* pad18;
    BufferNode* freeHead;       // src: reasoned name
    BSSpinLock lock;
};

void Deallocate(void* apPtr);

}
}

extern BSResource::ReadBuffer::BufferDescriptors* DAT_145c08d50;

// src: PC_PDB_2019 0x141b8eff0
void BSResource::ReadBuffer::Deallocate(void* apPtr)
{
    BufferDescriptors* inst = DAT_145c08d50;
    if (inst->endMarker) {
        uint64_t freeBit = 0x80000000u;
        uint64_t* header = reinterpret_cast<uint64_t*>(apPtr) - 1;
        *header |= freeBit;
        BufferNode* node = inst->freeHead;
        bool bDone = false;
        do {
            if (!node) {
                inst->scanCursor = inst->endMarker;
                bDone = true;
            } else if (!(node->flags & freeBit)) {
                bDone = true;
            } else {
                inst->scanCursor = node;
                node = node->next;
            }
        } while (!bDone);
        inst->freeHead = node;
    }
    if (inst->scanCursor == inst->endMarker)
        inst->lock.Unlock();
}
}   // namespace f4m_141b8eff0

// @f4 0x141b8f050
// BSResource::ReadBuffer::Contains   bsresourcereadbuffer.cpp:204
namespace f4m_141b8f060 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; true when the address lies inside the global block. Name unknown.
bool BSResource_ReadBuffer_Contains(const char* address)
{
    Block_145c08d50* block = DAT_145c08d50;
    return address >= block->begin && address < block->end;
}
}   // namespace f4m_141b8f060

// @f4 0x141b8f070
// BSTSingletonSDM<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer>   bstsingleton.h:173
namespace f4m_141b8f080 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; installs the global block and returns it. Name unknown.
Block_145c08d50* BSTSingletonSDM_ctor(Block_145c08d50* block)
{
    DAT_145c08d50 = block;
    return block;
}
}   // namespace f4m_141b8f080

// @f4 0x141b8f080
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc> > >::BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BufferD   bstsingleton.h:85
namespace f4m_141b8f090 {
// src: reasoned; the global block at 0x145c08d50 (begin at +8, end at +0x18)
struct Block_145c08d50 {
    void* unk00;      // 00
    const char* begin;  // 08
    void* unk10;      // 10
    const char* end;    // 18
};

extern Block_145c08d50* DAT_145c08d50;

// src: reasoned; installs the global block and returns it (a second setter). Name unknown.
Block_145c08d50* BSTSingletonSDMBase_ctor(Block_145c08d50* block)
{
    DAT_145c08d50 = block;
    return block;
}
}   // namespace f4m_141b8f090

// @f4 0x141b8f090
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc>::BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc>   bstsingleton.h:209
namespace f4m_141b8f0a0 {
void* BSTSingletonSDMOpStaticBuffer_ctor(void* value)
{
    return value;
}
}   // namespace f4m_141b8f0a0

// @f4 0x141b8f0a0
// `anonymous namespace'::BufferDesc::BufferDesc   bsresourcereadbuffer.cpp:39
namespace f4m_141b8f0b0 {
extern "C" {
extern void* DAT_145c08d50;
extern __declspec(thread) uint32_t etMemContextS;
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
}

struct TlsGuard_141b8f0b0 {
    uint32_t prev;
    TlsGuard_141b8f0b0(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~TlsGuard_141b8f0b0() { etMemContextS = prev; }
};

struct Pool_141b8f0b0 {
    uint64_t f00;
    uint8_t* f08;
    uint8_t* f10;
    uint8_t* f18;
    uint64_t f20;
    BSSpinLock lock;

    Pool_141b8f0b0* Init();
};

// Registers and allocates the global 24MB pool under TLS category 9.
// src: reasoned name
Pool_141b8f0b0* Pool_141b8f0b0::Init() {
    DAT_145c08d50 = this;
    f08 = 0;
    f10 = 0;
    f20 = 0;
    lock.owningThread = 0;
    lock.lockCount = 0;
    (void)lock;

    TlsGuard_141b8f0b0 guard(9);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    uint8_t* mem = static_cast<uint8_t*>(MemoryManager_Allocate(DAT_1438cc980, 0x1800000, 0x80, true));
    f08 = mem;
    if (mem) {
        f10 = mem;
        f18 = mem + 0x1800000;
    }
    return this;
}
}   // namespace f4m_141b8f0b0

// @f4 0x141b8f190
// `anonymous namespace'::BufferDesc::~BufferDesc   bsresourcereadbuffer.cpp:132
namespace f4m_141b8f1a0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void BufferDesc_dtor(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, true);
    }
    DAT_145c08d50 = nullptr;
}
}   // namespace f4m_141b8f1a0

// @f4 0x141b8f1e0
// `anonymous namespace'::BufferDesc::`scalar deleting destructor'
namespace f4m_141b8f1f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* DAT_145c08d50;
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

Object* BufferDesc_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    void* value3 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        void* value2 = apArg1->m8;
        if (DAT_1438cce00 != 2)
        {
            void* value = apArg1->m8;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value2 = value;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value2, 1);
        value3 = value2;
    }
    DAT_145c08d50 = 0;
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
}   // namespace f4m_141b8f1f0

// @f4 0x141b8f320
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc>::Destroy   bstsingleton.h:225
namespace f4m_141b8f330 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void BSTSingletonSDMOpStaticBuffer_Destroy(void* self)
{
    void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    if (ptr != nullptr) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, ptr, true);
    }
    DAT_145c08d50 = nullptr;
}
}   // namespace f4m_141b8f330

// @f4 0x141b8f370
// BSTSingletonSDM<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141b8f380 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* BufferDesc_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = BufferDesc_ctor(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8f380

// @f4 0x141b8f3a0
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc> > >::InitSDM   bstsingleton.h:101
namespace f4m_141b8f3b0 {
extern unsigned char DAT_145c08d60[];
extern void* DAT_145c08d50;
void* BufferDesc_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145c08d50 == 0)
    {
        DAT_145c08d50 = BufferDesc_ctor(DAT_145c08d60);
    }
}
}   // namespace f4m_141b8f3b0

// @f4 0x141b8f3d0
// BSTSingletonSDM<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141b8f3e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void BSTSingletonSDM_KillSDM()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8f3e0

// @f4 0x141b8f440
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::BufferDesc,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::BufferDesc> > >::KillSDM   bstsingleton.h:128
namespace f4m_141b8f450 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" void* DAT_145c08d50;

extern "C" void BSTSingletonSDMBase_KillSDM()
{
    void* p = DAT_145c08d50;
    if (p != nullptr) {
        void* block = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (block != nullptr) {
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, true);
        }
        DAT_145c08d50 = nullptr;
    }
}
}   // namespace f4m_141b8f450
