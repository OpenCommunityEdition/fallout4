#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x141bd8300
// BSPointerAllocatorSingleThread::Allocate   nitpointerallocatorsinglethread.cpp:34
namespace f4m_141bd8310 {
extern "C" void* DAT_145c0a618;
extern "C" void* DAT_145c0a610;
extern "C" void* DAT_145c0a608;
extern "C" uint32_t DAT_145c0a5f0;
extern "C" void* DAT_145c0a5e8;
extern "C" void* DAT_145c0a5e0;
extern "C" void* NiMalloc(uint32_t size);
extern "C" void BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* a, void* b);
extern "C" void* BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* a, void* b);

extern "C" void* BSPointerAllocatorSingleThread_Allocate()
{
    void* rax = DAT_145c0a618;
    if (rax != nullptr) {
        DAT_145c0a618 = *static_cast<void**>(rax);
        return rax;
    }
    uint8_t* p = static_cast<uint8_t*>(DAT_145c0a610);
    uint8_t* next = p + 0x18;
    if (next <= static_cast<uint8_t*>(DAT_145c0a608)) {
        DAT_145c0a610 = next;
        return p;
    }
    void* rbx;
    void* rdi = nullptr;
    if (DAT_145c0a5f0 != 0) {
        rbx = DAT_145c0a5e8;
        if (rbx == nullptr || *reinterpret_cast<uint16_t*>(static_cast<uint8_t*>(rbx) + 0x1a) == 0) {
            rbx = DAT_145c0a5e0;
        }
    } else {
        void* mem = NiMalloc(0x2000);
        rbx = static_cast<uint8_t*>(mem) + 0x1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(&DAT_145c0a5e0, rbx);
    }
    if (rbx != nullptr) {
        rdi = BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(&DAT_145c0a5e0, rbx);
    }
    return rdi;
}
}   // namespace f4m_141bd8310

// @f4 0x141bd8400
// BSPointerAllocatorSingleThread::_SDMShutdown   nitpointerallocatorsinglethread.cpp:40
namespace f4m_141bd8410 {
// The array of pending entries is stored in a lazily maintained global pointer;
// draining it repeatedly consumes entries until the pointer becomes null.
extern "C" void* DAT_145c0a5e0;
extern "C" void* DAT_145c0a600;

extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void** entries, void* entry);

void NiFree(void* p);

void BSPointerAllocatorSingleThread_SDMShutdown() {
    while (DAT_145c0a5e0)
        BSSmallBlockAllocatorUtil_Pool_RemovePage(&DAT_145c0a5e0, DAT_145c0a5e0);
    if (DAT_145c0a600)
        NiFree(DAT_145c0a600);
}
}   // namespace f4m_141bd8410

// @f4 0x141bd8450
// BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<24,`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::ExternalPoolAllocatorBase<24,`anonymous namespace'::BSPointerAllocatorPageA   bssmallblockallocator.h:213
namespace f4m_141bd8460 {
extern "C" void BSSmallBlockAllocatorUtil_Pool_ctor(void* self);
extern "C" void* NiMalloc(uint64_t size);

struct Cls_141bd8460 {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls_141bd8460* BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ctor(Cls_141bd8460* self, uint64_t size)
{
    BSSmallBlockAllocatorUtil_Pool_ctor(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (size > 0x18) {
        void* p = NiMalloc(size);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + size;
    }
    return self;
}
}   // namespace f4m_141bd8460

// @f4 0x141bd84b0
// BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24,`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::ExternalPoolAllocatorSingleThread<24,`anonymous namespace'::BSPoint   bssmallblockallocator.h:332
namespace f4m_141bd84c0 {
extern "C" void BSSmallBlockAllocatorUtil_Pool_ctor(void* self);
extern "C" void* NiMalloc(uint64_t size);

struct Cls_141bd8460 {
    uint8_t unk00[0x1c];
    uint32_t f1c;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
};

extern "C" Cls_141bd8460* BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_ctor(Cls_141bd8460* self, uint64_t size)
{
    BSSmallBlockAllocatorUtil_Pool_ctor(self);
    self->f1c = 0x18;
    self->f20 = nullptr;
    self->f28 = nullptr;
    self->f30 = nullptr;
    self->f38 = nullptr;
    if (size > 0x18) {
        void* p = NiMalloc(size);
        self->f20 = p;
        self->f30 = p;
        self->f28 = static_cast<uint8_t*>(p) + size;
    }
    return self;
}
}   // namespace f4m_141bd84c0

// @f4 0x141bd8510
// BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<24,`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::~ExternalPoolAllocatorBase<24,`anonymous namespace'::BSPointerAllocatorPage   bssmallblockallocator.h:224
namespace f4m_141bd8520 {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_f(void* ptr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* self);

struct List_141bd8520 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_dtor(List_141bd8520* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        NiFree_f(self->unk20);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(self);
}
}   // namespace f4m_141bd8520

// @f4 0x141bd8550
// BSSmallBlockAllocatorUtil::ExternalPoolAllocatorSingleThread<24,`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::~ExternalPoolAllocatorSingleThread<24,`anonymous namespace'::BSPoin   bssmallblockallocator.h:334
namespace f4m_141bd8560 {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_f(void* ptr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* self);

struct List_141bd8520 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorSingleThread_dtor(List_141bd8520* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    if (self->unk20 != nullptr) {
        NiFree_f(self->unk20);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(self);
}
}   // namespace f4m_141bd8560

// @f4 0x141bd8630
// BSSmallBlockAllocatorUtil::ExternalPoolAllocatorBase<24,`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::ClearPages   bssmallblockallocator.h:235
namespace f4m_141bd8640 {
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* self, void* node);
extern "C" void NiFree_f(void* ptr);

struct List_141bd8640 {
    void* head;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void BSSmallBlockAllocatorUtil_ExternalPoolAllocatorBase_ClearPages(List_141bd8640* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(self, node);
            node = self->head;
        } while (node != nullptr);
    }
    void* p = self->unk20;
    if (p != nullptr) {
        NiFree_f(p);
    }
}
}   // namespace f4m_141bd8640

// @f4 0x141bd86a0
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::ExternalAlloc   bssmallblockallocator.h:128
namespace f4m_141bd86b0 {
struct Entry
{
    uint8_t unknown000[0x1a];
    uint16_t unknown01a;
};

struct Object
{
    Entry* unknown000;
    Entry* unknown008;
    uint32_t unknown010;
};

struct Buffer
{
    uint8_t unknown000[0x1fe0];
    Entry unknown1fe0;
};

Buffer* NiMalloc(uint32_t size);
void* BSSmallBlockAllocatorUtil_Pool_AddPageExternal(void* object, void* buffer);
int BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(void* object, void* target);

int BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalAlloc(Object* object, Object* source)
{
    Entry* target;
    if (source->unknown010 != 0)
    {
        target = source->unknown008;
        if (target == nullptr || target->unknown01a == 0)
            target = source->unknown000;
    }
    else
    {
        Buffer* buffer = NiMalloc(0x2000);
        target = &buffer->unknown1fe0;
        BSSmallBlockAllocatorUtil_Pool_AddPageExternal(source, target);
    }
    if (target)
        return BSSmallBlockAllocatorUtil_Pool_AllocateFromPage(source, target);
    return 0;
}
}   // namespace f4m_141bd86b0

// @f4 0x141bd8710
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<`anonymous namespace'::BSPointerAllocatorPageAllocatorSingleThread>::ExternalDealloc   bssmallblockallocator.h:165
namespace f4m_141bd8720 {
namespace BSSmallBlockAllocatorUtil
{
struct BlockPage;

struct Pool
{
    BlockPage* pPageList;
    BlockPage* pCurrAlloc;
    unsigned int TotalFreeBlocks;
    unsigned int TotalAllocatedBlocks;
    unsigned int TotalBytes;
    unsigned int ElementSize;
};
}

namespace BSSmallBlockAllocatorUtil
{
struct BlockPage
{
    BlockPage* pNext;
    BlockPage* pPrev;
};
}

extern "C" char* BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage, void* apPtr);
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(BSSmallBlockAllocatorUtil::Pool* apPool, BSSmallBlockAllocatorUtil::BlockPage* apPage);
extern "C" void NiFree_f(void* apPtr);

namespace BSSmallBlockAllocatorUtil
{
namespace
{
struct BSPointerAllocatorPageAllocatorSingleThread
{
};
}

template <class T>
struct ExternalAllocHelper
{
    bool ExternalDealloc(void* apPtr, Pool& arPool);
};

// src: PC_PDB_2019 0x141bd8720
bool ExternalAllocHelper<BSPointerAllocatorPageAllocatorSingleThread>::ExternalDealloc(void* apPtr, Pool& arPool)
{
    BlockPage* pFirst = arPool.pPageList;
    bool result = false;
    if (pFirst != 0)
    {
        BlockPage* pPage = pFirst;
        do
        {
            char* pStart = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(pPage);
            if ((uint8_t*)apPtr >= (uint8_t*)pStart && (uint8_t*)apPtr < (uint8_t*)pStart + 0x2000)
            {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(&arPool, pPage, apPtr))
                {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(&arPool, pPage);
                    NiFree_f(BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(pPage));
                }
                result = true;
                break;
            }
            pPage = pPage->pPrev;
        } while (pPage != pFirst);
    }
    return result;
}
}
}   // namespace f4m_141bd8720

// @f4 0x142af0230
// `anonymous namespace'::`dynamic initializer for 'sBSPointerAllocatorSingleThreadInstance''   nitpointerallocatorsinglethread.cpp:31
namespace f4m_142af0240 {
// src: a compiler-generated static initializer in src/f4staging/f4blk_142af0000_o2.cpp
extern "C" {
    extern char DAT_145c0a5e0[32];
    extern int  DAT_145c0a5fc;
    extern __m128i DAT_145c0a600;
    extern __m128i DAT_145c0a610;
    void* BSSmallBlockAllocatorUtil_Pool_ctor(void* p);
    void  atexit_f(void* p);
    void  destroy_sBSPointerAllocatorSingleThreadInstance();
}
void init_sBSPointerAllocatorSingleThreadInstance()
{
    BSSmallBlockAllocatorUtil_Pool_ctor(DAT_145c0a5e0);
    DAT_145c0a5fc = 0x18;
    DAT_145c0a600 = _mm_setzero_si128();
    DAT_145c0a610 = _mm_set_epi64x(0, 0);
    atexit_f((void*)&destroy_sBSPointerAllocatorSingleThreadInstance);
}
}   // namespace f4m_142af0240

// @f4 0x142bfe110
// `anonymous namespace'::`dynamic atexit destructor for 'sBSPointerAllocatorSingleThreadInstance''
namespace f4m_142bfe120 {
extern "C" void* DAT_145c0a5e0;
extern "C" void* DAT_145c0a600;
extern "C" void BSSmallBlockAllocatorUtil_Pool_RemovePage(void* a, void* b);
extern "C" void NiFree_f(void* p);
extern "C" void BSSmallBlockAllocatorUtil_Pool_dtor(void* p);

extern "C" void destroy_sBSPointerAllocatorSingleThreadInstance()
{
    void* node = DAT_145c0a5e0;
    if (node != nullptr) {
        do {
            BSSmallBlockAllocatorUtil_Pool_RemovePage(&DAT_145c0a5e0, node);
            node = DAT_145c0a5e0;
        } while (node != nullptr);
    }
    if (DAT_145c0a600 != nullptr) {
        NiFree_f(DAT_145c0a600);
    }
    BSSmallBlockAllocatorUtil_Pool_dtor(&DAT_145c0a5e0);
}
}   // namespace f4m_142bfe120
