#include "f4_common.h"
#include <windows.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "hkAabb16.h"

// @f4 0x14151ed40
// hknpAllHitsCollector::sortHits   hknpallhitscollector.cpp:23
namespace f4m_14151ed50 {
struct hknpCollisionResult;

namespace hkAlgorithm
{
    template <class T>
    class less { };

    template <class T, class Compare>
    extern void quickSortRecursive(T* data, int first, int last, Compare compare);

    template <class T>
    inline void sort(T* data, int count, less<T> cmp = less<T>())
    {
        if (count > 1)
            quickSortRecursive<T, less<T> >(data, 0, count - 1, cmp);
    }
}

struct CollisionList
{
    char pad[0x20];
    hknpCollisionResult* results;
    int32_t count;
};

void hknpAllHitsCollector_sortHits(CollisionList* list)
{
    hkAlgorithm::sort<hknpCollisionResult>(list->results, list->count);
}
}   // namespace f4m_14151ed50

// @f4 0x14151ed70
// hknpAllHitsCollector::addHit   hknpallhitscollector.cpp:17
namespace f4m_14151ed80 {
class Object_141516280;

struct Object_14151ed80
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray_14151ed80
{
    Object_14151ed80* data;
    int32_t size;
    uint32_t capacityBits;
};

struct Owner_14151ed80
{
    uint8_t unk00[0x20];
    EntryArray_14151ed80 array;
};

extern Object_141516280 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hknpAllHitsCollector_addHit(Owner_14151ed80* owner, const Object_14151ed80* entry)
{
    EntryArray_14151ed80* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    Object_14151ed80* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14151ed80

// @f4 0x14151ee70
// hkAlgorithm::quickSort<hknpCollisionResult,hkAlgorithm::less<hknpCollisionResult> >   hksort.inl:143
namespace f4m_14151ee80 {
struct hknpCollisionResult;

namespace hkAlgorithm {

template <class T>
class less {
};

template <class T, class Compare>
void quickSortRecursive(T* elements, int first, int last, Compare compare);

}

void hkAlgorithm_quickSort(hknpCollisionResult* elements, int count, hkAlgorithm::less<hknpCollisionResult> compare)
{
    if (count <= 1)
        return;

    hkAlgorithm::quickSortRecursive<hknpCollisionResult, hkAlgorithm::less<hknpCollisionResult> >(elements, 0, count - 1, compare);
}
}   // namespace f4m_14151ee80

// @f4 0x14151f1b0
// hkArrayBase<hknpCollisionResult>::_pushBack   hkarray.inl:274
namespace f4m_14151f1c0 {
struct Object_14151f1c0
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray_14151f1c0
{
    Object_14151f1c0* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_pushBack(EntryArray_14151f1c0* array, void* lock, const Object_14151f1c0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x60);

    Object_14151f1c0* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14151f1c0

// @f4 0x14151f240
// hkArray<hknpCollisionResult,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_14151f250 {
class Object_141516280;

struct Object_14151f250
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
    __m128 unk40;
    __m128 unk50;
};

struct EntryArray_14151f250
{
    Object_14151f250* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141516280 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArray_pushBack(EntryArray_14151f250* array, const Object_14151f250* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x60);

    Object_14151f250* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace f4m_14151f250
