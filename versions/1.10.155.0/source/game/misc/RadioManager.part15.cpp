#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "MemoryManager.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSPathingLocation.h"
#include "Setting.h"
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "BSReadWriteLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include <stdlib.h>

// @f4 0x140ccce30
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1098
namespace f4m_140ccce40 {
// BSTScatterTableBase_SetAtIfNotPresentImpl: inserts a_value under the 32-bit key *a_key, growing the table while the insert
// reports no room. Returns whether a new entry was created.

struct HashCode
{
    uint32_t value;
};

void BSCRC32_GenerateCRC(HashCode* a_out, uint32_t a_key, int a_unk);

struct UIntKeyMap
{
    bool BSTScatterTableBase_SetAtIfNotPresentImpl(uint32_t* a_key, void* a_value, void* a_extra);
    int BSTScatterTableKernel_SetAtIfNotPresent(void* a_entries, uint32_t a_hash, uint32_t* a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_2();

    unsigned char pad00[0x20];
    void* entries;
};

bool UIntKeyMap::BSTScatterTableBase_SetAtIfNotPresentImpl(uint32_t* a_key, void* a_value, void* a_extra)
{
    HashCode hash;
    BSCRC32_GenerateCRC(&hash, *a_key, 0);
    uint32_t hashValue = hash.value;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent(entries, hashValue, a_key, a_value, a_extra)) == 0) {
        BSTScatterTableBase_Rehash_2();
    }
    return result == 1;
}
}   // namespace f4m_140ccce40

// @f4 0x140cccf60
// BSTScatterTableBase<BSTScatterTableTraits<float,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,int,BSTScatterTableD   bstscattertable.h:1058
namespace f4m_140cccf70 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_4(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_4(object);
}
}   // namespace f4m_140cccf70

// @f4 0x140cccff0
// BSTScatterTableBase<BSTScatterTableTraits<float,float,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<float>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<float,float,BSTSetKeyValuePolicy> >   bstscattertable.h:1058
namespace f4m_140ccd000 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_2(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_2(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_2(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_2(object);
}
}   // namespace f4m_140ccd000
