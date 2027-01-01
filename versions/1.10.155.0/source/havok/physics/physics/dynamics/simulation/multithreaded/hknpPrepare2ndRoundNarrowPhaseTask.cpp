#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418fc900
// hknpPrepare2ndRoundNarrowPhaseTask::hknpPrepare2ndRoundNarrowPhaseTask   hknpprepare2ndroundnarrowphasetask.cpp:30
namespace f4m_1418fc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0xc];
    int m3c; // +0x3c
    void* m40; // +0x40
    uint8_t pad48[0x8];
    void* m50; // +0x50
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142dd4758[];

Object* hknpPrepare2ndRoundNarrowPhaseTask_ctor(Object* apArg1, void* apArg2, void* apArg3, void* apArg4, void* apArg5)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dd4758;
    apArg1->m18 = apArg3;
    apArg1->m28 = 0;
    (&apArg1->m20)[0] = apArg4;
    apArg1->m3c = 0;
    apArg1->m40 = 0;
    apArg1->m58 = 1;
    apArg1->m50 = apArg5;
    return apArg1;
}
}   // namespace f4m_1418fc910

// @f4 0x1418fc950
// hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks   hknpprepare2ndroundnarrowphasetask.cpp:36
namespace f4m_1418fc960 {
// src: PC_PDB_2019 0x1418fc960
class hknpNarrowPhaseTask;
class hknpPrepare2ndRoundNarrowPhaseTask {
public:
    void setOutputTasks(class hknpNarrowPhaseTask *, class hknpNarrowPhaseTask *);
};

void hknpPrepare2ndRoundNarrowPhaseTask::setOutputTasks(class hknpNarrowPhaseTask * arg0, class hknpNarrowPhaseTask *)
{
    *reinterpret_cast<class hknpNarrowPhaseTask **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x28) = arg0;
}
}   // namespace f4m_1418fc960

// @f4 0x1418fd0f0
// hknpPrepare2ndRoundNarrowPhaseTask::getName   hknpprepare2ndroundnarrowphasetask.cpp:42
namespace f4m_1418fd100 {
void hkStringBuf_op_assign(void*, const char*);

void hknpPrepare2ndRoundNarrowPhaseTask_getName(void* apArg1, void* apArg2)
{
    hkStringBuf_op_assign(apArg2, "Prepare Narrow Phase 2");
}
}   // namespace f4m_1418fd100

// @f4 0x1418fd100
// hkArrayUtil::construct<hknpNarrowPhaseTask::NewPairSubTask>   hkarrayutil.inl:15
namespace f4m_1418fd110 {
struct Inner_1418fd110
{
    uint32_t unk00;       
    uint32_t unk04;       
    uint32_t unk08;       
    uint32_t unk0c;       
    uint32_t unk10;       
    uint8_t unk14;        
    uint32_t unk18;       
    uint32_t unk1c;       
    uint32_t unk20;       
    uint32_t unk24;       
    uint32_t unk28;       
    uint32_t unk2c;       
    uint32_t unk30;       
    uint32_t unk34;       
    uint32_t unk38;       
    uint32_t unk3c;       
    uint32_t unk40;       
    uint32_t unk44;       
    uint32_t unk48;       
    uint32_t unk4c;       
    uint32_t unk50;       
    uint32_t unk54;       
    uint32_t unk58;       
    uint32_t unk5c;       
    uint32_t unk60;       
};

struct Object_1418fd110
{
    uint32_t unk00;              
    uint32_t unk04;              
    uint32_t unk08;              
    uint32_t unk0c;              
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t unk18;              
    Inner_1418fd110 inner;       
};

void hkArrayUtil_construct(Object_1418fd110* entries, int count)
{
    int64_t remaining = count;
    if (count <= 0)
        return;

    Object_1418fd110* entry = entries;
    do {
        if (entry) {
            entry->unk0c = 0;
            entry->inner.unk00 = 0;
            *(uint64_t*)&entry->inner.unk04 = 0;
            entry->inner.unk14 = 0;
            entry->inner.unk30 = 0;
            entry->inner.unk34 = 0;
            entry->inner.unk38 = 0;
            entry->inner.unk50 = 0;
            *(uint64_t*)&entry->inner.unk54 = 0;
        }
        ++entry;
    } while (--remaining != 0);
}
}   // namespace f4m_1418fd110

// @f4 0x1418fd140
// hknpNarrowPhaseTask::NewPairSubTask::NewPairSubTask
namespace f4m_1418fd150 {
// src: PC_PDB_2019 0x1418fd150 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hknpCollisionCacheRange
{
    hknpCollisionCacheRange() : unk0C(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
};

struct hknpCsContactJacRange
{
    hknpCsContactJacRange() : unk0C(0), unk10(0), unk20(0), unk3C(0), unk40(0), unk44(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
    uint8_t unk20;   // 20
    uint8_t pad21[0x1b];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    uint8_t pad48[0x8];
};

struct hkBlockStreamBase_LinkedRange
{
    hkBlockStreamBase_LinkedRange() : unk0C(0), unk10(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint64_t unk10;   // 10
    uint8_t pad18[0x8];
};

namespace hknpNarrowPhaseTask {
class NewPairSubTask
{
public:
    NewPairSubTask();

    hknpCollisionCacheRange m_cacheRange;   // 00 hknpCollisionCacheRange
    hknpCsContactJacRange m_jacobianRange;   // 10 hknpCsContactJacRange
    hkBlockStreamBase_LinkedRange m_commandRange;   // 60 hkBlockStreamBase::LinkedRange
};
}


hknpNarrowPhaseTask::NewPairSubTask::NewPairSubTask()
    : m_cacheRange(), m_jacobianRange(), m_commandRange()
{
}
}   // namespace f4m_1418fd150

// @f4 0x1418fd170
// hknpPrepare2ndRoundNarrowPhaseTask::~hknpPrepare2ndRoundNarrowPhaseTask
namespace f4m_1418fd180 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c4a7c0[];

void* hknpPrepare2ndRoundNarrowPhaseTask_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_1418fd180

// @f4 0x1418fd180
// hknpPrepare2ndRoundNarrowPhaseTask::operator delete   hknpprepare2ndroundnarrowphasetask.h:26
namespace f4m_1418fd190 {
// src: PC_PDB_2019 0x1418fd190

// The thread's memory allocator: the free entry is the third virtual function of the interface.
class HkMemoryAllocator
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Free(void* pData, int numBytes);
};

// The thread-local memory state; the thread's allocator sits at offset 0x58.
struct HkThreadMemory
{
    uint8_t m_reserved[0x58];
    HkMemoryAllocator* m_allocator;
};

// The size of a heap block is kept in a 16-bit field at offset 0xa.
struct HkAllocatedBlock
{
    uint8_t m_prefix[0xa];
    uint16_t m_size;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hknpPrepare2ndRoundNarrowPhaseTask
{
public:
    static void operator delete(void* p, size_t nbytes);
};

// src: PC_PDB_2019 0x1418fd190
void hknpPrepare2ndRoundNarrowPhaseTask::operator delete(void* p, size_t nbytes)
{
    size_t size = nbytes;
    uint16_t storedSize = static_cast<HkAllocatedBlock*>(p)->m_size;
    if (storedSize != 0xffff)
        size = storedSize;

    HkThreadMemory* pThreadMemory = static_cast<HkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    pThreadMemory->m_allocator->Free(p, static_cast<int>(size));
}
}   // namespace f4m_1418fd190

// @f4 0x1418fd1d0
// hknpPrepare2ndRoundNarrowPhaseTask::`scalar deleting destructor'
namespace f4m_1418fd1e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1418fd1e0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1418fd1e0

// @f4 0x1418fd230
// hkArrayBase<hknpNarrowPhaseTask::NewPairSubTask>::_reserve   hkarray.inl:76
namespace f4m_1418fd240 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418fd240
{
    uint32_t value;
};

struct HashTable_1418fd240
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418fd240* hkArrayBase_reserve(HashTable_1418fd240* table, HashSlot_1418fd240* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 0x80);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418fd240

// @f4 0x1418fd280
// hkArrayBase<hknpCollisionCacheRange>::_reserve   hkarray.inl:76
namespace f4m_1418fd290 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418fd290 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418fd290
template <>
hkResult hkArrayBase<Elem_1418fd290>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418fd290)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd290

// @f4 0x1418fd370
// hkArray<hknpNarrowPhaseTask::NewPairSubTask,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1418fd380 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418fd380 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418fd380 {
    uint8_t unk00[128];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd380
template <>
hkResult hkArray<Elem_1418fd380, Alloc_1418fd380>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418fd380::get(), this, newCap, static_cast<int>(sizeof(Elem_1418fd380)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd380

// @f4 0x1418fd3d0
// hkArray<hknpCollisionCacheRange,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1418fd3e0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418fd3e0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418fd3e0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1418fd3e0
template <>
hkResult hkArray<Elem_1418fd3e0, Alloc_1418fd3e0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418fd3e0::get(), this, newCap, static_cast<int>(sizeof(Elem_1418fd3e0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1418fd3e0
