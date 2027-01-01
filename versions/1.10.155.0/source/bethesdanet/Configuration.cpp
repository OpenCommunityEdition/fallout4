#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <algorithm>
#include <string.h>
#include <cstring>
#include <atomic>
#include <vector>
#include <stdint.h>
#include <assert.h>

// @f4 0x1425e7670
// ??$Delete@VConfiguration@bnet@@@Memory@_impl@bnet@@SAXPEAVConfiguration@2@@Z
namespace f4m_1425e7680 {
struct Object;
void bnet_Configuration_dtor(Object* object);

// The library's replaceable free routine.
extern void (*DAT_1465a34c0)(void* block);

// Destroys the object and frees its memory; a null pointer is ignored.
void impl_Memory_Delete(Object* object)
{
    if (object) {
        bnet_Configuration_dtor(object);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1425e7680

// @f4 0x1425e76a0
// ??$New@VConfiguration@bnet@@@Memory@_impl@bnet@@SAPEAVConfiguration@2@XZ
namespace f4m_1425e76b0 {
// The allocation hook installed by the online services library.
typedef void* (*AllocateFunction)(size_t size);
extern AllocateFunction impl_Memory_s_allocator;

namespace bnet_Configuration_ctor {
    class ServiceState {
    public:
        ServiceState();

        uint8_t data[0xd520];
    };
}

bnet_Configuration_ctor::ServiceState* impl_Memory_New()
{
    return new (impl_Memory_s_allocator(sizeof(bnet_Configuration_ctor::ServiceState))) bnet_Configuration_ctor::ServiceState;
}
}   // namespace f4m_1425e76b0

// @f4 0x1425e76e0
// ??$New@VSharedMutex@_impl@bnet@@@Memory@_impl@bnet@@SAPEAVSharedMutex@12@XZ
namespace f4m_1425e76f0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void impl_Mutex_ctor(void*);
extern void impl_Mutex_dtor(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){impl_Mutex_ctor(this);} ~MutexStorage(){impl_Mutex_dtor(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* impl_Memory_New_2() { return ::new(impl_Memory_s_allocator(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace f4m_1425e76f0

// @f4 0x1425e77a0
// ??$PlacementNew@VConfigurationEntryBoolean@bnet@@AEAPEBDAEA_NQEAV?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@2@@Memory@_impl@bnet@@SAPEAVConfigurationEntryBoolean@2@PEAXAEAPEBDAEA_N$$
namespace f4m_1425e77b0 {
struct EntryRoot;
void impl_OneToManyObservable_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryBoolean
extern void* DAT_14304b758[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { impl_OneToManyObservable_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryBoolean
struct BooleanHead : ConfigurationEntry {
    BooleanHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b758;
    }
};

// src: RTTI ConfigurationEntryBoolean
struct ConfigurationEntryBoolean : BooleanHead {
    bool value;
    ConfigurationEntryBoolean(void* name, bool value, void* section)
        : BooleanHead(name, section), value(value)
    {
    }
};

// Constructs a boolean entry in place.  src: reasoned name
ConfigurationEntryBoolean* impl_Memory_PlacementNew(void* memory, void* const& name, const bool& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryBoolean(name, value, section);
}
}   // namespace f4m_1425e77b0

// @f4 0x1425e7820
// ??$PlacementNew@VConfigurationEntryFloat@bnet@@AEAPEBDAEAMQEAV?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@2@@Memory@_impl@bnet@@SAPEAVConfigurationEntryFloat@2@PEAXAEAPEBDAEAM$$QEBQEAV?$
namespace f4m_1425e7830 {
extern void impl_OneToManyObservable_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){impl_OneToManyObservable_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryFloat:public ConfigurationEntry { public: float value; ConfigurationEntryFloat(const char* n,float v,IDynamicVariableDeleter* d):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryFloat(){} };
}
bnet::ConfigurationEntryFloat* impl_Memory_PlacementNew_2(bnet::ConfigurationEntryFloat* storage,const char* const& name,const float& value,bnet::IDynamicVariableDeleter* const& deleter) { return new(storage) bnet::ConfigurationEntryFloat(name,value,deleter); }
}   // namespace f4m_1425e7830

// @f4 0x1425e78a0
// ??$PlacementNew@VConfigurationEntryInteger@bnet@@AEAPEBDAEAHQEAV?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@2@@Memory@_impl@bnet@@SAPEAVConfigurationEntryInteger@2@PEAXAEAPEBDAEAH$$QEB
namespace f4m_1425e78b0 {
struct EntryRoot;
void impl_OneToManyObservable_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryInteger
extern void* DAT_14304b7b8[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { impl_OneToManyObservable_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryInteger
struct IntegerHead : ConfigurationEntry {
    IntegerHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b7b8;
    }
};

// src: RTTI ConfigurationEntryInteger
struct ConfigurationEntryInteger : IntegerHead {
    int32_t value;
    ConfigurationEntryInteger(void* name, int32_t value, void* section)
        : IntegerHead(name, section), value(value)
    {
    }
};

// Constructs an integer entry in place.  src: reasoned name
ConfigurationEntryInteger* impl_Memory_PlacementNew_3(void* memory, void* const& name, const int32_t& value,
                                         void* const& section)
{
    return new (memory) ConfigurationEntryInteger(name, value, section);
}
}   // namespace f4m_1425e78b0

// @f4 0x1425e7920
// ??$PlacementNew@VConfigurationEntryLong@bnet@@AEAPEBDAEA_JQEAV?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@2@@Memory@_impl@bnet@@SAPEAVConfigurationEntryLong@2@PEAXAEAPEBDAEA_J$$QEBQEAV?$
namespace f4m_1425e7930 {
struct EntryRoot;
void impl_OneToManyObservable_ctor(EntryRoot* root);

// src: RTTI ConfigurationEntryLong
extern void* DAT_14304b878[];

// src: reasoned name
struct EntryRoot {
    void** vtable;
    char unknown008[0x78];
    EntryRoot() { impl_OneToManyObservable_ctor(this); }
};

// src: reasoned name
struct ConfigurationEntry : EntryRoot {
    void* name;
    void* section;
    ConfigurationEntry(void* name, void* section) : name(name), section(section) {}
};

// src: RTTI ConfigurationEntryLong
struct LongHead : ConfigurationEntry {
    LongHead(void* name, void* section) : ConfigurationEntry(name, section)
    {
        vtable = DAT_14304b878;
    }
};

// src: RTTI ConfigurationEntryLong
struct ConfigurationEntryLong : LongHead {
    int64_t value;
    ConfigurationEntryLong(void* name, int64_t value, void* section)
        : LongHead(name, section), value(value)
    {
    }
};

// Constructs a 64-bit integer entry in place.  src: reasoned name
ConfigurationEntryLong* impl_Memory_PlacementNew_4(void* memory, void* const& name, const int64_t& value,
                                      void* const& section)
{
    return new (memory) ConfigurationEntryLong(name, value, section);
}
}   // namespace f4m_1425e7930

// @f4 0x1425e79a0
// ??$PlacementNew@VConfigurationEntryString@bnet@@AEAPEBDAEAPEBDQEAV?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@2@@Memory@_impl@bnet@@SAPEAVConfigurationEntryString@2@PEAXAEAPEBD1$$QEB
namespace f4m_1425e79b0 {
namespace bnet {
class IDynamicVariableDeleter;
class ConfigurationEntryString { public: ConfigurationEntryString(char*, const char*, IDynamicVariableDeleter*); };
}
bnet::ConfigurationEntryString* impl_Memory_PlacementNew_5(bnet::ConfigurationEntryString* storage, char* const& name, const char* const& value, bnet::IDynamicVariableDeleter* const& deleter) {
 return new(storage) bnet::ConfigurationEntryString(name,value,deleter);
}
}   // namespace f4m_1425e79b0

// @f4 0x1425e79e0
// ??$_Adjust_heap@PEAPEAVConfigurationEntry@bnet@@_JPEAV12@P6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@_J1$$QEAPEAV12@P6A_NPEAV12@3@Z@Z
namespace f4m_1425e79f0 {
typedef bool (*HeapCompare)(void* left, void* right);

// std::_Adjust_heap<bnet::ConfigurationEntry**>  // src: PDB 1.10.155
void std_Adjust_heap(void** heap, int64_t hole, int64_t count, void** value, HeapCompare compare)
{
    int64_t top = hole;
    int64_t child = hole * 2 + 2;
    int64_t parent;

    while (child < count) {
        if (compare(heap[child], heap[child - 1]))
            child--;
        heap[hole] = heap[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count) {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }

    parent = (hole - 1) / 2;
    while (top < hole && compare(heap[parent], *value)) {
        heap[hole] = heap[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    heap[hole] = *value;
}
}   // namespace f4m_1425e79f0

// @f4 0x1425e7e50
// ??$_Med3@PEAPEAVConfigurationEntry@bnet@@P6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@00P6A_NPEAV12@1@Z@Z
namespace f4m_1425e7e60 {
struct Item_1425e7e60;

typedef bool (*Less_1425e7e60)(Item_1425e7e60* left, Item_1425e7e60* right);

inline void Swap_1425e7e60(Item_1425e7e60*& left, Item_1425e7e60*& right)
{
    Item_1425e7e60* temp = left;
    left = right;
    right = temp;
}

// Sorts three items in place with the given ordering.
void std_Med3(Item_1425e7e60** first, Item_1425e7e60** second, Item_1425e7e60** third, Less_1425e7e60 less)
{
    if (less(*second, *first))
    {
        Swap_1425e7e60(*second, *first);
    }
    if (less(*third, *second))
    {
        Swap_1425e7e60(*third, *second);
        if (less(*second, *first))
        {
            Swap_1425e7e60(*second, *first);
        }
    }
}
}   // namespace f4m_1425e7e60

// @f4 0x1425e7fc0
// ??$_Move_backward@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@00@Z
namespace f4m_1425e7fd0 {
// Copies [first, last) of 8-byte elements so the range ends at dest (overlap-safe); returns the new start.
uint64_t* std_Move_backward(uint64_t* first, uint64_t* last, uint64_t* dest)
{
    ptrdiff_t count = last - first;
    memmove(dest - count, first, count * sizeof(*first));
    return dest - count;
}
}   // namespace f4m_1425e7fd0

// @f4 0x1425e7ff0
// ??$_Move_backward@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@00U_Scalar_ptr_iterator_tag@0@@Z
namespace f4m_1425e8000 {
uint64_t* std_Move_backward_2(uint64_t* sourceBegin, uint64_t* sourceEnd, uint64_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    uint64_t* target = destination - count;
    memmove(target, sourceBegin, count * sizeof(uint64_t));
    return target;
}
}   // namespace f4m_1425e8000

// @f4 0x1425e8050
// ??$_Pop_heap_0@PEAPEAVConfigurationEntry@bnet@@PEAV12@P6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@0P6A_NPEAV12@1@Z0@Z
namespace f4m_1425e8060 {
typedef bool (*SiftCompare_1425e8060)(void* lhs, void* rhs);

void std_Pop_heap_0(void** first, void** last, SiftCompare_1425e8060 compare)
{
    void* pivot = last[-1];
    int64_t count = (int64_t)((char*)last - (char*)first - 8) >> 3;
    int64_t child = 2;
    int64_t hole = 0;

    last[-1] = first[0];

    while (child < count)
    {
        if (compare(first[child], first[child - 1]))
            --child;
        first[hole] = first[child];
        hole = child;
        child = child * 2 + 2;
    }

    if (child == count)
    {
        first[hole] = first[count - 1];
        hole = count - 1;
    }

    int64_t parent = (hole - 1) / 2;
    while (hole > 0 && compare(first[parent], pivot))
    {
        first[hole] = first[parent];
        hole = parent;
        parent = (parent - 1) / 2;
    }

    first[hole] = pivot;
}
}   // namespace f4m_1425e8060

// @f4 0x1425e8200
// ??$_Sort@PEAPEAVConfigurationEntry@bnet@@_JP6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@0_JP6A_NPEAV12@2@Z@Z
namespace f4m_1425e8210 {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

std::pair<ConfigurationEntry**, ConfigurationEntry**> std_Unguarded_partition(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void std_Insertion_sort1(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, ConfigurationEntry** ppValue);
void std_Sort_heap(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);
void MakeConfigurationHeap(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess, __int64* piDiff, ConfigurationEntry** ppValue);

void std_Sort(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, __int64 iIdeal, ConfigurationLess pfnLess)
{
    __int64 iCount;
    for (; 32 < (iCount = ppLast - ppFirst) && 0 < iIdeal;) {
        std::pair<ConfigurationEntry**, ConfigurationEntry**> kMid = std_Unguarded_partition(ppFirst, ppLast, pfnLess);
        iIdeal /= 2;
        iIdeal += iIdeal / 2;
        if (kMid.first - ppFirst < ppLast - kMid.second) {
            std_Sort(ppFirst, kMid.first, iIdeal, pfnLess);
            ppFirst = kMid.second;
        } else {
            std_Sort(kMid.second, ppLast, iIdeal, pfnLess);
            ppLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < ppLast - ppFirst)
            MakeConfigurationHeap(ppFirst, ppLast, pfnLess, 0, 0);
        std_Sort_heap(ppFirst, ppLast, pfnLess);
    } else if (1 < iCount) {
        std_Insertion_sort1(ppFirst, ppLast, pfnLess, 0);
    }
}
}   // namespace f4m_1425e8210

// @f4 0x1425e8340
// ??$_Sort_heap@PEAPEAVConfigurationEntry@bnet@@P6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@0P6A_NPEAV12@1@Z@Z
namespace f4m_1425e8350 {
struct SortItem;

typedef bool (*ItemLess)(SortItem* left, SortItem* right);

void std_Pop_heap_0(SortItem** first, SortItem** last, ItemLess less, SortItem** valueType);

// std::_Sort_heap: repeatedly pops the largest item to the end of the shrinking heap.
void std_Sort_heap(SortItem** first, SortItem** last, ItemLess less)
{
    for (; 1 < last - first; --last)
        std_Pop_heap_0(first, last, less, 0);
}
}   // namespace f4m_1425e8350

// @f4 0x1425e83b0
// ??$_Umove@PEAPEAVConfigurationEntry@bnet@@@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@IEAAPEAPEAVConfigurationEntry@bnet@@PEAPEAV23@00@Z
namespace f4m_1425e83c0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* std_Uninit_move(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425e83c0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425e83c0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return std_Uninit_move(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e83c0

// @f4 0x1425e83f0
// ??$_Unguarded_partition@PEAPEAVConfigurationEntry@bnet@@P6A_NPEAV12@0@Z@std@@YA?AU?$pair@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@@0@PEAPEAVConfigurationEntry@bnet@@0P6A_NPEAV23@1@Z@Z
namespace f4m_1425e8400 {
struct ConfigurationEntry;

typedef bool (*ConfigurationLess)(ConfigurationEntry*, ConfigurationEntry*);

void std_Median(ConfigurationEntry** ppFirst, ConfigurationEntry** ppMid, ConfigurationEntry** ppLast, ConfigurationLess pfnLess);

std::pair<ConfigurationEntry**, ConfigurationEntry**> std_Unguarded_partition(ConfigurationEntry** ppFirst, ConfigurationEntry** ppLast, ConfigurationLess pfnLess)
{
    ConfigurationEntry** ppMid = ppFirst + (ppLast - ppFirst) / 2;
    std_Median(ppFirst, ppMid, ppLast - 1, pfnLess);
    ConfigurationEntry** ppPfirst = ppMid;
    ConfigurationEntry** ppPlast = ppPfirst + 1;
    while (ppFirst < ppPfirst && !pfnLess(*(ppPfirst - 1), *ppPfirst) && !pfnLess(*ppPfirst, *(ppPfirst - 1)))
        --ppPfirst;
    while (ppPlast < ppLast && !pfnLess(*ppPlast, *ppPfirst) && !pfnLess(*ppPfirst, *ppPlast))
        ++ppPlast;
    ConfigurationEntry** ppGfirst = ppPlast;
    ConfigurationEntry** ppGlast = ppPfirst;
    for (;;) {
        for (; ppGfirst < ppLast; ++ppGfirst) {
            if (pfnLess(*ppPfirst, *ppGfirst))
                ;
            else if (pfnLess(*ppGfirst, *ppPfirst))
                break;
            else
                std::iter_swap(ppPlast++, ppGfirst);
        }
        for (; ppFirst < ppGlast; --ppGlast) {
            if (pfnLess(*(ppGlast - 1), *ppPfirst))
                ;
            else if (pfnLess(*ppPfirst, *(ppGlast - 1)))
                break;
            else
                std::iter_swap(--ppPfirst, ppGlast - 1);
        }
        if (ppGlast == ppFirst && ppGfirst == ppLast)
            return std::pair<ConfigurationEntry**, ConfigurationEntry**>(ppPfirst, ppPlast);
        if (ppGlast == ppFirst) {
            if (ppPlast != ppGfirst)
                std::iter_swap(ppPfirst, ppPlast);
            ++ppPlast;
            std::iter_swap(ppPfirst++, ppGfirst++);
        } else if (ppGfirst == ppLast) {
            if (--ppGlast != --ppPfirst)
                std::iter_swap(ppGlast, ppPfirst);
            std::iter_swap(ppPfirst, --ppPlast);
        } else {
            std::iter_swap(ppGfirst++, --ppGlast);
        }
    }
}
}   // namespace f4m_1425e8400

// @f4 0x1425e85e0
// ??$_Uninit_move@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@PEAV12@@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@00AEAU?$_Wrap_alloc@V?$StdAlloc
namespace f4m_1425e85f0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* std_Uninit_move(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_1425e85f0

// @f4 0x1425e8620
// ??$_Uninit_move@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@PEAV12@@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@00AEAU?$_Wrap_alloc@V?$StdAlloc
namespace f4m_1425e8630 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425e8630(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e8630

// @f4 0x1425e8640
// ??$_Uninitialized_move@PEAPEAVConfigurationEntry@bnet@@PEAPEAV12@U?$_Wrap_alloc@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@bnet@@@std@@@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@00AEAU
namespace f4m_1425e8650 {
struct NonscalarPtrIteratorTag {};

void* std_Uninit_move(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425e8650(void* first, void* last, void* dest, void* allocator)
{
    return std_Uninit_move(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425e8650

// @f4 0x1425e87f0
// ??$lower_bound@PEAPEAVConfigurationEntry@bnet@@PEBDP6A_NPEAV12@PEBD@Z@std@@YAPEAPEAVConfigurationEntry@bnet@@PEAPEAV12@0AEBQEBDP6A_NPEAV12@PEBD@Z@Z
namespace f4m_1425e8800 {
void std_Lower_bound(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void std_lower_bound(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	std_Lower_bound(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace f4m_1425e8800

// @f4 0x1425e8810
// ??$make_heap@PEAPEAVConfigurationEntry@bnet@@P6A_NPEAV12@0@Z@std@@YAXPEAPEAVConfigurationEntry@bnet@@0P6A_NPEAV12@1@Z@Z
namespace f4m_1425e8820 {
void std_Make_heap(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void std_make_heap(uint8_t* first, uint8_t* last, void* extra)
{
    int64_t count = (last - first) & ~7;
    if (count > 8)
        std_Make_heap(first, last, extra, 0, 0);
}
}   // namespace f4m_1425e8820

// @f4 0x1425e8890
// ??0?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@bnet@@QEAA@XZ
namespace f4m_1425e88a0 {
// src: PDB 1.10.155

extern "C" void* impl_Memory_Deallocate;
extern "C" void* impl_Memory_Allocate;

struct Allocator_1425e88a0 {
    uint8_t unk00[0x10];
    Allocator_1425e88a0() {}
};
Allocator_1425e88a0* bnet_Allocator_ctor(Allocator_1425e88a0* dst, void* a1, void* a2);
void bnet_Allocator_ctor_2(Allocator_1425e88a0* dst, const Allocator_1425e88a0* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e88a0 {
    virtual ~PoolBase_1425e88a0();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e88a0 {
public:
    virtual ~FixedPool();
    Allocator_1425e88a0 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e88a0& a)
    {
        bnet_Allocator_ctor_2(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e88a0 {
    virtual ~ConfigPoolBase_1425e88a0();
};
class ConfigurationEntryBoolean;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e88a0 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor(&Allocator_1425e88a0(), &impl_Memory_Allocate, &impl_Memory_Deallocate))
{
}
}   // namespace f4m_1425e88a0

// @f4 0x1425e8930
// ??0?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@bnet@@QEAA@XZ
namespace f4m_1425e8940 {
// src: PDB 1.10.155

extern "C" void* impl_Memory_Deallocate;
extern "C" void* impl_Memory_Allocate;

struct Allocator_1425e8940 {
    uint8_t unk00[0x10];
    Allocator_1425e8940() {}
};
Allocator_1425e8940* bnet_Allocator_ctor(Allocator_1425e8940* dst, void* a1, void* a2);
void bnet_Allocator_ctor_2(Allocator_1425e8940* dst, const Allocator_1425e8940* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8940 {
    virtual ~PoolBase_1425e8940();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8940 {
public:
    virtual ~FixedPool();
    Allocator_1425e8940 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8940& a)
    {
        bnet_Allocator_ctor_2(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8940 {
    virtual ~ConfigPoolBase_1425e8940();
};
class ConfigurationEntryFloat;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8940 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor(&Allocator_1425e8940(), &impl_Memory_Allocate, &impl_Memory_Deallocate))
{
}
}   // namespace f4m_1425e8940

// @f4 0x1425e89d0
// ??0?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@bnet@@QEAA@XZ
namespace f4m_1425e89e0 {
// src: PDB 1.10.155

extern "C" void* impl_Memory_Deallocate;
extern "C" void* impl_Memory_Allocate;

struct Allocator_1425e89e0 {
    uint8_t unk00[0x10];
    Allocator_1425e89e0() {}
};
Allocator_1425e89e0* bnet_Allocator_ctor(Allocator_1425e89e0* dst, void* a1, void* a2);
void bnet_Allocator_ctor_2(Allocator_1425e89e0* dst, const Allocator_1425e89e0* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e89e0 {
    virtual ~PoolBase_1425e89e0();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e89e0 {
public:
    virtual ~FixedPool();
    Allocator_1425e89e0 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e89e0& a)
    {
        bnet_Allocator_ctor_2(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e89e0 {
    virtual ~ConfigPoolBase_1425e89e0();
};
class ConfigurationEntryInteger;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e89e0 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor(&Allocator_1425e89e0(), &impl_Memory_Allocate, &impl_Memory_Deallocate))
{
}
}   // namespace f4m_1425e89e0

// @f4 0x1425e8a70
// ??0?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@bnet@@QEAA@XZ
namespace f4m_1425e8a80 {
// src: PDB 1.10.155

extern "C" void* impl_Memory_Deallocate;
extern "C" void* impl_Memory_Allocate;

struct Allocator_1425e8a80 {
    uint8_t unk00[0x10];
    Allocator_1425e8a80() {}
};
Allocator_1425e8a80* bnet_Allocator_ctor(Allocator_1425e8a80* dst, void* a1, void* a2);
void bnet_Allocator_ctor_2(Allocator_1425e8a80* dst, const Allocator_1425e8a80* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8a80 {
    virtual ~PoolBase_1425e8a80();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8a80 {
public:
    virtual ~FixedPool();
    Allocator_1425e8a80 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8a80& a)
    {
        bnet_Allocator_ctor_2(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8a80 {
    virtual ~ConfigPoolBase_1425e8a80();
};
class ConfigurationEntryLong;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8a80 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x98, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, long long>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor(&Allocator_1425e8a80(), &impl_Memory_Allocate, &impl_Memory_Deallocate))
{
}
}   // namespace f4m_1425e8a80

// @f4 0x1425e8b10
// ??0?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@bnet@@QEAA@XZ
namespace f4m_1425e8b20 {
// src: PDB 1.10.155

extern "C" void* impl_Memory_Deallocate;
extern "C" void* impl_Memory_Allocate;

struct Allocator_1425e8b20 {
    uint8_t unk00[0x10];
    Allocator_1425e8b20() {}
};
Allocator_1425e8b20* bnet_Allocator_ctor(Allocator_1425e8b20* dst, void* a1, void* a2);
void bnet_Allocator_ctor_2(Allocator_1425e8b20* dst, const Allocator_1425e8b20* src);

namespace bnet {
namespace _impl {
struct __declspec(novtable) PoolBase_1425e8b20 {
    virtual ~PoolBase_1425e8b20();
};
template <int ElemSz, int Count>
class FixedPool : public PoolBase_1425e8b20 {
public:
    virtual ~FixedPool();
    Allocator_1425e8b20 alloc;
    uint8_t storage[ElemSz * Count];
    void* freePtrs[Count];
    uint32_t usedCount;
    uint32_t freeCount;

    __forceinline FixedPool(const Allocator_1425e8b20& a)
    {
        bnet_Allocator_ctor_2(&alloc, &a);
        usedCount = 0;
        freeCount = 0;
        void** dst = freePtrs;
        uint8_t* p = storage;
        for (size_t i = Count; i != 0; --i) {
            *dst = p;
            p += ElemSz;
            ++dst;
        }
    }
};
}
struct __declspec(novtable) ConfigPoolBase_1425e8b20 {
    virtual ~ConfigPoolBase_1425e8b20();
};
class ConfigurationEntryString;
template <class EntryT, class ValT>
class ConfigurationEntryPool : public ConfigPoolBase_1425e8b20 {
public:
    virtual ~ConfigurationEntryPool();
    _impl::FixedPool<0x1b0, 50> pool;

    ConfigurationEntryPool();
};
}

template <>
bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*>::ConfigurationEntryPool()
    : pool(*bnet_Allocator_ctor(&Allocator_1425e8b20(), &impl_Memory_Allocate, &impl_Memory_Deallocate))
{
}
}   // namespace f4m_1425e8b20

// @f4 0x1425e8bb0
// ??0?$FixedPool@$0BLA@$0DC@@_impl@bnet@@QEAA@AEBVAllocator@2@@Z
namespace f4m_1425e8bc0 {
// src: PC_PDB_2019 0x1425e8bc0

namespace bnet {

// sdk/bethesdanet/bnet-sdk-cpp/include/allocator.h:15 - 16 bytes, two function pointers.
// Forward-declared only: the standards refuse a local definition of a shared type.
class Allocator;

// bnet::Allocator::Allocator(const bnet::Allocator&) - the SDK's copy constructor.
void bnet_Allocator_ctor_2(void* dst, const Allocator& src);

namespace _impl {

// sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/pool.h:18 - the pool interface, 8 bytes.
// Its destructor is non-trivial, so a constructor that runs after it has something to unwind.
class IPoolInterface {
public:
    virtual ~IPoolInterface();
};

// A fixed pool: Count elements of ElemSize bytes, with a free list pointing at each one.
template <int ElemSize, int Count>
class FixedPool : public IPoolInterface {
public:
    FixedPool(const Allocator& a);

private:
    struct Element {
        char m_data[ElemSize];
    };

    unsigned char m_Allocator[16];   // +0x008, filled by the SDK copy constructor
    Element m_Elements[Count];       // +0x018
    Element* m_Free[Count];          // +0x5478
    int m_Count;                     // +0x5608
    int m_Pad;                       // +0x560c
};

template <int ElemSize, int Count>
FixedPool<ElemSize, Count>::FixedPool(const Allocator& a)
{
    bnet_Allocator_ctor_2(m_Allocator, a);

    m_Count = 0;
    m_Pad = 0;

    for (int i = 0; i < Count; i++)
        m_Free[i] = &m_Elements[i];
}

template class FixedPool<432, 50>;

}

}
}   // namespace f4m_1425e8bc0

// @f4 0x1425e8c20
// ??0?$FixedPool@$0JI@$0DC@@_impl@bnet@@QEAA@AEBVAllocator@2@@Z
namespace f4m_1425e8c30 {

struct PoolAllocator {
    PoolAllocator(PoolAllocator& source);

    unsigned char storage[0x10];
};

struct PoolEntry {
    unsigned char storage[0x98];
};

struct PoolBase {
    PoolBase() {}
    virtual ~PoolBase();
};

struct FixedPool : PoolBase {
    PoolAllocator allocator;
    PoolEntry entries[50];
    PoolEntry* freeList[50];
    PoolEntry* firstFree;

    FixedPool(PoolAllocator& source);
    virtual ~FixedPool();
};

FixedPool::FixedPool(PoolAllocator& source) : allocator(source)
{
    memset(&firstFree, 0, sizeof(firstFree));
    PoolEntry** link = freeList;
    PoolEntry* entry = entries;
    __int64 count = 50;
    do {
        *link = entry;
        ++entry;
        ++link;
    } while (--count != 0);
}

}   // namespace f4m_1425e8c30

// @f4 0x1425e8c90
// ??0?$FixedString@$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425e8ca0 {
// src: PC_PDB_2019 0x1425e8ca0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e8ca0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e8ca0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425e8ca0::FixedVectorImpl2_1425e8ca0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425e8ca0

// @f4 0x1425e8cd0
// ??0?$FixedString@D$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425e8ce0 {
// src: PC_PDB_2019 0x1425e8ce0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425e8ce0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425e8ce0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425e8ce0::FixedVectorImpl2_1425e8ce0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425e8ce0

// @f4 0x1425e8d50
// ??0?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@IEAA@XZ
namespace f4m_1425e8d60 {
// The bnet library's allocation hook.
extern void* (*impl_Memory_s_allocator)(size_t aSize);

namespace impl_Mutex_ctor
{
// The platform lock a SharedMutex wraps; its constructor is out of line.
struct MutexState
{
    MutexState();

    uint8_t storage[0x28];
};
}

namespace bnet
{

class ConfigurationEntry;

namespace _impl
{

class RefCount
{
public:
    RefCount() { m_count = 1; }
    virtual ~RefCount();

    static void* operator new(size_t, void* apMemory) { return apMemory; }
    static void operator delete(void*, void*) {}

private:
    std::atomic<int32_t> m_count;
};

class SharedMutex : public RefCount
{
public:
    SharedMutex() {}
    virtual ~SharedMutex();

private:
    impl_Mutex_ctor::MutexState m_state;
};

// The observers registered with an observable; short lists live in the local buffer.
template <class Observer>
struct ObserverList
{
    ObserverList() : m_begin(0), m_end(0), m_heapEnd(0), m_count(0) {}
    ~ObserverList();

    Observer** m_begin;
    Observer** m_end;
    Observer** m_heapEnd;
    size_t m_count;
    Observer* m_local[10];
};

template <class Subject>
class OneToManyObservable
{
public:
    OneToManyObservable();
    virtual ~OneToManyObservable();

private:
    ObserverList<void> m_observers;
    SharedMutex* m_mutex;
};

// src: RTTI (class name from the vtable this constructor installs)
// Starts with no observers and a fresh lock for the observer list.
template <>
OneToManyObservable<ConfigurationEntry>::OneToManyObservable()
    : m_mutex(new (impl_Memory_s_allocator(sizeof(SharedMutex))) SharedMutex())
{
}

}
}
}   // namespace f4m_1425e8d60

// @f4 0x1425e8ef0
// ??0Configuration@bnet@@AEAA@XZ
namespace f4m_1425e8f00 {
// Default constructor of bnet's configuration store: five ConfigurationEntryPool members (their constructors are
// from the shared symbol map) after a loaded flag and four cleared fields.
// src: reasoned name (Configuration_1425e8f00)
namespace bnet {
class ConfigurationEntryInteger; class ConfigurationEntryLong; class ConfigurationEntryFloat;
class ConfigurationEntryBoolean; class ConfigurationEntryString;
template <class Entry, class Value> class ConfigurationEntryPool {
public:
    ConfigurationEntryPool();
    ~ConfigurationEntryPool();
    char data[0x1f68];
};
}
struct ConfigurationHead {
    __int64 a, b, c, d;
    char unset[0x140];

    ConfigurationHead() : a(0), b(0), c(0), d(0) {}
    ~ConfigurationHead();
};

struct Configuration_1425e8f00 {
    bool loaded;
    ConfigurationHead head;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryInteger, int> ints;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryLong, __int64> longs;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryFloat, float> floats;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryBoolean, bool> bools;
    bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString, const char*> strings;
    Configuration_1425e8f00();
};

Configuration_1425e8f00::Configuration_1425e8f00() : loaded(false)
{
}
}   // namespace f4m_1425e8f00

// @f4 0x1425e8f70
// ??0ConfigurationEntry@bnet@@IEAA@PEBDPEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e8f80 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60() throw();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(uint64_t first, uint64_t second) throw();
    virtual ~ConfigurationEntry();

    uint64_t first;     // 0x80
    uint64_t second;    // 0x88
};

ConfigurationEntry::ConfigurationEntry(uint64_t first, uint64_t second) throw()
    : first(first), second(second)
{
}

}
}   // namespace f4m_1425e8f80

// @f4 0x1425e8fc0
// ??0ConfigurationEntryBoolean@bnet@@QEAA@PEBD_NPEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e8fd0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[120u];
    void* m80; // +0x80
    void* m88; // +0x88
    uint8_t m90; // +0x90
};

extern unsigned char DAT_14304b758[];
void impl_OneToManyObservable_ctor(void*, void*, unsigned char, void*);

void* bnet_ConfigurationEntryBoolean_ctor(Object* apArg1, void* apArg2, unsigned char apArg3, void* apArg4)
{
    impl_OneToManyObservable_ctor(apArg1, apArg2, apArg3, apArg4);
    apArg1->m80 = apArg2;
    apArg1->m88 = apArg4;
    apArg1->m0 = DAT_14304b758;
    apArg1->m90 = apArg3;
    return apArg1;
}
}   // namespace f4m_1425e8fd0

// @f4 0x1425e9020
// ??0ConfigurationEntryFloat@bnet@@QEAA@PEBDMPEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e9030 {
// src: PDB 1.10.155
namespace bnet {

class IDynamicVariableDeleter {};

class ConfigurationEntry {
public:
    const void* vtable_;  // offset 0
    char _pad[0x78];      // offset 8..0x7f
    void impl_OneToManyObservable_ctor(void);
};

class ConfigurationEntryFloat : public ConfigurationEntry {
    char* mName;              // offset 0x80
    IDynamicVariableDeleter* mDeleter;  // offset 0x88
    float mValue;             // offset 0x90
public:
    ConfigurationEntryFloat(char* name, float value, IDynamicVariableDeleter* deleter);
};

} // namespace bnet

extern const void* DAT_14304b818;

void __fastcall impl_OneToManyObservable_ctor(void* thisPtr);

bnet::ConfigurationEntryFloat::ConfigurationEntryFloat(
    char* name,
    float value,
    bnet::IDynamicVariableDeleter* deleter
) {
    ConfigurationEntry::impl_OneToManyObservable_ctor();
    mName = name;
    mDeleter = deleter;
    mValue = value;
    vtable_ = &DAT_14304b818;
}
}   // namespace f4m_1425e9030

// @f4 0x1425e9080
// ??0ConfigurationEntryInteger@bnet@@QEAA@PEBDHPEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e9090 {
namespace bnet {

// The common part of a bnet configuration entry (its observer list and the shared mutex at +0x78).
struct ConfigurationEntry {
    const void* const* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* mutex;
};

// Integer entry: the common part, then the name, the value's storage and its default.
struct ConfigurationEntryInteger : ConfigurationEntry {
    void* unk80;
    void* unk88;
    int32_t unk90;

    ConfigurationEntryInteger* bnet_ConfigurationEntryInteger_ctor(void* name, int32_t defaultValue, void* storage);
};

}  // namespace bnet

void impl_OneToManyObservable_ctor(void* entry);
extern const void* DAT_14304b7b8[];

// Builds the common part, then sets the integer entry's vtable and fields.
bnet::ConfigurationEntryInteger* bnet::ConfigurationEntryInteger::bnet_ConfigurationEntryInteger_ctor(void* name, int32_t defaultValue, void* storage)
{
    impl_OneToManyObservable_ctor(this);
    vtable = DAT_14304b7b8;
    unk88 = storage;
    unk80 = name;
    unk90 = defaultValue;
    return this;
}
}   // namespace f4m_1425e9090

// @f4 0x1425e90e0
// ??0ConfigurationEntryLong@bnet@@QEAA@PEBD_JPEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e90f0 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60() throw();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntryLong : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw();
    virtual ~ConfigurationEntryLong();

    uint64_t a;     // 0x80
    uint64_t c;     // 0x88
    uint64_t b;     // 0x90
};

ConfigurationEntryLong::ConfigurationEntryLong(uint64_t a, uint64_t b, uint64_t c) throw()
{
    this->c = c;
    this->a = a;
    this->b = b;
}

}
}   // namespace f4m_1425e90f0

// @f4 0x1425e9140
// ??0ConfigurationEntryString@bnet@@QEAA@PEBD0PEAVIDynamicVariableDeleter@1@@Z
namespace f4m_1425e9150 {
// Bethesda.net growable string: an inline buffer that spills into a heap vector (layout as in Append 0x1425e9dc0).
struct DynFixedString_1425e9dc0
{
    DynFixedString_1425e9dc0(const char* str)
        : m_length(0)
    {
        m_local[0] = 0;
        m_heap.clear();
        detail_FixedString_Append(str);
    }

    void Append(const char* str, size_t count);
    void detail_FixedString_Append(const char* str);    // appends a NUL-terminated string (logs a null one)

    std::vector<char> m_heap;   // 00
    size_t m_length;            // 18
    char m_local[1];            // 20
};

// Seeds the observer list of a configuration entry (unbound base constructor).
void impl_OneToManyObservable_ctor(void* entry);

namespace bnet
{
// src: RTTI (bnet::IDynamicVariableDeleter)
class IDynamicVariableDeleter;

// src: RTTI (bnet::ConfigurationEntry, derived from bnet::_impl::OneToManyObservable<ConfigurationEntry>);
// the observable base is set up by impl_OneToManyObservable_ctor.
class __declspec(novtable) ConfigurationEntry
{
public:
    ConfigurationEntry(char* name, IDynamicVariableDeleter* deleter)
    {
        impl_OneToManyObservable_ctor(this);
        m_name = name;
        m_deleter = deleter;
    }
    virtual ~ConfigurationEntry();

    // OneToManyObservable<ConfigurationEntry> state (impl_OneToManyObservable_ctor sets 08-20 and 78)
    void* m_observersFirst;                 // 08
    void* m_observersLast;                  // 10
    void* m_observersEnd;                   // 18
    void* m_observerCount;                  // 20
    void* m_observerSlots[10];              // 28
    void* m_mutex;                          // 78 shared mutex (bnet::_impl::SharedMutex)
    char* m_name;                           // 80
    IDynamicVariableDeleter* m_deleter;     // 88
};

// src: RTTI (bnet::ConfigurationEntryString)
class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter);
    virtual ~ConfigurationEntryString();

    DynFixedString_1425e9dc0 m_value;   // 90
};

// src: RTTI (class name), signature after its sibling ConfigurationEntryFloat(char*, float, IDynamicVariableDeleter*)
ConfigurationEntryString::ConfigurationEntryString(char* name, const char* value, IDynamicVariableDeleter* deleter)
    : ConfigurationEntry(name, deleter), m_value(value)
{
}
}
}   // namespace f4m_1425e9150

// @f4 0x1425e9210
// ??0SharedMutex@_impl@bnet@@IEAA@XZ
namespace f4m_1425e9220 {
void impl_Mutex_ctor(void*);

namespace bnet { namespace _impl {

class RefCount {
public:
    RefCount() { count = 1; }
    virtual ~RefCount();
    std::atomic<int32_t> count;
};

class SharedMutex : public RefCount {
public:
    SharedMutex();
    virtual ~SharedMutex();
    char m_state[0x10];
};

} }

bnet::_impl::SharedMutex::SharedMutex()
{
    impl_Mutex_ctor(m_state);
}
}   // namespace f4m_1425e9220

// @f4 0x1425e9260
// ??1?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@bnet@@UEAA@XZ
namespace f4m_1425e9270 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void bnet_ConfigurationEntryPool_dtor(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e9270

// @f4 0x1425e9280
// ??1?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@bnet@@UEAA@XZ
namespace f4m_1425e9290 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void bnet_ConfigurationEntryPool_dtor_2(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e9290

// @f4 0x1425e92a0
// ??1?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@bnet@@UEAA@XZ
namespace f4m_1425e92b0 {
struct Object
{
	void** pVtable;
	void** pVtable8;
};
extern void* DAT_14304b718[];
extern void* DAT_14304b740[];

void bnet_ConfigurationEntryPool_dtor_3(Object* apThis)
{
	apThis->pVtable8 = DAT_14304b718;
	apThis->pVtable = DAT_14304b740;
}
}   // namespace f4m_1425e92b0

// @f4 0x1425e92c0
// ??1?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@bnet@@UEAA@XZ
namespace f4m_1425e92d0 {
extern "C" {
    extern void* DAT_14304b718;
    extern void* DAT_14304b740;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void bnet_ConfigurationEntryPool_dtor_4(TargetStruct* self) {
    void* pool_vtable = (void*)&DAT_14304b718;
    void* deleter_vtable = (void*)&DAT_14304b740;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace f4m_1425e92d0

// @f4 0x1425e92e0
// ??1?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@bnet@@UEAA@XZ
namespace f4m_1425e92f0 {
extern "C" {
    extern void* DAT_14304b718;
    extern void* DAT_14304b740;
}

struct TargetStruct {
    void* field_0x00;
    void* field_0x08;
};

void bnet_ConfigurationEntryPool_dtor_5(TargetStruct* self) {
    void* pool_vtable = (void*)&DAT_14304b718;
    void* deleter_vtable = (void*)&DAT_14304b740;

    self->field_0x08 = pool_vtable;
    self->field_0x00 = deleter_vtable;
}
}   // namespace f4m_1425e92f0

// @f4 0x1425e9300
// ??1?$FixedPool@$0BLA@$0DC@@_impl@bnet@@UEAA@XZ
namespace f4m_1425e9310 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void impl_FixedPool_dtor(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9310

// @f4 0x1425e9310
// ??1?$FixedPool@$0JI@$0DC@@_impl@bnet@@UEAA@XZ
namespace f4m_1425e9320 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void impl_FixedPool_dtor_2(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9320

// @f4 0x1425e9320
// ??1?$FixedString@$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425e9330 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void impl_FixedString_dtor(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_1425e9330

// @f4 0x1425e9350
// ??1?$FixedString@D$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425e9360 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9360

// @f4 0x1425e9380
// ??1?$FixedVector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@$09$00V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAA@XZ
namespace f4m_1425e9390 {
extern void (*DAT_1465a34c0)(void* allocation);

struct ByteBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;
    size_t readOffset;
};

void impl_FixedVector_dtor(ByteBuffer* buffer)
{
    char* allocation = buffer->begin;
    if (allocation != buffer->end)
        buffer->end = allocation;

    buffer->readOffset = 0;
    if (allocation)
    {
        DAT_1465a34c0(allocation);
        buffer->begin = 0;
        buffer->end = 0;
        buffer->capacityEnd = 0;
    }
}
}   // namespace f4m_1425e9390

// @f4 0x1425e93d0
// ??1?$FixedVector@PEAVConfigurationEntry@bnet@@$0CI@$00V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_1425e93e0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor_2(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_1425e93e0

// @f4 0x1425e9420
// ??1?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@MEAA@XZ
namespace f4m_1425e9430 {
void impl_Mutex_lock(void* criticalSection);
void impl_Mutex_unlock(void* criticalSection);
extern void (*DAT_1465a34c0)(void*);

namespace bnet {

class ConfigurationEntry;

namespace _impl {

template <typename T>
void DeleteObject(T* ptr) {
    if (ptr) {
        ptr->~T();
        DAT_1465a34c0(ptr);
    }
}

struct RefCountedMutex {
    virtual ~RefCountedMutex() {}

    volatile long refCount;
    uint32_t pad0C;
    uint8_t criticalSection[40];

    void Lock() {
        impl_Mutex_lock(criticalSection);
    }

    void Unlock() {
        impl_Mutex_unlock(criticalSection);
    }

    void Release() {
        if (_InterlockedDecrement(&refCount) <= 0) {
            DeleteObject(this);
        }
    }
};

struct MutexPtr {
    RefCountedMutex* ptr;

    void Release() {
        ptr->Release();
    }
};

struct ScopedMutexLock {
    RefCountedMutex* mutex;

    explicit ScopedMutexLock(RefCountedMutex* m) : mutex(m) {
        if (mutex) {
            mutex->Lock();
        }
    }

    ~ScopedMutexLock() {
        if (mutex) {
            mutex->Unlock();
        }
    }
};

struct ObserverEntry {
    void* vtable;
    void* observable;
    RefCountedMutex* mutex;
};

template <typename T, size_t InlineCapacity>
struct SmallVector {
    T* heapBegin;
    T* heapEnd;
    T* heapCapacity;
    size_t count;
    T inlineStorage[InlineCapacity];

    T* Begin() {
        return (heapBegin != heapEnd) ? heapBegin : inlineStorage;
    }

    T* End() {
        return (heapBegin != heapEnd) ? (heapBegin + count) : (inlineStorage + count);
    }

    ~SmallVector() {
        if (heapBegin != heapEnd) {
            heapEnd = heapBegin;
        }
        count = 0;
        if (heapBegin) {
            DAT_1465a34c0(heapBegin);
            heapBegin = 0;
            heapEnd = 0;
            heapCapacity = 0;
        }
    }
};

// src: RTTI (??_7?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@6B@)
template <typename T>
class OneToManyObservable {
public:
    virtual ~OneToManyObservable();

    SmallVector<ObserverEntry*, 10> observers;
    MutexPtr mutex;
};

template <>
OneToManyObservable<ConfigurationEntry>::~OneToManyObservable() {
    {
        ScopedMutexLock lock(mutex.ptr);
        ObserverEntry** it = observers.Begin();
        ObserverEntry** end = observers.End();
        for (; it != end; ++it) {
            ObserverEntry* observer = *it;
            ScopedMutexLock observerLock(observer->mutex);
            observer->observable = 0;
        }
    }
    mutex.Release();
}

}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_1425e9430

// @f4 0x1425e9550
// ??1?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@QEAA@XZ
namespace f4m_1425e9560 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9560

// @f4 0x1425e9580
// ??1?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_1425e9590 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_dtor_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425e9590

// @f4 0x1425e95b0
// ??1Configuration@bnet@@QEAA@XZ
namespace f4m_1425e95c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x140];
    void* m168; // +0x168
    void* m170; // +0x170
    uint8_t pad178[0x1f58];
    void* m20d0; // +0x20d0
    void* m20d8; // +0x20d8
    uint8_t pad20e0[0x1f58];
    void* m4038; // +0x4038
    void* m4040; // +0x4040
    uint8_t pad4048[0x1f58];
    void* m5fa0; // +0x5fa0
    void* m5fa8; // +0x5fa8
    uint8_t pad5fb0[0x1f58];
    void* m7f08; // +0x7f08
    void* m7f10; // +0x7f10
};

extern unsigned char DAT_14304b718[];
extern unsigned char DAT_14304b740[];
extern void (*DAT_1465a34c0)(void*);

void bnet_Configuration_dtor(Object* apArg1)
{
    apArg1->m7f10 = DAT_14304b718;
    apArg1->m7f08 = DAT_14304b740;
    (&apArg1->m5fa8)[0] = DAT_14304b718;
    apArg1->m5fa0 = DAT_14304b740;
    (&apArg1->m4040)[0] = DAT_14304b718;
    apArg1->m4038 = DAT_14304b740;
    (&apArg1->m20d8)[0] = DAT_14304b718;
    apArg1->m20d0 = DAT_14304b740;
    (&apArg1->m170)[0] = DAT_14304b718;
    (&apArg1->m168)[0] = DAT_14304b740;
    if (apArg1->m8 != apArg1->m10)
    {
        apArg1->m10 = apArg1->m8;
    }
    void* value = apArg1->m8;
    apArg1->m20 = 0;
    if (value != 0)
    {
        DAT_1465a34c0(value);
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
    }
}
}   // namespace f4m_1425e95c0

// @f4 0x1425e9650
// ??1ConfigurationEntry@bnet@@UEAA@XZ
namespace f4m_1425e9660 {
struct DispatchObject1425e9660 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void impl_OneToManyObservable_dtor(DispatchObject1425e9660* self);

void bnet_ConfigurationEntry_dtor(DispatchObject1425e9660* self)
{
    self->dispatch = DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e9660

// @f4 0x1425e9660
// ??1ConfigurationEntryBoolean@bnet@@UEAA@XZ
namespace f4m_1425e9670 {
struct DispatchObject1425e9670 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void impl_OneToManyObservable_dtor(DispatchObject1425e9670* self);

void bnet_ConfigurationEntryBoolean_dtor(DispatchObject1425e9670* self)
{
    self->dispatch = DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e9670

// @f4 0x1425e9670
// ??1ConfigurationEntryFloat@bnet@@UEAA@XZ
namespace f4m_1425e9680 {
struct DispatchObject1425e9680 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void impl_OneToManyObservable_dtor(DispatchObject1425e9680* self);

void bnet_ConfigurationEntryFloat_dtor(DispatchObject1425e9680* self)
{
    self->dispatch = DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e9680

// @f4 0x1425e9680
// ??1ConfigurationEntryInteger@bnet@@UEAA@XZ
namespace f4m_1425e9690 {
struct DispatchObject1425e9690 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void impl_OneToManyObservable_dtor(DispatchObject1425e9690* self);

void bnet_ConfigurationEntryInteger_dtor(DispatchObject1425e9690* self)
{
    self->dispatch = DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e9690

// @f4 0x1425e9690
// ??1ConfigurationEntryLong@bnet@@UEAA@XZ
namespace f4m_1425e96a0 {
struct DispatchObject1425e96a0 { const void* dispatch; };
extern const char DAT_14304b6b8[];
void impl_OneToManyObservable_dtor(DispatchObject1425e96a0* self);

void bnet_ConfigurationEntryLong_dtor(DispatchObject1425e96a0* self)
{
    self->dispatch = DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e96a0

// @f4 0x1425e96a0
// ??1ConfigurationEntryString@bnet@@UEAA@XZ
namespace f4m_1425e96b0 {
extern "C" void* DAT_14304b6b8;
extern "C" void* DAT_1465a34c0;
extern "C" void impl_OneToManyObservable_dtor(void* self);

struct ConfigurationEntry_1425e96b0 {
    void* vtable;
    uint8_t unk08[0x88];
    void* unk90;
    void* unk98;
    void* unkA0;
};

extern "C" void bnet_ConfigurationEntryString_dtor(ConfigurationEntry_1425e96b0* self)
{
    void* p = self->unk90;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk90 = nullptr;
        self->unk98 = nullptr;
        self->unkA0 = nullptr;
    }
    self->vtable = &DAT_14304b6b8;
    impl_OneToManyObservable_dtor(self);
}
}   // namespace f4m_1425e96b0

// @f4 0x1425e96f0
// ??1IDynamicVariableDeleter@bnet@@MEAA@XZ
namespace f4m_1425e9700 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b740[];
}

void bnet_IDynamicVariableDeleter_dtor(void* self)
{
    *(void**)self = DAT_14304b740;
}
}   // namespace f4m_1425e9700

// @f4 0x1425e9700
// ??1IPool@_impl@bnet@@MEAA@XZ
namespace f4m_1425e9710 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_14304b718[];
}

void impl_IPool_dtor(void* self)
{
    *(void**)self = DAT_14304b718;
}
}   // namespace f4m_1425e9710

// @f4 0x1425e9710
// ??1RefCount@_impl@bnet@@MEAA@XZ
namespace f4m_1425e9720 {
extern void* DAT_14304b680[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            void impl_RefCount_dtor(); // destructor body

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable and reads the count atomically (a fence on the way out).
        void RefCount::impl_RefCount_dtor()
        {
            vtable = DAT_14304b680;
            _InterlockedOr(&count, 0);
        }
    }
}
}   // namespace f4m_1425e9720

// @f4 0x1425e9720
// ??1SharedMutex@_impl@bnet@@MEAA@XZ
namespace f4m_1425e9730 {
void impl_Mutex_dtor(void* mutex);

namespace bnet {
namespace _impl {

// src: PDB 1.10.155
class RefCount {
public:
    virtual ~RefCount() { _InterlockedOr(&m_refs, 0); }

    volatile long m_refs;   // src: reasoned
};

class SharedMutex : public RefCount {
protected:
    virtual ~SharedMutex();

    char m_mutex[0x10];   // src: reasoned
};

SharedMutex::~SharedMutex()
{
    impl_Mutex_dtor(m_mutex);
}

}
}
}   // namespace f4m_1425e9730

// @f4 0x1425e9760
// ??4?$FixedString@$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@PEBD@Z
namespace f4m_1425e9770 {
struct BnetBuffer_1425e9770;
void detail_FixedString_Append(BnetBuffer_1425e9770* self);
struct BnetBuffer_1425e9770 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425e9770& Reset();
};
BnetBuffer_1425e9770& BnetBuffer_1425e9770::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_1425e9770

// @f4 0x1425e9790
// ??4?$FixedString@D$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@PEBD@Z
namespace f4m_1425e97a0 {
struct BnetBuffer_1425e97a0;
void detail_FixedString_Append(BnetBuffer_1425e97a0* self);
struct BnetBuffer_1425e97a0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    BnetBuffer_1425e97a0& Reset();
};
BnetBuffer_1425e97a0& BnetBuffer_1425e97a0::Reset() { Clear(); detail_FixedString_Append(this); return *this; }
}   // namespace f4m_1425e97a0

// @f4 0x1425e97f0
// ??_G?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9800 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e97f0(unsigned);};
Object* Object::FUN_1425e97f0(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9800

// @f4 0x1425e9830
// ??_G?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9840 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9830(unsigned);};
Object* Object::FUN_1425e9830(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9840

// @f4 0x1425e9870
// ??_G?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9880 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e9870(unsigned);};
Object* Object::FUN_1425e9870(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9880

// @f4 0x1425e98b0
// ??_G?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@bnet@@UEAAPEAXI@Z
namespace f4m_1425e98c0 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e98b0(unsigned);};
Object* Object::FUN_1425e98b0(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e98c0

// @f4 0x1425e98f0
// ??_G?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9900 {
// Reference: saved FNV deleting-destructor definitions and reviewed target family. Reference concrete class names are not target identities.
// Each target has an address-specific symbol; vtable and direct-call displacements verified against the pinned private image.
void FreeDefaultAlignedAllocation(void*);
// src: original vtable symbols bnet::_impl::IPool and bnet::IDynamicVariableDeleter.
extern const unsigned char DAT_14304b718[],DAT_14304b740[];
struct Object {const void* vtable0;const void* vtable8;Object* FUN_1425e98f0(unsigned);};
Object* Object::FUN_1425e98f0(unsigned flags){vtable8=DAT_14304b718;vtable0=DAT_14304b740;if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9900

// @f4 0x1425e9930
// ??_G?$FixedPool@$0BLA@$0DC@@_impl@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9940 {
void op_delete(void *object);

extern void *DAT_14304b718;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1425e9930(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_14304b718;
    if (flags & 1)
        op_delete(object);
    return object;
}
}   // namespace f4m_1425e9940

// @f4 0x1425e9960
// ??_G?$FixedPool@$0JI@$0DC@@_impl@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9970 {
struct DispatchReleaser1425e9970 { const void* dispatch; };
extern const char DAT_14304b718[];
void op_delete(DispatchReleaser1425e9970* self);

DispatchReleaser1425e9970* FUN_1425e9960(DispatchReleaser1425e9970* self, uint32_t flags)
{
    self->dispatch = DAT_14304b718;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425e9970

// @f4 0x1425e9990
// ??_G?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425e99a0 {
void impl_OneToManyObservable_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425e9990(void* apArg1, int apArg2)
{
    impl_OneToManyObservable_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425e99a0

// @f4 0x1425e99c0
// ??_GConfiguration@bnet@@QEAAPEAXI@Z
namespace f4m_1425e99d0 {
void bnet_Configuration_dtor(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_1425e99c0(void* apArg1, int apArg2)
{
    bnet_Configuration_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_1425e99d0

// @f4 0x1425e99f0
// ??_GConfigurationEntry@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9a00 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void impl_OneToManyObservable_dtor();Object* FUN_1425e99f0(unsigned);};
Object* Object::FUN_1425e99f0(unsigned flags){vtable=DAT_14304b6b8;impl_OneToManyObservable_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a00

// @f4 0x1425e9a30
// ??_GConfigurationEntryBoolean@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9a40 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void impl_OneToManyObservable_dtor();Object* FUN_1425e9a30(unsigned);};
Object* Object::FUN_1425e9a30(unsigned flags){vtable=DAT_14304b6b8;impl_OneToManyObservable_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a40

// @f4 0x1425e9a70
// ??_GConfigurationEntryFloat@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9a80 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void impl_OneToManyObservable_dtor();Object* FUN_1425e9a70(unsigned);};
Object* Object::FUN_1425e9a70(unsigned flags){vtable=DAT_14304b6b8;impl_OneToManyObservable_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9a80

// @f4 0x1425e9ab0
// ??_GConfigurationEntryInteger@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9ac0 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void impl_OneToManyObservable_dtor();Object* FUN_1425e9ab0(unsigned);};
Object* Object::FUN_1425e9ab0(unsigned flags){vtable=DAT_14304b6b8;impl_OneToManyObservable_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9ac0

// @f4 0x1425e9af0
// ??_GConfigurationEntryLong@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9b00 {
// Reference: saved FNV bsfacegenmodel_ob1_variant.cpp generated deleting-destructor structure; its std::length_error name is not a target identity.
// src: current target vtable bnet::ConfigurationEntry and FreeDefaultAlignedAllocation symbol binding.
extern const unsigned char DAT_14304b6b8[];void FreeDefaultAlignedAllocation(void*);
struct Object {const void* vtable;void impl_OneToManyObservable_dtor();Object* FUN_1425e9af0(unsigned);};
Object* Object::FUN_1425e9af0(unsigned flags){vtable=DAT_14304b6b8;impl_OneToManyObservable_dtor();if(flags&1)FreeDefaultAlignedAllocation(this);return this;}
}   // namespace f4m_1425e9b00

// @f4 0x1425e9b30
// ??_GConfigurationEntryString@bnet@@UEAAPEAXI@Z
namespace f4m_1425e9b40 {
void FreeDefaultAlignedAllocation(void* apMemory);

extern void (*DAT_1465a34c0)(void* apMemory);   // allocator free routine

namespace bnet
{
    namespace _impl
    {
        template <class T>
        class OneToManyObservable
        {
        public:
            virtual ~OneToManyObservable();

            char observers[0x88];
        };
    }

    // Owned character buffer: begin, end and capacity pointers.
    class StringBuffer
    {
    public:
        ~StringBuffer()
        {
            if (pBegin)
            {
                DAT_1465a34c0(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }

        char* pBegin;         // 0x00
        char* pEnd;           // 0x08
        char* pCapacityEnd;   // 0x10
    };

    class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry>
    {
    public:
        virtual ~ConfigurationEntry() {}
    };

    class ConfigurationEntryString : public ConfigurationEntry
    {
    public:
        void* FUN_1425e9b30(unsigned int auiFlags);   // scalar deleting destructor

        StringBuffer value;   // 0x90
    };

    void* ConfigurationEntryString::FUN_1425e9b30(unsigned int auiFlags)
    {
        this->ConfigurationEntryString::~ConfigurationEntryString();
        if (auiFlags & 1)
            FreeDefaultAlignedAllocation(this);
        return this;
    }
}
}   // namespace f4m_1425e9b40

// @f4 0x1425e9bb0
// ??_GIDynamicVariableDeleter@bnet@@MEAAPEAXI@Z
namespace f4m_1425e9bc0 {
struct DispatchReleaser1425e9bc0 { const void* dispatch; };
extern const char DAT_14304b740[];
void op_delete(DispatchReleaser1425e9bc0* self);

DispatchReleaser1425e9bc0* FUN_1425e9bb0(DispatchReleaser1425e9bc0* self, uint32_t flags)
{
    self->dispatch = DAT_14304b740;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425e9bc0

// @f4 0x1425e9be0
// ??_GIPool@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425e9bf0 {
struct DispatchReleaser1425e9bf0 { const void* dispatch; };
extern const char DAT_14304b718[];
void op_delete(DispatchReleaser1425e9bf0* self);

DispatchReleaser1425e9bf0* FUN_1425e9be0(DispatchReleaser1425e9bf0* self, uint32_t flags)
{
    self->dispatch = DAT_14304b718;
    if ((flags & 1) != 0) {
        op_delete(self);
    }
    return self;
}
}   // namespace f4m_1425e9bf0

// @f4 0x1425e9c10
// ??_GRefCount@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425e9c20 {
void FreeDefaultAlignedAllocation(void* block);

extern void* DAT_14304b680[]; // ??_7RefCount@_impl@bnet@@6B@

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (bnet::_impl::RefCount: a vtable and an atomic count)
        struct RefCount
        {
            RefCount* FUN_1425e9c10(uint32_t flags); // deleting destructor

            void**        vtable; // 0x00
            volatile long count;  // 0x08
        };

        // Reinstalls the vtable, reads the count atomically, then frees the object when bit 0 is set.
        RefCount* RefCount::FUN_1425e9c10(uint32_t flags)
        {
            vtable = DAT_14304b680;
            _InterlockedOr(&count, 0);
            if (flags & 1)
            {
                FreeDefaultAlignedAllocation(this);
            }
            return this;
        }
    }
}
}   // namespace f4m_1425e9c20

// @f4 0x1425e9c40
// ??_GSharedMutex@_impl@bnet@@MEAAPEAXI@Z
namespace f4m_1425e9c50 {
extern void impl_Mutex_dtor(void*);
extern void FreeDefaultAlignedAllocation(void*);
namespace bnet { namespace _impl {
class RefCount { public: virtual ~RefCount() { _InterlockedOr(&count,0); } long count; unsigned int reserved; };
class SharedMutex : public RefCount { public: unsigned __int64 storage[1]; virtual ~SharedMutex() { impl_Mutex_dtor(storage); } };
}}
void* FUN_1425e9c40(bnet::_impl::SharedMutex* object,unsigned int flags) {
 object->bnet::_impl::SharedMutex::~SharedMutex();
 if(flags & 1) FreeDefaultAlignedAllocation(object);
 return object;
}
}   // namespace f4m_1425e9c50

// @f4 0x1425e9ca0
// ?Allocate@?$FixedPool@$0BLA@$0DC@@_impl@bnet@@UEAAPEAEXZ
namespace f4m_1425e9cb0 {
// Minimal stand-in for the fixed-size pool's implementation object.
struct FixedPoolImpl {
    char reserved0[8];
    void* (*allocate)(int size);
    char reserved1[0x5478 - 0x10];
    void* slots[50];
    int cursor;
};

void* impl_FixedPool_Allocate(FixedPoolImpl* self) {
    int index = self->cursor;
    void* entry = self->slots[index];
    if (entry == nullptr) {
        return self->allocate(0x1b0);
    }
    self->slots[index] = nullptr;
    ++self->cursor;
    if (self->cursor >= 50) {
        self->cursor = 0;
    }
    return entry;
}
}   // namespace f4m_1425e9cb0

// @f4 0x1425e9cf0
// ?Allocate@?$FixedPool@$0JI@$0DC@@_impl@bnet@@UEAAPEAEXZ
namespace f4m_1425e9d00 {
// Minimal stand-in for ?$FixedPool@$0JI@$0DC@@_impl@bnet: only the fields this
// function touches. src: offsets derived from the function's memory accesses.
struct FixedPoolImpl {
    void* vtable;                          // +0x000
    void* (*allocateBlock)(unsigned int);  // +0x008
    unsigned char reserved[0x1dc8 - 0x10];
    void* blocks[0x32];                    // +0x1dc8
    int index;                             // +0x1f58
};

void* impl_FixedPool_Allocate_2(FixedPoolImpl* self) {
    const int idx = self->index;
    void* block = self->blocks[idx];
    if (block == nullptr) return self->allocateBlock(0x98);
    self->blocks[idx] = nullptr;
    ++self->index;
    if (self->index >= 0x32) self->index = 0;
    return block;
}
}   // namespace f4m_1425e9d00

// @f4 0x1425e9d40
// ?Append@?$FixedString@D$0BAA@$00$0A@V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@AEAAXPEBD@Z
namespace f4m_1425e9d50 {
struct FixedString;
struct LogSink;
extern LogSink* bnet_Logger_s_logFct;
extern int bnet_Logger_s_minSeverity;
extern int bnet_Logger_s_maxDetail;
extern const char DAT_1430383c0[];

size_t impl_StringUtil_CodePointLength(const char* text);
void detail_FixedString_Append_2(FixedString* destination, const char* text, size_t length);
void bnet_Logger_Log(int severity, const char* category, const char* message, ...);

void detail_FixedString_Append(FixedString* destination, const char* text)
{
    if (!text)
    {
        if (bnet_Logger_s_logFct && bnet_Logger_s_minSeverity <= 4 && bnet_Logger_s_maxDetail >= 0)
            bnet_Logger_Log(4, DAT_1430383c0, "Appending FixedString with nullptr");
    }
    else
    {
        size_t length = impl_StringUtil_CodePointLength(text);
        detail_FixedString_Append_2(destination, text, length);
    }
}
}   // namespace f4m_1425e9d50

// @f4 0x1425ea040
// ?Create@SharedMutex@_impl@bnet@@SAPEAV123@XZ
namespace f4m_1425ea050 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void FreeDefaultAlignedAllocation(void*);
extern void impl_Mutex_ctor(void*);
extern void impl_Mutex_dtor(void*);
namespace bnet { namespace _impl {
class RefCount {
public:
 long count; unsigned int reserved;
 RefCount(long initial) { _InterlockedExchange(&count,0); _InterlockedExchange(&count,initial); }
 virtual ~RefCount() { _InterlockedOr(&count,0); }
static void operator delete(void* p) { FreeDefaultAlignedAllocation(p); }
};
class MutexStorage { public: unsigned __int64 fields[5]; MutexStorage(){impl_Mutex_ctor(this);} ~MutexStorage(){impl_Mutex_dtor(this);} };
class SharedMutex:public RefCount { public: MutexStorage mutex; SharedMutex():RefCount(1),mutex(){} virtual ~SharedMutex(){} };
}}
bnet::_impl::SharedMutex* impl_SharedMutex_Create() { return ::new(impl_Memory_s_allocator(sizeof(bnet::_impl::SharedMutex))) bnet::_impl::SharedMutex; }
}   // namespace f4m_1425ea050

// @f4 0x1425ea0b0
// ?Deallocate@?$FixedPool@$0BLA@$0DC@@_impl@bnet@@UEAAXPEAX@Z
namespace f4m_1425ea0c0 {
struct PoolBlock
{
    uint64_t storage[54];
};

struct BlockPool
{
    void* (*allocate)(size_t bytes);
    void* (*reallocate)(void* block, size_t bytes);
    void (*release)(void* block);

    PoolBlock blocks[50];
    void* freeBlocks[50];
    int32_t nextBlock;
    int32_t freeCount;

    void impl_FixedPool_Deallocate(void* block);
};

void BlockPool::impl_FixedPool_Deallocate(void* block)
{
    const uintptr_t address = reinterpret_cast<uintptr_t>(block);
    if (address >= reinterpret_cast<uintptr_t>(blocks)
        && address < reinterpret_cast<uintptr_t>(blocks + 50))
    {
        freeBlocks[freeCount] = block;
        ++freeCount;
        if (freeCount >= 50)
            freeCount = 0;
    }
    else
    {
        release(block);
    }
}
}   // namespace f4m_1425ea0c0

// @f4 0x1425ea100
// ?Deallocate@?$FixedPool@$0JI@$0DC@@_impl@bnet@@UEAAXPEAX@Z
namespace f4m_1425ea110 {
void impl_FixedPool_Deallocate_2(void *object, void *value) {
  char *bytes = static_cast<char *>(object);
  char *entry = static_cast<char *>(value);
  if (entry < bytes + 0x18 || entry >= bytes + 0x1dc8) {
    typedef void (*Release)(void *value);
    Release release = *reinterpret_cast<Release *>(bytes + 0x10);
    release(value);
    return;
  }
  int32_t &count = *reinterpret_cast<int32_t *>(bytes + 0x1f5c);
  *reinterpret_cast<void **>(bytes + 0x1dc8 + count * 8) = value;
  ++count;
  if (count >= 0x32) {
    count = 0;
  }
}
}   // namespace f4m_1425ea110

// @f4 0x1425ea150
// ?Delete@?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@bnet@@UEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea160 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_Delete(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea160

// @f4 0x1425ea190
// ?Delete@?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@bnet@@UEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea1a0 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_Delete_2(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea1a0

// @f4 0x1425ea1d0
// ?Delete@?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@bnet@@UEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea1e0 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_Delete_3(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea1e0

// @f4 0x1425ea210
// ?Delete@?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@bnet@@UEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea220 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_Delete_4(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea220

// @f4 0x1425ea250
// ?Delete@?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@bnet@@UEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea260 {
struct VTable_1425ea160 {
    void (*func0)(void*, uint64_t);
    void (*func8)(void*, void*);
};

struct Obj_1425ea160 {
    VTable_1425ea160* vtable;
    VTable_1425ea160* vtable2;
};

extern "C" void bnet_ConfigurationEntryPool_Delete_5(Obj_1425ea160* self, Obj_1425ea160* other)
{
    VTable_1425ea160* ovt = other->vtable;
    ovt->func0(other, 0);
    VTable_1425ea160* svt = self->vtable2;
    svt->func8(&self->vtable2, other);
}
}   // namespace f4m_1425ea260

// @f4 0x1425ea290
// ?Find@Configuration@bnet@@AEAAPEAVConfigurationEntry@2@PEBD@Z
namespace f4m_1425ea2a0 {
namespace bnet {
class ConfigurationEntry;
namespace _impl {
class SharedMutex;
template<class T> class OneToManyObserver;

template<class T> class StdAllocator;

// Member names are inferred. Local elements move to heap storage on overflow.
template<class T, size_t N, bool Grow = true, class Allocator = StdAllocator<T> >
class FixedVector {
public:
    T* heapFirst;
    T* heapLast;
    T* heapLimit;
    size_t count;
    T local[N];  // Inline elements used before the vector grows.

    T* begin() { return heapFirst != heapLast ? heapFirst : local; }
    T* end() { return heapFirst != heapLast ? heapFirst + count : local + count; }
};

template<class T> class OneToManyObservable {
public:
    virtual ~OneToManyObservable();
private:
    FixedVector<OneToManyObserver<T>*, 10> observers;  // Ten inline observer pointers.
    SharedMutex* mutex;
};
}

class ConfigurationEntry : public _impl::OneToManyObservable<ConfigurationEntry> {
    const char* name;
public:
    const char* GetName() const { return name; }
};

class Configuration {
public:
    ConfigurationEntry* FindEntry(const char* name);
private:
    bool needsSort;
    _impl::FixedVector<ConfigurationEntry*, 40> entries;  // Forty inline entry pointers.
};
}

int impl_StringUtil_Compare(const char*, const char*);
bool bnet_Configuration_IsSmallerSort(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*);
// The out-of-line std::_Sort that std::sort calls; the symbol map does not bind it yet.
void std_Sort(bnet::ConfigurationEntry**, bnet::ConfigurationEntry**, ptrdiff_t,
                    bool (*)(bnet::ConfigurationEntry*, bnet::ConfigurationEntry*));

// src: reasoned from SetFloat looking up a configuration entry by name.
bnet::ConfigurationEntry* bnet::Configuration::FindEntry(const char* name)
{
    if (needsSort) {
        ConfigurationEntry** last = entries.end();
        ConfigurationEntry** first = entries.begin();
        std_Sort(first, last, last - first, bnet_Configuration_IsSmallerSort);
        needsSort = false;
    }

    ConfigurationEntry** found = std::lower_bound(entries.begin(), entries.end(), name,
        [](ConfigurationEntry* entry, const char* key) {
            return impl_StringUtil_Compare(entry->GetName(), key) < 0;
        });
    return found != entries.end() && impl_StringUtil_Compare((*found)->GetName(), name) == 0
        ? *found : 0;
}
}   // namespace f4m_1425ea2a0

// @f4 0x1425ea3f0
// ?GetBooleanValue@ConfigurationEntry@bnet@@MEBA_NAEA_N@Z
namespace f4m_1425ea400 {
char bnet_ConfigurationEntry_GetBooleanValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea400

// @f4 0x1425ea400
// ?GetBooleanValue@ConfigurationEntryBoolean@bnet@@MEBA_NAEA_N@Z
namespace f4m_1425ea410 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned char u90;
};



unsigned int bnet_ConfigurationEntryBoolean_GetBooleanValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea410

// @f4 0x1425ea410
// ?GetDeleter@ConfigurationEntry@bnet@@QEAAPEAVIDynamicVariableDeleter@2@XZ
namespace f4m_1425ea420 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* bnet_ConfigurationEntry_GetDeleter(Obj* self) { return self->m_value; }
}   // namespace f4m_1425ea420

// @f4 0x1425ea420
// ?GetElementSize@?$FixedPool@$0BLA@$0DC@@_impl@bnet@@UEBA_KXZ
namespace f4m_1425ea430 {
// Returns the fixed value 0x1b0; what the value means is not known yet.
int impl_FixedPool_GetElementSize()
{
    return 0x1b0;
}
}   // namespace f4m_1425ea430

// @f4 0x1425ea430
// ?GetElementSize@?$FixedPool@$0JI@$0DC@@_impl@bnet@@UEBA_KXZ
namespace f4m_1425ea440 {
// bnet::_impl::FixedPool<152,50>::GetElementSize  // src: reasoned
// Returns the fixed element size used by the pool.
int impl_FixedPool_GetElementSize_2()
{
    return 152;
}
}   // namespace f4m_1425ea440

// @f4 0x1425ea440
// ?GetFloatValue@ConfigurationEntry@bnet@@MEBAMAEA_N@Z
namespace f4m_1425ea450 {
float bnet_ConfigurationEntry_GetFloatValue(const void* context, unsigned char* value)
{
    *value = 0x0u;
    return 0.0f;
}
}   // namespace f4m_1425ea450

// @f4 0x1425ea450
// ?GetFloatValue@ConfigurationEntryFloat@bnet@@MEBAMAEA_N@Z
namespace f4m_1425ea460 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	float f90;
};



float bnet_ConfigurationEntryFloat_GetFloatValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->f90;
}
}   // namespace f4m_1425ea460

// @f4 0x1425ea460
// ?GetFloatValue@ConfigurationEntryInteger@bnet@@MEBAMAEA_N@Z
namespace f4m_1425ea470 {
// An object with a 32-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct IntAt90_1425ea470
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	int m_value;  // 90

	float bnet_ConfigurationEntryInteger_GetFloatValue(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float IntAt90_1425ea470::bnet_ConfigurationEntryInteger_GetFloatValue(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}
}   // namespace f4m_1425ea470

// @f4 0x1425ea470
// ?GetFloatValue@ConfigurationEntryLong@bnet@@MEBAMAEA_N@Z
namespace f4m_1425ea480 {
// An object with a 64-bit integer at +0x90 (the pack places the function in bnet's configuration entries;
// written here as a plain member of a stand-in).
struct Int64At90_1425ea480
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	long long m_value;  // 90

	float bnet_ConfigurationEntryLong_GetFloatValue(bool* a_valid) const;
};

// Reports success and returns the integer as a float.
float Int64At90_1425ea480::bnet_ConfigurationEntryLong_GetFloatValue(bool* a_valid) const
{
	*a_valid = true;
	return (float)m_value;
}
}   // namespace f4m_1425ea480

// @f4 0x1425ea480
// ?GetInstance@Configuration@bnet@@SAPEAV12@XZ
namespace f4m_1425ea490 {
extern "C" void* bnet_Configuration_m_instance;
extern "C" const wchar_t DAT_14304ba00[];
extern "C" const wchar_t DAT_14304ba50[];
extern "C" __declspec(dllimport) void __stdcall _wassert(const wchar_t*, const wchar_t*, unsigned int);

extern "C" void* bnet_Configuration_GetInstance()
{
    void* result = bnet_Configuration_m_instance;
    if (result == nullptr) {
        _wassert(DAT_14304ba50, DAT_14304ba00, 0x24);
        result = bnet_Configuration_m_instance;
    }
    return result;
}
}   // namespace f4m_1425ea490

// @f4 0x1425ea4c0
// ?GetIntegerValue@ConfigurationEntry@bnet@@MEBAHAEA_N@Z
namespace f4m_1425ea4d0 {
int bnet_ConfigurationEntry_GetIntegerValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea4d0

// @f4 0x1425ea4d0
// ?GetIntegerValue@ConfigurationEntryFloat@bnet@@MEBAHAEA_N@Z
namespace f4m_1425ea4e0 {
// Reasoned: the float at 0x90 as an integer; always reports success.
struct FUN_1425ea4e0_Object
{
    int32_t bnet_ConfigurationEntryFloat_GetIntegerValue(bool* ok) const;

    uint8_t unk00[0x90];
    float   value; // 0x90
};

int32_t FUN_1425ea4e0_Object::bnet_ConfigurationEntryFloat_GetIntegerValue(bool* ok) const
{
    *ok = true;
    return (int32_t)value;
}
}   // namespace f4m_1425ea4e0

// @f4 0x1425ea4e0
// ?GetIntegerValue@ConfigurationEntryInteger@bnet@@MEBAHAEA_N@Z
namespace f4m_1425ea4f0 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
};



unsigned int bnet_ConfigurationEntryInteger_GetIntegerValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea4f0

// @f4 0x1425ea4f0
// ?GetIntegerValue@ConfigurationEntryLong@bnet@@MEBAHAEA_N@Z
namespace f4m_1425ea500 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
};



unsigned int bnet_ConfigurationEntryLong_GetIntegerValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea500

// @f4 0x1425ea500
// ?GetLongValue@ConfigurationEntry@bnet@@MEBA_JAEA_N@Z
namespace f4m_1425ea510 {
int bnet_ConfigurationEntry_GetLongValue(void* self, char* out) { *out = 0; return 0; }
}   // namespace f4m_1425ea510

// @f4 0x1425ea510
// ?GetLongValue@ConfigurationEntryFloat@bnet@@MEBA_JAEA_N@Z
namespace f4m_1425ea520 {
// An object with a float at +0x90 (the pack places the function in bnet::ConfigurationEntryFloat, virtual slot 8;
// written here as a plain member of a stand-in).
struct FloatAt90_1425ea520
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	float m_value;  // 90

	unsigned int bnet_ConfigurationEntryFloat_GetLongValue(bool* a_valid) const;
};

// Reports success and returns the float truncated to an unsigned integer.
unsigned int FloatAt90_1425ea520::bnet_ConfigurationEntryFloat_GetLongValue(bool* a_valid) const
{
	*a_valid = true;
	return (unsigned int)m_value;
}
}   // namespace f4m_1425ea520

// @f4 0x1425ea520
// ?GetLongValue@ConfigurationEntryInteger@bnet@@MEBA_JAEA_N@Z
namespace f4m_1425ea530 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	int u90;
};



unsigned __int64 bnet_ConfigurationEntryInteger_GetLongValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea530

// @f4 0x1425ea530
// ?GetLongValue@ConfigurationEntryLong@bnet@@MEBA_JAEA_N@Z
namespace f4m_1425ea540 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
};

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};



unsigned __int64 bnet_ConfigurationEntryLong_GetLongValue(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = 1;
	return apThis->u90;
}
}   // namespace f4m_1425ea540

// @f4 0x1425ea540
// ?GetName@ConfigurationEntry@bnet@@QEBAPEBDXZ
namespace f4m_1425ea550 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* bnet_ConfigurationEntry_GetName(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1425ea550

// @f4 0x1425ea550
// ?GetRefDynamicBuffer@?$FixedVector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@$09$00V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_1425ea560 {
void* impl_FixedVector_GetRefDynamicBuffer(void* value)
{
    return value;
}
}   // namespace f4m_1425ea560

// @f4 0x1425ea560
// ?GetRefDynamicBuffer@?$FixedVector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@$09$00V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_1425ea570 {
// Returns its argument unchanged.
void* impl_FixedVector_GetRefDynamicBuffer_2(void* object)
{
    return object;
}
}   // namespace f4m_1425ea570

// @f4 0x1425ea570
// ?GetRefDynamicBuffer@?$FixedVector@PEAVConfigurationEntry@bnet@@$0CI@$00V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@_impl@bnet@@AEAAAEAV?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator
namespace f4m_1425ea580 {
void* impl_FixedVector_GetRefDynamicBuffer_3(void* value)
{
    return value;
}
}   // namespace f4m_1425ea580

// @f4 0x1425ea580
// ?GetRefDynamicBuffer@?$FixedVector@PEAVConfigurationEntry@bnet@@$0CI@$00V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@_impl@bnet@@AEBAAEBV?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator
namespace f4m_1425ea590 {
void* impl_FixedVector_GetRefDynamicBuffer_4(void* value)
{
    return value;
}
}   // namespace f4m_1425ea590

// @f4 0x1425ea590
// ?GetStringValue@ConfigurationEntry@bnet@@MEBAPEBDAEA_N@Z
namespace f4m_1425ea5a0 {
extern const char DAT_142c4bb83[]; // ""

// Reasoned: a name provider with no name: empties the buffer and returns "".
struct FUN_1425ea5a0_Provider
{
    const char* bnet_ConfigurationEntry_GetStringValue(char* buffer) const;
};

const char* FUN_1425ea5a0_Provider::bnet_ConfigurationEntry_GetStringValue(char* buffer) const
{
    buffer[0] = 0;
    return DAT_142c4bb83;
}
}   // namespace f4m_1425ea5a0

// @f4 0x1425ea5a0
// ?GetStringValue@ConfigurationEntryString@bnet@@MEBAPEBDAEA_N@Z
namespace f4m_1425ea5b0 {
class ConfigurationEntryString;

// src: RTTI (slot 10 of bnet::ConfigurationEntryString's vtable); the function's name is not known. Reports that the
// entry has a value and returns its text: the heap block (+0x90) while one is in use, else the inline buffer at +0xB0.
const char* bnet_ConfigurationEntryString_GetStringValue(ConfigurationEntryString* object, bool* found)
{
    const char* bytes = reinterpret_cast<const char*>(object);
    *found = true;
    const char* text = *reinterpret_cast<const char* const*>(bytes + 0x90);
    if (*reinterpret_cast<const char* const*>(bytes + 0xA0) == text) {
        return bytes + 0xB0;
    }
    return text;
}
}   // namespace f4m_1425ea5b0

// @f4 0x1425ea5c0
// ?Increment@?$FixedPool@$0BLA@$0DC@@_impl@bnet@@AEAAXAEAH@Z
namespace f4m_1425ea5d0 {
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void impl_FixedPool_Increment(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}
}   // namespace f4m_1425ea5d0

// @f4 0x1425ea5d0
// ?Increment@?$FixedPool@$0JI@$0DC@@_impl@bnet@@AEAAXAEAH@Z
namespace f4m_1425ea5e0 {
// Advances a counter that wraps to 0 at 50; the first argument is not read.
void impl_FixedPool_Increment_2(void* a_unused, int* a_counter)
{
	++*a_counter;
	*a_counter = (*a_counter >= 50) ? 0 : *a_counter;
}
}   // namespace f4m_1425ea5e0

// @f4 0x1425ea5e0
// ?Initialize@Configuration@bnet@@SAXXZ
namespace f4m_1425ea5f0 {
extern void* (*impl_Memory_s_allocator)(size_t);
class _FUN_1425e8f00 { public: _FUN_1425e8f00(); };
extern _FUN_1425e8f00* bnet_Configuration_m_instance;
void bnet_Configuration_Initialize() { bnet_Configuration_m_instance=new(impl_Memory_s_allocator(0xd520)) _FUN_1425e8f00; }
}   // namespace f4m_1425ea5f0

// @f4 0x1425ea630
// ?Insert@Configuration@bnet@@AEAAXPEAVConfigurationEntry@2@@Z
namespace f4m_1425ea640 {
class _1425e9f60_Holder
{
public:
    void ReserveAndCopy(uint64_t count);

    uint64_t* begin;
    uint64_t* end;
    uint64_t unk10;
    uint64_t slots[0x29];
};

class Collector
{
public:
    void bnet_Configuration_Insert(uint64_t value);

    uint8_t active;
    _1425e9f60_Holder holder;
};

void std_vector_push_back(_1425e9f60_Holder* holder, uint64_t* value);

void Collector::bnet_Configuration_Insert(uint64_t value)
{
    _1425e9f60_Holder* h = &holder;
    active = 1;
    if (h->begin == h->end) {
        uint64_t n = h->slots[0] + 1;
        if (n > 0x28)
            h->ReserveAndCopy(n);
        else {
            uint64_t* slot = &h->slots[n];
            if (slot)
                *slot = value;
            ++h->slots[0];
            return;
        }
    }
    std_vector_push_back(h, &value);
    h->slots[0] = h->end - h->begin;
}
}   // namespace f4m_1425ea640

// @f4 0x1425ea6b0
// ?IsSmallerFind@Configuration@bnet@@CA_NPEAVConfigurationEntry@2@PEBD@Z
namespace f4m_1425ea6c0 {
int impl_StringUtil_Compare(const void* first, const void* second);

// Answers whether the object's value (+0x80) orders before the other value (impl_StringUtil_Compare is negative).
bool bnet_Configuration_IsSmallerFind(const char* object, const void* other)
{
    return impl_StringUtil_Compare(*reinterpret_cast<void* const*>(object + 0x80), other) < 0;
}
}   // namespace f4m_1425ea6c0

// @f4 0x1425ea6d0
// ?IsSmallerSort@Configuration@bnet@@CA_NPEAVConfigurationEntry@2@0@Z
namespace f4m_1425ea6e0 {
struct FUN_1425ea6e0_Key;
int32_t impl_StringUtil_Compare(FUN_1425ea6e0_Key* a, FUN_1425ea6e0_Key* b);

struct FUN_1425ea6e0_Item
{
    uint8_t            unk00[0x80];
    FUN_1425ea6e0_Key* key; // 0x80
};

// Reasoned: orders items by key (0x80).
bool bnet_Configuration_IsSmallerSort(const FUN_1425ea6e0_Item* a, const FUN_1425ea6e0_Item* b)
{
    return impl_StringUtil_Compare(a->key, b->key) < 0;
}
}   // namespace f4m_1425ea6e0

// @f4 0x1425ea730
// ?New@?$ConfigurationEntryPool@VConfigurationEntryBoolean@bnet@@_N@bnet@@QEAAPEAVConfigurationEntryBoolean@2@PEBD_N@Z
namespace f4m_1425ea740 {
extern void impl_OneToManyObservable_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){impl_OneToManyObservable_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryBoolean:public ConfigurationEntry { public: bool value; ConfigurationEntryBoolean(const char* n,IDynamicVariableDeleter* d,bool v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryBoolean(){} };
}
bnet::ConfigurationEntryBoolean* bnet_ConfigurationEntryPool_New(bnet::IDynamicVariableDeleter* factory,const char* name,bool value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryBoolean(name,factory,value);
}
}   // namespace f4m_1425ea740

// @f4 0x1425ea7b0
// ?New@?$ConfigurationEntryPool@VConfigurationEntryFloat@bnet@@M@bnet@@QEAAPEAVConfigurationEntryFloat@2@PEBDM@Z
namespace f4m_1425ea7c0 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryFloat : public ConfigurationEntry
{
public:
    ConfigurationEntryFloat(void* name, void* owner, float value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryFloat();

    float value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory_1425ea7c0
{
public:
    virtual ~ConfigurationEntryFactory_1425ea7c0();
    ConfigurationEntryFloat* bnet_ConfigurationEntryPool_New_2(void* name, float value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryFloat* ConfigurationEntryFactory_1425ea7c0::bnet_ConfigurationEntryPool_New_2(void* name, float value)
{
    return new (allocator.Allocate()) ConfigurationEntryFloat(name, this, value);
}

}
}   // namespace f4m_1425ea7c0

// @f4 0x1425ea840
// ?New@?$ConfigurationEntryPool@VConfigurationEntryInteger@bnet@@H@bnet@@QEAAPEAVConfigurationEntryInteger@2@PEBDH@Z
namespace f4m_1425ea850 {
namespace bnet {

class ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntryBase_FUN_1425e8d60();
    virtual ~ConfigurationEntryBase_FUN_1425e8d60();

    char pad08[0x78];
};

class ConfigurationEntry : public ConfigurationEntryBase_FUN_1425e8d60
{
public:
    ConfigurationEntry(void* name, void* owner) : name(name), owner(owner) {}
    virtual ~ConfigurationEntry();

    void* name;     // 0x80
    void* owner;    // 0x88
};

class ConfigurationEntryInteger : public ConfigurationEntry
{
public:
    ConfigurationEntryInteger(void* name, void* owner, int value) : ConfigurationEntry(name, owner), value(value) {}
    virtual ~ConfigurationEntryInteger();

    int value;      // 0x90
};

class EntryAllocator
{
public:
    virtual void* Allocate();
};

class ConfigurationEntryFactory_1425ea850
{
public:
    virtual ~ConfigurationEntryFactory_1425ea850();
    ConfigurationEntryInteger* bnet_ConfigurationEntryPool_New_3(void* name, int value);

    EntryAllocator allocator;       // 0x08
};

ConfigurationEntryInteger* ConfigurationEntryFactory_1425ea850::bnet_ConfigurationEntryPool_New_3(void* name, int value)
{
    return new (allocator.Allocate()) ConfigurationEntryInteger(name, this, value);
}

}
}   // namespace f4m_1425ea850

// @f4 0x1425ea8c0
// ?New@?$ConfigurationEntryPool@VConfigurationEntryLong@bnet@@_J@bnet@@QEAAPEAVConfigurationEntryLong@2@PEBD_J@Z
namespace f4m_1425ea8d0 {
extern void impl_OneToManyObservable_ctor(void*);
namespace bnet {
class EntryAllocator { public: virtual void* Allocate(); };
class IDynamicVariableDeleter { public: virtual ~IDynamicVariableDeleter(); EntryAllocator allocator; };
class __declspec(novtable) ConfigurationEntryStorage { public:  unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; ConfigurationEntryStorage(){impl_OneToManyObservable_ctor(this);} virtual ~ConfigurationEntryStorage(); };
class __declspec(novtable) ConfigurationEntry:public ConfigurationEntryStorage { public: const char* name; IDynamicVariableDeleter* deleter; ConfigurationEntry(const char* n,IDynamicVariableDeleter* d):name(n),deleter(d){} virtual ~ConfigurationEntry(){} };
class ConfigurationEntryLong:public ConfigurationEntry { public: __int64 value; ConfigurationEntryLong(const char* n,IDynamicVariableDeleter* d,__int64 v):ConfigurationEntry(n,d),value(v){} virtual ~ConfigurationEntryLong(){} };
}
bnet::ConfigurationEntryLong* bnet_ConfigurationEntryPool_New_4(bnet::IDynamicVariableDeleter* factory,const char* name,__int64 value) {
 return new(factory->allocator.Allocate()) bnet::ConfigurationEntryLong(name,factory,value);
}
}   // namespace f4m_1425ea8d0

// @f4 0x1425ea940
// ?New@?$ConfigurationEntryPool@VConfigurationEntryString@bnet@@PEBD@bnet@@QEAAPEAVConfigurationEntryString@2@PEBD0@Z
namespace f4m_1425ea950 {
namespace bnet
{
class IDynamicVariableDeleter
{
};

struct ConfigurationEntryString
{
    ConfigurationEntryString(char* a, char const* b, IDynamicVariableDeleter* deleter);
};
}

struct Provider_1425ea950
{
    virtual void* allocate() { return nullptr; }
};

struct Pool_1425ea950
{
    uint64_t field0;
    Provider_1425ea950 provider; // allocation source at offset 8
};

// bnet::ConfigurationEntryPool<bnet::ConfigurationEntryString,char*>::New(char*, char*)  // src: PDB 1.10.155
bnet::ConfigurationEntryString* bnet_ConfigurationEntryPool_New_5(Pool_1425ea950* pool, char* a, char const* b)
{
    return new (pool->provider.allocate()) bnet::ConfigurationEntryString(a, b, (bnet::IDynamicVariableDeleter*)pool);
}
}   // namespace f4m_1425ea950

// @f4 0x1425ea9a0
// ?NotifyObservers@?$OneToManyObservable@VConfigurationEntry@bnet@@@_impl@bnet@@IEAAXXZ
namespace f4m_1425ea9b0 {
void impl_Mutex_lock(void* lock);
void impl_Mutex_unlock(void* lock);

struct LockHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t lock;
};

struct LockGuard {
    LockHolder* holder;

    explicit LockGuard(LockHolder* h) : holder(h) {
        if (holder) {
            impl_Mutex_lock(&holder->lock);
        }
    }

    ~LockGuard() {
        if (holder) {
            impl_Mutex_unlock(&holder->lock);
        }
    }
};

struct EventSender;

struct EventListener {
    virtual void v0();
    virtual void OnEvent(EventSender* sender);
};

struct EventSender {
    uint64_t unk00;
    EventListener** data;
    EventListener** inlineSentinel;
    uint64_t unk18;
    size_t count;
    EventListener* inlineBuf[10];
    LockHolder* lockHolder;

    EventListener** begin() {
        return (data != inlineSentinel) ? data : inlineBuf;
    }

    EventListener** end() {
        return (data != inlineSentinel) ? &data[count] : &inlineBuf[count];
    }

    void impl_OneToManyObservable_NotifyObservers();
};

// src: reasoned
void EventSender::impl_OneToManyObservable_NotifyObservers() {
    LockGuard guard(lockHolder);

    EventListener** it = begin();
    EventListener** endIt = end();
    for (; it != endIt; ++it) {
        (*it)->OnEvent(this);
    }
}
}   // namespace f4m_1425ea9b0

// @f4 0x1425eaa50
// ?OnObservableDestruction@?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@IEAAXXZ
namespace f4m_1425eaa60 {
extern "C" void impl_Mutex_lock(void* self);
extern "C" void impl_Mutex_unlock(void* self);

struct Cls_1425eaa60 {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

extern "C" void impl_OneToManyObserver_OnObservableDestruction(Cls_1425eaa60* self)
{
    void* p = self->ptr10;
    if (p != nullptr) {
        impl_Mutex_lock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
    self->ptr08 = nullptr;
    if (p != nullptr) {
        impl_Mutex_unlock(reinterpret_cast<uint8_t*>(p) + 0x10);
    }
}
}   // namespace f4m_1425eaa60

// @f4 0x1425eab00
// ?SetValue@ConfigurationEntryBoolean@bnet@@UEAA_N_N@Z
namespace f4m_1425eab10 {
extern "C" {
    void impl_OneToManyObservable_NotifyObservers(void* param);
}

struct FUN_1425eab10_Param {
    uint8_t unk00[0x90];
    uint8_t flag;
    uint8_t unk91[0x1F];
};

bool bnet_ConfigurationEntryBoolean_SetValue(FUN_1425eab10_Param* self, uint8_t param_dl)
{
    self->flag = param_dl;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eab10

// @f4 0x1425eab20
// ?SetValue@ConfigurationEntryFloat@bnet@@UEAA_NH@Z
namespace f4m_1425eab30 {
struct UnkStruct_1425eab30 {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void impl_OneToManyObservable_NotifyObservers(UnkStruct_1425eab30* self);
}

bool bnet_ConfigurationEntryFloat_SetValue(UnkStruct_1425eab30* self, int32_t param_edx)
{
    self->unk90 = (float)param_edx;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eab30

// @f4 0x1425eab40
// ?SetValue@ConfigurationEntryFloat@bnet@@UEAA_NM@Z
namespace f4m_1425eab50 {
struct UnkStruct_1425eab50 {
    uint8_t unk00[0x90];
    float unk90;
};

extern "C" {
    void impl_OneToManyObservable_NotifyObservers(UnkStruct_1425eab50* self);
}

bool bnet_ConfigurationEntryFloat_SetValue_2(UnkStruct_1425eab50* self, float param_xmm1)
{
    self->unk90 = param_xmm1;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eab50

// @f4 0x1425eab60
// ?SetValue@ConfigurationEntryFloat@bnet@@UEAA_N_J@Z
namespace f4m_1425eab70 {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void impl_OneToManyObservable_NotifyObservers(float);

unsigned char bnet_ConfigurationEntryFloat_SetValue_3(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->f90 = (float)((__int64)auiArg1);
	impl_OneToManyObservable_NotifyObservers((float)((__int64)auiArg1));
	return 1;
}
}   // namespace f4m_1425eab70

// @f4 0x1425eab80
// ?SetValue@ConfigurationEntryInteger@bnet@@UEAA_NH@Z
namespace f4m_1425eab90 {
extern "C" void impl_OneToManyObservable_NotifyObservers(void* self);

extern "C" bool bnet_ConfigurationEntryInteger_SetValue(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eab90

// @f4 0x1425eaba0
// ?SetValue@ConfigurationEntryInteger@bnet@@UEAA_NM@Z
namespace f4m_1425eabb0 {
extern "C" {
    void impl_OneToManyObservable_NotifyObservers(void* param_rcx);
}

struct FUN_1425eabb0_Struct {
    uint8_t unk00[0x90];
    int32_t val;
    uint8_t unk94[0x1c];
};

uint8_t bnet_ConfigurationEntryInteger_SetValue_2(FUN_1425eabb0_Struct* self, float param_xmm1)
{
    int32_t val = (int32_t)param_xmm1;
    self->val = val;

    impl_OneToManyObservable_NotifyObservers(self);

    return 1;
}
}   // namespace f4m_1425eabb0

// @f4 0x1425eabc0
// ?SetValue@ConfigurationEntryInteger@bnet@@UEAA_N_J@Z
namespace f4m_1425eabd0 {
extern "C" void impl_OneToManyObservable_NotifyObservers(void* self);

extern "C" bool bnet_ConfigurationEntryInteger_SetValue_3(void* self, uint32_t value)
{
    ((uint32_t*)((uint8_t*)self + 0x90))[0] = value;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eabd0

// @f4 0x1425eabe0
// ?SetValue@ConfigurationEntryLong@bnet@@UEAA_NH@Z
namespace f4m_1425eabf0 {
// Reasoned: stores a value (widened to 64 bits) and refreshes.
struct FUN_1425eabf0_Object
{
    void impl_OneToManyObservable_NotifyObservers(); // refreshes
    bool bnet_ConfigurationEntryLong_SetValue(int32_t value);

    uint8_t unk00[0x90];
    int64_t value; // 0x90
};

bool FUN_1425eabf0_Object::bnet_ConfigurationEntryLong_SetValue(int32_t v)
{
    value = v;
    impl_OneToManyObservable_NotifyObservers();
    return true;
}
}   // namespace f4m_1425eabf0

// @f4 0x1425eac00
// ?SetValue@ConfigurationEntryLong@bnet@@UEAA_NM@Z
namespace f4m_1425eac10 {
extern "C" {
    void impl_OneToManyObservable_NotifyObservers(void* param);
}

struct FUN_1425eac10_Struct {
    uint8_t unk00[0x90];
    int64_t val;
    uint8_t unk98[0x18];
};

uint8_t bnet_ConfigurationEntryLong_SetValue_2(FUN_1425eac10_Struct* self, float param_xmm1)
{
    int64_t val = (int64_t)param_xmm1;
    self->val = val;

    impl_OneToManyObservable_NotifyObservers(self);

    return 1;
}
}   // namespace f4m_1425eac10

// @f4 0x1425eac20
// ?SetValue@ConfigurationEntryLong@bnet@@UEAA_N_J@Z
namespace f4m_1425eac30 {
// bnet::_impl::OneToManyObservable<bnet::ConfigurationEntry>::NotifyObservers // src: PDB 1.10.155
void impl_OneToManyObservable_NotifyObservers(void* self);

// bnet::ConfigurationEntryLong // src: PDB 1.10.155
struct ConfigurationEntryLong
{
    char pad0[0x90];
    __int64 value;
};

// bnet::ConfigurationEntryLong::SetValue(__int64) // src: PDB 1.10.155
bool bnet_ConfigurationEntryLong_SetValue_3(ConfigurationEntryLong* self, __int64 value)
{
    self->value = value;
    impl_OneToManyObservable_NotifyObservers(self);
    return true;
}
}   // namespace f4m_1425eac30

// @f4 0x1425eac40
// ?SetValue@ConfigurationEntryString@bnet@@UEAA_NPEBD@Z
namespace f4m_1425eac50 {
struct Cursor_1425eac50;
void detail_FixedString_Append(Cursor_1425eac50* cursor);

// A read cursor over a buffer.
struct Cursor_1425eac50
{
    void Rewind()
    {
        unk18 = NULL;
        unk20 = false;
        range.Reset();
        detail_FixedString_Append(this);
    }

    // The buffer and the read position in it.
    struct Range
    {
        void Reset() { current = begin; }
        void* begin;   // 0x00
        void* current; // 0x08
    } range;
    void* unk10;
    void* unk18;   // 0x18
    bool  unk20;   // 0x20
};

struct Object_1425eac50;
void impl_OneToManyObservable_NotifyObservers(Object_1425eac50* object);

struct Object_1425eac50
{
    bool bnet_ConfigurationEntryString_SetValue();

    uint8_t          unk00[0x90];
    Cursor_1425eac50 cursor; // 0x90
};

bool Object_1425eac50::bnet_ConfigurationEntryString_SetValue()
{
    cursor.Rewind();
    impl_OneToManyObservable_NotifyObservers(this);
    return true;
}
}   // namespace f4m_1425eac50

// @f4 0x1425eac80
// ?SetVariable@Configuration@bnet@@QEAAXPEBD0@Z
namespace f4m_1425eac90 {
#undef NDEBUG

namespace bnet
{
class IDynamicVariableDeleter
{
public:
    virtual void Delete(void* apVariable);
};

class ConfigurationEntry
{
public:
    virtual ~ConfigurationEntry();
    virtual bool SetValue(const char* apValue);
};

class ConfigurationEntryString : public ConfigurationEntry
{
public:
    ConfigurationEntryString(char* apName, const char* apValue, IDynamicVariableDeleter* apDeleter);
};

class ConfigurationEntryAllocator
{
public:
    virtual void* Allocate();
    virtual void Free(void* apEntry);
};

template <class T, class V>
class ConfigurationEntryPool : public IDynamicVariableDeleter
{
public:
    T* Create(const char* apName, V aValue)
    {
        return new (kAllocator.Allocate()) T(const_cast<char*>(apName), aValue, this);
    }

    ConfigurationEntryAllocator kAllocator;
};

class Configuration
{
public:
    ConfigurationEntry* FindEntry(const char* apName);
    void bnet_Configuration_Insert(ConfigurationEntry* apEntry);
    void SetVariable(const char* apName, const char* apValue);

    char cUnk0000[0x7f08];
    ConfigurationEntryPool<ConfigurationEntryString, const char*> kStringPool;
};

// src: PDB symbol ?SetVariable@Configuration@bnet@@QEAAXPEBD0@Z; assert string "src\configuration\Configuration.cpp"
void Configuration::SetVariable(const char* apName, const char* apValue)
{
    ConfigurationEntry* pEntry = FindEntry(apName);
    if (pEntry)
    {
        bool success = pEntry->SetValue(apValue);
#line 86 "src\\configuration\\Configuration.cpp"
        assert(success && "type conversion not supported!");
    }
    else
    {
        bnet_Configuration_Insert(kStringPool.Create(apName, apValue));
    }
}
}
}   // namespace f4m_1425eac90

// @f4 0x1425ead30
// ?SetVariable@Configuration@bnet@@QEAAXPEBDH@Z
namespace f4m_1425ead40 {
extern const wchar_t DAT_14304bb40[];
extern const wchar_t DAT_14304ba00[];

class ValueSlot {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool SetValue(uint32_t value);
};

struct SlotKey;
struct NewSlot;

struct SlotFactory {
    NewSlot* bnet_ConfigurationEntryPool_New_3(const SlotKey* key, uint32_t value);
};

struct SlotRegistry {
    void bnet_Configuration_SetVariable(const SlotKey* key, uint32_t value);
    ValueSlot* bnet_Configuration_Find(const SlotKey* key);
    void bnet_Configuration_Insert(NewSlot* slot);

    uint8_t unk00[0x168];
    SlotFactory factory;
};

// Sets the slot for key to value, creating the slot when it does not exist.
void SlotRegistry::bnet_Configuration_SetVariable(const SlotKey* key, uint32_t value) {
    ValueSlot* slot = bnet_Configuration_Find(key);
    if (slot) {
        if (!slot->SetValue(value)) {
            _wassert(DAT_14304bb40, DAT_14304ba00, 0x2c);
        }
    } else {
        bnet_Configuration_Insert(factory.bnet_ConfigurationEntryPool_New_3(key, value));
    }
}
}   // namespace f4m_1425ead40

// @f4 0x1425eadc0
// ?SetVariable@Configuration@bnet@@QEAAXPEBDM@Z
namespace f4m_1425eadd0 {
namespace bnet
{
    // src: RTTI (class bnet::ConfigurationEntry)
    class ConfigurationEntry
    {
    public:
        virtual ~ConfigurationEntry();
        virtual int GetType() const;                 // reasoned: slot 1
        virtual bool SetValue(float value);          // slot 2 (ConfigurationEntryFloat stores the value and returns true)
    };

    // src: RTTI (class bnet::ConfigurationEntryFloat)
    class ConfigurationEntryFloat : public ConfigurationEntry
    {
    };

    // src: RTTI (class bnet::ConfigurationEntryPool<ConfigurationEntryFloat, float>)
    template <class Entry, class Value>
    class ConfigurationEntryPool
    {
    public:
        // Takes an entry from the pool and builds it with the name and value.
        Entry* bnet_ConfigurationEntryPool_New_2(char* name, Value value);
    };

    // The configuration: a table of named entries (src\configuration\Configuration.cpp, string in the exe).
    class Configuration
    {
    public:
        // Looks an entry up by name.
        ConfigurationEntry* bnet_Configuration_Find(char* name);
        // Appends an entry to the table.
        void bnet_Configuration_Insert(ConfigurationEntry* entry);

        void SetFloat(char* name, float value);

        char pad0[0x4038];
        ConfigurationEntryPool<ConfigurationEntryFloat, float> FloatPool;   // 0x4038
    };

    // src: reasoned (sets a float entry, creating it from the float pool when missing; assert text in the exe)
    void Configuration::SetFloat(char* name, float value)
    {
        ConfigurationEntry* entry = bnet_Configuration_Find(name);
        if (entry)
        {
            bool success = entry->SetValue(value);
            // The original source position of this check (src\configuration\Configuration.cpp, line 64; strings in the exe).
#line 64 "src\\configuration\\Configuration.cpp"
            assert(success && "type conversion not supported!");
        }
        else
        {
            bnet_Configuration_Insert(FloatPool.bnet_ConfigurationEntryPool_New_2(name, value));
        }
    }
}
}   // namespace f4m_1425eadd0

// @f4 0x1425eae50
// ?SetVariable@Configuration@bnet@@QEAAXPEBD_J@Z
namespace f4m_1425eae60 {
extern "C" void* bnet_Configuration_Find(void* self);
extern "C" void* bnet_ConfigurationEntryPool_New_4(void* self, void* a, void* b);
extern "C" void bnet_Configuration_Insert(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* expr, const wchar_t* file, unsigned line);
extern "C" const wchar_t DAT_14304bb40;
extern "C" const wchar_t DAT_14304ba00;

struct Cls_1425eae60 {
    uint8_t unk00[0x20d0];
};

extern "C" void bnet_Configuration_SetVariable_2(Cls_1425eae60* self, void* a, void* b)
{
    void* obj = bnet_Configuration_Find(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, void*)>(vtbl[3])(obj, b);
        if (!r) {
            _wassert(&DAT_14304bb40, &DAT_14304ba00, 0x36);
        }
        return;
    }
    void* r = bnet_ConfigurationEntryPool_New_4(reinterpret_cast<uint8_t*>(self) + 0x20d0, a, b);
    bnet_Configuration_Insert(self, r);
}
}   // namespace f4m_1425eae60

// @f4 0x1425eaee0
// ?SetVariable@Configuration@bnet@@QEAAXPEBD_N@Z
namespace f4m_1425eaef0 {
extern "C" void* bnet_Configuration_Find(void* self);
extern "C" void* bnet_ConfigurationEntryPool_New(void* self, void* a, uint8_t b);
extern "C" void bnet_Configuration_Insert(void* self, void* a);
extern "C" __declspec(dllimport) void __cdecl _wassert(const wchar_t* msg, const wchar_t* file, unsigned line);
extern "C" const wchar_t DAT_14304bb40;
extern "C" const wchar_t DAT_14304ba00;
extern "C" void* imp_wassert;

struct Cls_1425eaef0 {
    uint8_t unk00[0x5fa0];
    uint8_t unk5fa0[0x10];
};

extern "C" void bnet_Configuration_SetVariable_3(Cls_1425eaef0* self, void* a, uint8_t b)
{
    void* obj = bnet_Configuration_Find(self);
    if (obj != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(obj);
        bool r = reinterpret_cast<bool(*)(void*, uint8_t)>(vtbl[5])(obj, b);
        if (!r) {
            _wassert(&DAT_14304bb40, &DAT_14304ba00, 0x4b);
        }
        return;
    }
    void* v = bnet_ConfigurationEntryPool_New(&self->unk5fa0, a, b);
    bnet_Configuration_Insert(self, v);
}
}   // namespace f4m_1425eaef0

// @f4 0x1425eafa0
// ?Terminate@Configuration@bnet@@SAXXZ
namespace f4m_1425eafb0 {
struct ConfigurationEntry;
struct Configuration;

void bnet_Configuration_dtor(Configuration* self);
extern void (*DAT_1465a34c0)(void*);
extern Configuration* bnet_Configuration_m_instance;

// src: reasoned - per-entry callback interface reached through ConfigurationEntry::m_callback.
struct EntryCallback
{
    virtual void OnTerminate(ConfigurationEntry* entry);
};

// src: PDB 1.10.155 bnet::ConfigurationEntry
struct ConfigurationEntry
{
    char m_unknown[0x88];       // +0x00
    EntryCallback* m_callback;  // +0x88
};

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::ConfigurationEntry *, 40, 1, bnet::_impl::StdAllocator<bnet::ConfigurationEntry *>>
struct ConfigurationEntries
{
    ConfigurationEntry** m_first;       // +0x00 first element of the Dynamic block
    ConfigurationEntry** m_last;        // +0x08 one past the last live element of the Dynamic block
    ConfigurationEntry** m_capacityEnd; // +0x10 end of the Dynamic block
    unsigned __int64 m_count;           // +0x18 number of live entries
    ConfigurationEntry* m_fixed[40];    // +0x20 inline storage, used while no Dynamic block exists

    ConfigurationEntry** begin()
    {
        if (m_first == m_last)
            return m_fixed;
        return m_first;
    }

    ConfigurationEntry** end()
    {
        if (m_first != m_last)
            return m_first + m_count;
        return m_fixed + m_count;
    }
};

// src: PDB 1.10.155 bnet::Configuration
struct Configuration
{
    void** m_vtable;                 // +0x00
    ConfigurationEntries m_entries;  // +0x08

    void Terminate();
};

// src: PDB 1.10.155 bnet::Configuration::Terminate(void)
void Configuration::Terminate()
{
    ConfigurationEntry** it = bnet_Configuration_m_instance->m_entries.begin();
    ConfigurationEntry** last = bnet_Configuration_m_instance->m_entries.end();

    for (; it != last; ++it)
    {
        ConfigurationEntry* entry = *it;
        entry->m_callback->OnTerminate(entry);
    }

    Configuration* configuration = bnet_Configuration_m_instance;
    if (configuration)
    {
        bnet_Configuration_dtor(configuration);
        DAT_1465a34c0(configuration);
    }
}
}   // namespace f4m_1425eafb0

// @f4 0x1425eb0f0
// ?_Reallocate@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425eb100 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*impl_Memory_s_allocator)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)impl_Memory_s_allocator(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** std_Uninit_move(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_1425eb100

// @f4 0x1425eb180
// ?_Reserve@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425eb190 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        std_vector_Reallocate(vec, cap);
    }
}
}   // namespace f4m_1425eb190

// @f4 0x1425eb210
// ?_Tidy@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@IEAAXXZ
namespace f4m_1425eb220 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425eb220

// @f4 0x1425eb240
// ?_Tidy@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1425eb250 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void std_vector_Tidy_2(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425eb250

// @f4 0x1425eb280
// ?_Xlen@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1425eb290 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425eb290

// @f4 0x1425eb5b0
// ?push_back@?$FixedVector@PEAVConfigurationEntry@bnet@@$0CI@$00V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBQEAVConfigurationEntry@3@@Z
namespace f4m_1425eb5c0 {
extern void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t newCap);
extern void std_vector_push_back(void* self, const uint64_t* val);

void impl_FixedVector_push_back(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x28) {
            impl_FixedVector_CopyStaticToDynamic(self, nextCount);
            std_vector_push_back(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1425eb5c0

// @f4 0x1425eb630
// ?push_back@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@QEAAX$$QEAPEAVConfigurationEntry@bnet@@@Z
namespace f4m_1425eb640 {
struct ListedItem;

// std::vector<ListedItem*>; the member below is its push_back (VS2012 <vector>).
struct ItemPointerVector : std::vector<ListedItem*>
{
    void std_vector_push_back_2(ListedItem* const& value);
};

void std_vector_Reserve(ItemPointerVector* vector, size_t count);

// push_back(value): handles value aliasing an element by re-reading it after the storage may have moved.
void ItemPointerVector::std_vector_push_back_2(ListedItem* const& value)
{
    if (_Inside(&value))
    {
        size_type index = &value - this->_Myfirst;
        if (this->_Mylast == this->_Myend)
            std_vector_Reserve(this, 1);
        this->_Getal().construct(this->_Mylast, this->_Myfirst[index]);
        ++this->_Mylast;
    }
    else
    {
        if (this->_Mylast == this->_Myend)
            std_vector_Reserve(this, 1);
        this->_Getal().construct(this->_Mylast, value);
        ++this->_Mylast;
    }
}
}   // namespace f4m_1425eb640

// @f4 0x1425eb6c0
// ?push_back@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@QEAAXAEBQEAVConfigurationEntry@bnet@@@Z
namespace f4m_1425eb6d0 {
struct Item_1425eb6d0;

// A vector of pointers laid out as the standard library's (first, last, end).
struct Vector_1425eb6d0
{
    void std_vector_push_back(Item_1425eb6d0* const& value);
    void std_vector_Reserve(uint64_t count); // reserves room for count more items

    Item_1425eb6d0** first; // 0x00
    Item_1425eb6d0** last;  // 0x08
    Item_1425eb6d0** end;   // 0x10
};

// push_back: the value may live inside the vector itself, so it is copied by index after growing.
void Vector_1425eb6d0::std_vector_push_back(Item_1425eb6d0* const& value)
{
    if (&value < last && first <= &value)
    {
        uint64_t index = &value - first;
        if (last == end)
        {
            std_vector_Reserve(1);
        }
        if (last)
        {
            new (last) Item_1425eb6d0*(first[index]);
        }
        ++last;
    }
    else
    {
        if (last == end)
        {
            std_vector_Reserve(1);
        }
        if (last)
        {
            new (last) Item_1425eb6d0*(value);
        }
        ++last;
    }
}
}   // namespace f4m_1425eb6d0

// @f4 0x1425eb750
// ?reserve@?$vector@PEAVConfigurationEntry@bnet@@V?$StdAllocator@PEAVConfigurationEntry@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1425eb760 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1425eb760
