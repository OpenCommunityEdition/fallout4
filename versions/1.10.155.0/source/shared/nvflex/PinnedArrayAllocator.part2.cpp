#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include <intrin.h>
#include <new>
#include <atomic>

// @f4 0x14026ad30
// NVFlex::PinnedArrayAllocator::Allocate   pinnedarrayallocator.cpp:25
namespace f4m_14026ad40 {
// The game's allocator (import thunk).  src: shared symbol map
extern "C" void* flexAlloc(int aSize);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    int m_i8;    // 0x08
};

// Allocates the element buffer and records its stride.
// src: reasoned name
bool NVFlex_PinnedArrayAllocator_Allocate(Self* self, int a2, int a3)
{
    self->m_p0 = flexAlloc(a2 * a3);
    if (self->m_p0 != NULL)
    {
        self->m_i8 = a2;
        return true;
    }
    return false;
}
}   // namespace f4m_14026ad40

// @f4 0x14026ad80
// NVFlex::PinnedArrayAllocator::Reallocate   pinnedarrayallocator.cpp:44
namespace f4m_14026ad90 {
extern "C" void* flexAlloc(unsigned int size);
extern "C" void flexFree(void* ptr);
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* dest, size_t destSize, const void* src, size_t count);

namespace NVFlex
{

class PinnedArrayAllocator
{
public:
    bool Allocate(unsigned int aNewSize, unsigned int aElemSize)
    {
        bool success = false;
        pBuffer = flexAlloc(aNewSize * aElemSize);
        if (pBuffer != 0)
        {
            uiAllocSize = aNewSize;
            success = true;
        }
        return success;
    }

    bool Reallocate(
        unsigned int aMinNewSizeInItems,
        unsigned int aFrontCopyCount,
        unsigned int aShiftCount,
        unsigned int aBackCopyCount,
        unsigned int aElemSize);

    void* pBuffer;
    unsigned int uiAllocSize;
};

}

// src: PC_PDB_2019 0x14026ad90
bool NVFlex::PinnedArrayAllocator::Reallocate(
    unsigned int aMinNewSizeInItems,
    unsigned int aFrontCopyCount,
    unsigned int aShiftCount,
    unsigned int aBackCopyCount,
    unsigned int aElemSize)
{
    unsigned int newSize = aMinNewSizeInItems;
    unsigned int doubled = uiAllocSize * 2;
    if (doubled > aMinNewSizeInItems)
    {
        newSize = doubled;
    }

    bool success;
    if (pBuffer == 0)
    {
        success = Allocate(newSize, aElemSize);
    }
    else
    {
        void* newBuffer = flexAlloc(newSize * aElemSize);
        success = (newBuffer != 0);
        if (success)
        {
            if (aFrontCopyCount != 0)
            {
                unsigned int frontBytes = aFrontCopyCount * aElemSize;
                memmove_s(newBuffer, frontBytes, pBuffer, frontBytes);
            }
            if (aBackCopyCount != 0)
            {
                unsigned int backBytes = aBackCopyCount * aElemSize;
                unsigned int dstOffset = (aFrontCopyCount + aShiftCount) * aElemSize;
                unsigned int srcOffset = aFrontCopyCount * aElemSize;
                memmove_s(
                    static_cast<uint8_t*>(newBuffer) + dstOffset,
                    backBytes,
                    static_cast<uint8_t*>(pBuffer) + srcOffset,
                    backBytes);
            }
            flexFree(pBuffer);
            pBuffer = newBuffer;
            uiAllocSize = newSize;
        }
    }
    return success;
}
}   // namespace f4m_14026ad90

// @f4 0x14026ae80
// NVFlex::PinnedArrayAllocator::Deallocate   pinnedarrayallocator.cpp:105
namespace f4m_14026ae90 {
uint64_t flexFree_f(uint64_t);

uint32_t NVFlex_PinnedArrayAllocator_Deallocate(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        flexFree_f(value1);
        *reinterpret_cast<uint64_t*>(arg1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
        return 0;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0;
    return 0;
}
}   // namespace f4m_14026ae90

// @f4 0x14026aed0
// <lambda_95e107409e1089401aac6156b4104c5e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14026aee0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_95e10740_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026aee0

// @f4 0x14026af50
// <lambda_4cd9fae435acaff26b7f44bdd08fb44d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14026af60 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4cd9fae4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14026af60

// @f4 0x14026afe0
// <lambda_d1671a3f4478efee66af45461739ce01>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14026aff0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1671a3f_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026aff0

// @f4 0x14026b030
// <lambda_d1671a3f4478efee66af45461739ce01>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14026b040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_d1671a3f(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14026b040

// @f4 0x14026b0b0
// <lambda_3ee16899658884d788b3f48200e92e22>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14026b0c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_3ee16899_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14026b0c0

// @f4 0x14026b0d0
// <lambda_3ee16899658884d788b3f48200e92e22>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14026b0e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3ee16899(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14026b0e0

// @f4 0x1429bdcc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bdcd0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bdcd0

// @f4 0x1429bdcd0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bdce0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bdce0

// @f4 0x1429bdce0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bdcf0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bdcf0

// @f4 0x142b61060
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61070 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b61070

// @f4 0x142b61070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61080
