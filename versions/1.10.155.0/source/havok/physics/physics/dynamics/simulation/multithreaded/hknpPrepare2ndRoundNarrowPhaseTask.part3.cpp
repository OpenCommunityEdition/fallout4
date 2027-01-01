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
