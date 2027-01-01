#include "f4_common.h"
#include "MemoryManager.h"
#include <vector>
#include <algorithm>
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdexcept>
#include <new>
#include <list>
#include <utility>
#include <xutility>
#include <stdlib.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1402714b0
// NVFlex::setupTimer   timer.cpp:40
namespace f4m_1402714c0 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(long long* lpFrequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* lpPerformanceCount);
extern "C" double DAT_142c68010;
extern "C" long long NVFlex_win_ticks_per_sec;
extern "C" long long NVFlex_win_PerformanceTimerStart;
extern "C" double NVFlex_win_msecs_per_tick;

extern "C" void NVFlex_setupTimer()
{
    QueryPerformanceFrequency(&NVFlex_win_ticks_per_sec);
    QueryPerformanceCounter(&NVFlex_win_PerformanceTimerStart);
    double freq = static_cast<double>(NVFlex_win_ticks_per_sec);
    double result = DAT_142c68010 / freq;
    float f = static_cast<float>(result);
    NVFlex_win_msecs_per_tick = static_cast<double>(f);
}
}   // namespace f4m_1402714c0

// @f4 0x140271500
// NVFlex::getTimeDouble   timer.cpp:48
namespace f4m_140271510 {
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(int64_t* frequency);
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(int64_t* count);

extern bool NVFlex_timerInitialized;           // timer initialised
extern int64_t NVFlex_win_ticks_per_sec;        // counter frequency
extern double NVFlex_win_msecs_per_tick;         // seconds per counter tick
extern int64_t NVFlex_win_PerformanceTimerStart;        // counter value at initialisation
extern const double DAT_142c68010;   // 1.0

// Seconds elapsed since the first call, from the high-resolution performance counter.
double NVFlex_getTimeDouble()
{
    if (!NVFlex_timerInitialized)
    {
        NVFlex_timerInitialized = true;
        QueryPerformanceFrequency(&NVFlex_win_ticks_per_sec);
        QueryPerformanceCounter(&NVFlex_win_PerformanceTimerStart);
        NVFlex_win_msecs_per_tick = static_cast<float>(DAT_142c68010 / static_cast<double>(NVFlex_win_ticks_per_sec));
    }
    int64_t now;
    QueryPerformanceCounter(&now);
    return static_cast<double>(now - NVFlex_win_PerformanceTimerStart) * NVFlex_win_msecs_per_tick;
}
}   // namespace f4m_140271510

// @f4 0x1402715d0
// <lambda_b2b9f7d5d4fd6da7da96844ea68a3696>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402715e0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_b2b9f7d5_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402715e0

// @f4 0x140271650
// <lambda_77986f5c6ad66c50d7cb0566190d4ad2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140271660 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_77986f5c_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140271660

// @f4 0x1402716e0
// <lambda_6a5ec10bcdb4ff8524df8100c9421995>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402716f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6a5ec10b_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402716f0

// @f4 0x140271730
// <lambda_6a5ec10bcdb4ff8524df8100c9421995>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140271740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6a5ec10b(ManagedObject* const& object)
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
}   // namespace f4m_140271740

// @f4 0x1402717b0
// <lambda_e6da2d7ad0273cdacd5f1d917af22aa8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402717c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_e6da2d7a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402717c0

// @f4 0x1402717d0
// <lambda_e6da2d7ad0273cdacd5f1d917af22aa8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402717e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e6da2d7a(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402717e0

// @f4 0x140271840
// std::_Adjust_heap<char const * *,__int64,char const *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2571
namespace f4m_140271850 {
void std_Adjust_heap(const char** strings, ptrdiff_t hole, ptrdiff_t count, const char* const& value)
{
    const ptrdiff_t top = hole;
    ptrdiff_t rightChild = 2 * hole + 2;
    for (; rightChild < count; rightChild = 2 * rightChild + 2)
    {
        if (strcmp(strings[rightChild], strings[rightChild - 1]) < 0)
            --rightChild;
        strings[hole] = strings[rightChild];
        hole = rightChild;
    }

    if (rightChild == count)
    {
        strings[hole] = strings[count - 1];
        hole = count - 1;
    }

    for (ptrdiff_t parent = (hole - 1) / 2; top < hole; parent = (hole - 1) / 2)
    {
        if (strcmp(strings[parent], value) >= 0)
            break;
        strings[hole] = strings[parent];
        hole = parent;
    }

    strings[hole] = value;
}
}   // namespace f4m_140271850

// @f4 0x140271940
// std::_Allocate<char const *>   xmemory0:22
namespace f4m_140271950 {
// std_Allocate: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140271950 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140271950(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

Item_140271950* std_Allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140271950) < a_count ||
               (block = HeapAllocate_140271950(a_count * sizeof(Item_140271950))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140271950*>(block);
}
}   // namespace f4m_140271950

// @f4 0x1402719e0
// std::_Insertion_sort1<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar,char const *>   algorithm:3710
namespace f4m_1402719f0 {
struct compCharStar
{
	bool operator()(char const* a, char const* b) const
	{
		return strcmp(a, b) < 0;
	}
};

// src: PC_PDB_2019 0x1402719f0
template void std::_Insertion_sort1<char const**, compCharStar, char const*>(char const**, char const**, compCharStar, char const**);
}   // namespace f4m_1402719f0

// @f4 0x140271b10
// std::_Insertion_sort<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:3736
namespace f4m_140271b20 {
struct CompCharStar_140271b20 {};
extern void std_Insertion_sort1(const char** first, const char** last, CompCharStar_140271b20 predicate, const char*);

void std_Insertion_sort(const char** first, const char** last, CompCharStar_140271b20 predicate)
{
    std_Insertion_sort1(first, last, predicate, 0);
}
}   // namespace f4m_140271b20

// @f4 0x140271b30
// std::_Make_heap<char const * *,__int64,char const *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2664
namespace f4m_140271b40 {
// std::_Make_heap over const char*, sifting timer names with a strcmp comparator.
void std_Make_heap(const char** first, const char** last, __int64* formal)	// src: PDB 1.10.155
{
	(void)formal;
	__int64 bottom = last - first;
	for (__int64 hole = bottom / 2; hole > 0; )
	{
		--hole;
		const char* value = first[hole];

		__int64 top = hole;
		__int64 second = hole;
		__int64 idx = 2 * hole + 2;
		for (; idx < bottom; idx = 2 * idx + 2)
		{
			if (strcmp(first[idx], first[idx - 1]) < 0)
				--idx;
			first[second] = first[idx];
			second = idx;
		}
		if (idx == bottom)
		{
			first[second] = first[bottom - 1];
			second = bottom - 1;
		}

		for (__int64 parent = (second - 1) / 2;
			top < second && strcmp(first[parent], value) < 0;
			parent = (second - 1) / 2)
		{
			first[second] = first[parent];
			second = parent;
		}
		first[second] = value;
	}
}
}   // namespace f4m_140271b40

// @f4 0x140271c70
// std::_Med3<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:3743
namespace f4m_140271c80 {
// Median-of-three C-string helper matching std::_Med3 with strcmp comparator.
void std_Med3(const char** first, const char** mid, const char** last)
{
    if (strcmp(*mid, *first) < 0)
    {
        const char* tmp = *mid;
        *mid = *first;
        *first = tmp;
    }
    if (strcmp(*last, *mid) < 0)
    {
        const char* tmp = *last;
        *last = *mid;
        *mid = tmp;
        if (strcmp(*mid, *first) < 0)
        {
            const char* tmp2 = *mid;
            *mid = *first;
            *first = tmp2;
        }
    }
}
}   // namespace f4m_140271c80

// @f4 0x140271d40
// std::_Median<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:3757
namespace f4m_140271d50 {
// src: reasoned name unknown; kept as the placeholder.
// Median-of-nine pivot selection for sorting C strings (the standard library's _Median shape).

struct CStringLess140271d50
{
    bool caseSensitive;
};

void std_Med3(const char** first, const char** mid, const char** last, CStringLess140271d50 pred);

void std_Median(const char** first, const char** mid, const char** last, CStringLess140271d50 pred)
{
    CStringLess140271d50 local = pred;
    if (40 < last - first)
    {
        size_t step = (last - first + 1) / 8;
        std_Med3(first, first + step, first + 2 * step, local);
        std_Med3(mid - step, mid, mid + step, local);
        std_Med3(last - 2 * step, last - step, last, local);
        std_Med3(first + step, mid, last - step, local);
    }
    else
    {
        std_Med3(first, mid, last, local);
    }
}
}   // namespace f4m_140271d50

// @f4 0x140271e40
// std::_Move_backward<char const * *,char const * *>   xutility:2592
namespace f4m_140271e50 {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward_140271e50(const uint64_t* first, const uint64_t* last, uint64_t* destEnd)
{
    return std::copy_backward(first, last, destEnd);
}
}   // namespace f4m_140271e50

// @f4 0x140271e70
// std::_Move_backward<char const * *,char const * *>   xutility:2581
namespace f4m_140271e80 {
// src: copies eight-byte entries and returns the start of the destination range.
uint64_t* CopyEntriesBackward_140271e80(const uint64_t* first, const uint64_t* last, uint64_t* destEnd)
{
    return std::copy_backward(first, last, destEnd);
}
}   // namespace f4m_140271e80

// @f4 0x140271ea0
// std::_Pop_heap<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2616
namespace f4m_140271eb0 {
uint64_t std_Adjust_heap(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t std_Pop_heap(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 - 0x8);
    outputValue1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2 - 0x8) = value3;
    const uint64_t callResult1 = std_Adjust_heap(arg1, 0, static_cast<uint64_t>((static_cast<int64_t>(((arg2 - arg1) - 8)) >> 3)), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint8_t>(arg3));
    return callResult1;
}
}   // namespace f4m_140271eb0

// @f4 0x140271ee0
// std::_Pop_heap<char const * *,__int64,char const *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2597
namespace f4m_140271ef0 {
// The by-value flag argument.  src: reasoned name
struct Flag
{
    uint8_t v;   // +0x00
};

// Sorts the range with the comparator and reports a flag.  src: reasoned name
extern "C" void std_Adjust_heap(uint64_t* begin, int64_t start, int64_t count, void* cmp, uint8_t flag);

// Copies the first element to the output and sorts the range.  src: reasoned name
void std_Pop_heap_2(uint64_t* begin, uint64_t* end, uint64_t* out, void* cmp, Flag flag)
{
    *out = *begin;
    std_Adjust_heap(begin, 0, end - begin, cmp, flag.v);
}
}   // namespace f4m_140271ef0

// @f4 0x140271f10
// std::_Pop_heap_0<char const * *,char const *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2607
namespace f4m_140271f20 {
extern void std_Adjust_heap(void*, int, int64_t, void*, uint8_t);

void std_Pop_heap_0(uint64_t* p1, uint64_t* p2, uint8_t flag)
{
    uint64_t hdr = p2[-1];
    p2[-1] = p1[0];
    int64_t cnt = ((char*)p2 - (char*)p1 - 8) >> 3;
    std_Adjust_heap(p1, 0, cnt, &hdr, flag);
}
}   // namespace f4m_140271f20

// @f4 0x140271f60
// std::_Push_heap<char const * *,__int64,char const *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2461
namespace f4m_140271f70 {
// Max-heap upward sift helper matching std::_Push_heap with strcmp comparator.
void std_Push_heap(const char** first, __int64 hole, __int64 top, const char*&& val)
{
    for (__int64 idx = (hole - 1) / 2; top < hole && strcmp(first[idx], val) < 0; idx = (hole - 1) / 2)
    {
        first[hole] = first[idx];
        hole = idx;
    }
    first[hole] = val;
}
}   // namespace f4m_140271f70

// @f4 0x140272010
// std::_Sort<char const * *,__int64,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:3833
namespace f4m_140272020 {
struct Comp
{
    unsigned char m0;
};

struct Object
{
    const char** first;
    const char** second;
};

void std_Insertion_sort1(const char**, const char**, Comp, const char***);
void std_Make_heap(const char**, const char**, Comp, __int64*, const char***);
void std_Sort_heap(const char**, const char**, Comp);
Object std_Unguarded_partition(const char**, const char**, Comp);

void std_Sort(const char** _First, const char** _Last, __int64 _Ideal, Comp _Pred)
{
    __int64 _Count = _Last - _First;
    for (; 32 < _Count && 0 < _Ideal; _Count = _Last - _First)
    {
        Object _Mid = std_Unguarded_partition(_First, _Last, _Pred);
        _Ideal /= 2;
        _Ideal += _Ideal / 2;

        if (_Mid.first - _First < _Last - _Mid.second)
        {
            std_Sort(_First, _Mid.first, _Ideal, _Pred);
            _First = _Mid.second;
        }
        else
        {
            std_Sort(_Mid.second, _Last, _Ideal, _Pred);
            _Last = _Mid.first;
        }
    }
    if (32 < _Count)
    {
        if (1 < _Last - _First)
        {
            std_Make_heap(_First, _Last, _Pred, 0, 0);
        }
        std_Sort_heap(_First, _Last, _Pred);
    }
    else if (1 < _Count)
    {
        std_Insertion_sort1(_First, _Last, _Pred, 0);
    }
}
}   // namespace f4m_140272020

// @f4 0x1402722c0
// std::vector<char const *,std::allocator<char const *> >::_Umove<char const * *>   vector:1557
namespace f4m_1402722d0 {
// src: moves a range of eight-byte entries and returns the end of the destination range.
uint64_t* CopyEntryRange(void*, const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_1402722d0

// @f4 0x1402725d0
// std::_Uninit_move<char const *,char const *,char const *>   xmemory:458
namespace f4m_1402725e0 {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward_1402725e0(const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_1402725e0

// @f4 0x140272600
// std::_Uninitialized_move<char const * *,char const * *,std::_Wrap_alloc<std::allocator<char const *> > >   xmemory:471
namespace f4m_140272610 {
// src: moves eight-byte entries and returns the end of the copied range.
uint64_t* CopyEntriesForward_140272610(const uint64_t* first, const uint64_t* last, uint64_t* destination)
{
    size_t count = last - first;
    uint64_t* copied = static_cast<uint64_t*>(memmove(destination, first, count * sizeof(*first)));
    return copied + count;
}
}   // namespace f4m_140272610

// @f4 0x1402726e0
// std::make_heap<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2678
namespace f4m_1402726f0 {
void std_Make_heap(void* first, void* last, void* extra, uint64_t flags, uint64_t options);

void std_make_heap(uint8_t* first, uint8_t* last, void* extra)
{
    int64_t count = (last - first) & ~7;
    if (count > 8)
        std_Make_heap(first, last, extra, 0, 0);
}
}   // namespace f4m_1402726f0

// @f4 0x140272710
// std::sort<std::_Vector_iterator<std::_Vector_val<std::_Simple_types<char const *> > >,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:3865
namespace f4m_140272720 {
struct Elem_140272720 { void* p; };

// Empty comparison functor passed by value (std::sort style predicate).
struct Less_140272720 {
    bool operator()(const Elem_140272720& a, const Elem_140272720& b) const;
};

void std_Sort(Elem_140272720* first, Elem_140272720* last, int64_t count, Less_140272720 pred);

void std_sort(Elem_140272720* first, Elem_140272720* last, Less_140272720 pred)
{
    std_Sort(first, last, last - first, pred);
}
}   // namespace f4m_140272720

// @f4 0x140272730
// std::sort_heap<char const * *,`NVFlex::printTimerInfo'::`6'::compCharStar>   algorithm:2714
namespace f4m_140272740 {
// std_sort_heap: a sort entry point: passes the range and the (empty) comparison object on to std_Sort_heap. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_140272740 {
};

void std_Sort_heap(void* a_first, void* a_last, Less_140272740 a_pred);

void std_sort_heap(void* a_first, void* a_last, Less_140272740 a_pred)
{
    std_Sort_heap(a_first, a_last, a_pred);
}
}   // namespace f4m_140272740

// @f4 0x140272760
// std::_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<double,double> > > >::_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<d   list:706
namespace f4m_140272770 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode_140272770
{
	ListNode_140272770* m_next;  // 00
	ListNode_140272770* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List_140272770
{
	ListNode_140272770* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List_140272770* std_List_alloc_ctor();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List_140272770* List_140272770::std_List_alloc_ctor()
{
	m_head = 0;
	m_size = 0;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ListNode_140272770* node = static_cast<ListNode_140272770*>(DAT_1438cc980.Allocate(sizeof(ListNode_140272770), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode_140272770*(node);
	m_head = node;
	return this;
}
}   // namespace f4m_140272770

// @f4 0x1402727d0
// std::_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >::_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >   list:829
namespace f4m_1402727e0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A node of a doubly linked list with a 16-byte value.
struct ListNode_140272770
{
	ListNode_140272770* m_next;  // 00
	ListNode_140272770* m_prev;  // 08
	void*               m_value0; // 10
	void*               m_value1; // 18
};

// A doubly linked list laid out as the runtime's list (head sentinel, size), its nodes from the game's memory manager.
struct List_1402727e0
{
	ListNode_140272770* m_head;  // 00
	unsigned __int64    m_size;  // 08

	List_1402727e0* std_List_buy_ctor();
};

// Constructs an empty list: a head sentinel linked to itself, bought from the memory manager (set up first if needed).
List_1402727e0* List_1402727e0::std_List_buy_ctor()
{
	m_head = 0;
	m_size = 0;
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	ListNode_140272770* node = static_cast<ListNode_140272770*>(DAT_1438cc980.Allocate(sizeof(ListNode_140272770), 0, false));
	if (!node)
		std::_Xbad_alloc();
	node->m_next = node;
	new (&node->m_prev) ListNode_140272770*(node);
	m_head = node;
	return this;
}
}   // namespace f4m_1402727e0

// @f4 0x140272850
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>   xtree:1071
namespace f4m_140272860 {
struct Object
{
    void* unknown000;
    void* unknown008;
};

void* std_Tree_alloc_Buyheadnode(Object* object);

Object* std_Tree_ctor(Object* object)
{
    object->unknown000 = nullptr;
    object->unknown008 = nullptr;
    object->unknown000 = std_Tree_alloc_Buyheadnode(object);
    return object;
}
}   // namespace f4m_140272860

// @f4 0x140272880
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Tree<std::_Tmap_traits<char const   xtree:1071
namespace f4m_140272890 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272890

// @f4 0x1402728b0
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > > >::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * cons   xtree:776
namespace f4m_1402728c0 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_alloc_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402728c0

// @f4 0x1402728e0
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > > >::_Tree_alloc<0,std::_Tree_base   xtree:776
namespace f4m_1402728f0 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_alloc_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402728f0

// @f4 0x140272910
// std::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > >::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,   xtree:893
namespace f4m_140272920 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_buy_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272920

// @f4 0x140272940
// std::_Tree_buy<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::_Tree_buy<std::pair<char const * const,std::pair<long,dou   xtree:893
namespace f4m_140272950 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_buy_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272950

// @f4 0x140272970
// std::_Tree_comp<0,std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Tree_comp<0,std::_Tmap_traits<char const *,double,std::less   xtree:1007
namespace f4m_140272980 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_Tree_comp_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272980

// @f4 0x1402729a0
// std::_Tree_comp<0,std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Tree_comp<0,std::_Tmap_tra   xtree:1007
namespace f4m_1402729b0 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_Tree_comp_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_1402729b0

// @f4 0x140272aa0
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >   list:899
namespace f4m_140272ab0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc(void);
}

extern unsigned char DAT_1438cc980[];   // MemoryManager allocation buffer for the node allocator
extern unsigned DAT_1438cce00;          // the buffer's initialization fence

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155

// One list node holding a pair of doubles.  // src: PDB 1.10.155
struct ListNode
{
    ListNode* next;
    ListNode* prev;
    double first;
    double second;
};

// The list object: head node plus element count.  // src: PDB 1.10.155
struct DoubleList
{
    ListNode* head;
    unsigned __int64 size;
};

// Builds an empty list: allocates the head node from the memory manager and
// points its links at itself.  // src: PDB 1.10.155
DoubleList* std_list_ctor(DoubleList* self)
{
    self->head = nullptr;
    self->size = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    ListNode* node = (ListNode*)MemoryManager_Allocate(DAT_1438cc980, sizeof(ListNode), 0, false);
    if (node == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    node->next = node;
    ListNode** link = &node->prev;
    if (link != nullptr)
        *link = node;
    self->head = node;
    return self;
}
}   // namespace f4m_140272ab0

// @f4 0x140272b10
// std::map<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> > >::map<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * cons   map:92
namespace f4m_140272b20 {
void* std_Tree_alloc_Buyheadnode(void*);

void* std_map_ctor(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272b20

// @f4 0x140272b40
// std::map<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::map<char const *,std::pair<long,double>,std::less<char co   map:92
namespace f4m_140272b50 {
void* std_Tree_alloc_Buyheadnode_2(void*);

void* std_map_ctor_2(void* apArg1)
{
    *(void**)((uint8_t*)apArg1 + 0) = nullptr;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    void* result = std_Tree_alloc_Buyheadnode_2(apArg1);
    *(void**)apArg1 = result;
    return apArg1;
}
}   // namespace f4m_140272b50

// @f4 0x140272b90
// std::_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<double,double> > > >::~_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<   list:712
namespace f4m_140272ba0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_alloc_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272ba0

// @f4 0x140272bd0
// std::_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >::~_List_buy<std::pair<double,double>,std::allocator<std::pair<double,double> > >
namespace f4m_140272be0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_buy_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272be0

// @f4 0x140272c10
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::~_Tree<std::_Tmap_traits<char const *,double,std::less<char const *   xtree:1188
namespace f4m_140272c20 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272c20

// @f4 0x140272c70
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::~_Tree<std::_Tmap_traits<char cons   xtree:1188
namespace f4m_140272c80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_2(ListNode* firstNode, ListNode* lastNode);
};

void* std_Tree_dtor_2(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_2(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272c80

// @f4 0x140272cd0
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > > >::~_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * con   xtree:782
namespace f4m_140272ce0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272ce0

// @f4 0x140272d10
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > > >::~_Tree_alloc<0,std::_Tree_bas   xtree:782
namespace f4m_140272d20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_dtor_2(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272d20

// @f4 0x140272d50
// std::_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > >::~_Tree_buy<std::pair<char const * const,double>,std::allocator<std::pair<char const * const
namespace f4m_140272d60 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272d60

// @f4 0x140272d90
// std::_Tree_buy<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::~_Tree_buy<std::pair<char const * const,std::pair<long,do
namespace f4m_140272da0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_buy_dtor_2(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272da0

// @f4 0x140272dd0
// std::_Tree_comp<0,std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::~_Tree_comp<0,std::_Tmap_traits<char const *,double,std::les
namespace f4m_140272de0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272de0

// @f4 0x140272e10
// std::_Tree_comp<0,std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::~_Tree_comp<0,std::_Tmap_tr
namespace f4m_140272e20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_comp_dtor_2(void* const* storage)
{
    void* block = *storage;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140272e20

// @f4 0x140272e50
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::~list<std::pair<double,double>,std::allocator<std::pair<double,double> > >   list:1091
namespace f4m_140272e60 {
struct MemoryManager;
struct ListNode;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseListNode(ListNode* node)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}

struct LinkedList
{
    ListNode* sentinel;
    size_t count;

    void std_list_clear();
    void std_list_dtor();
};

void LinkedList::std_list_dtor()
{
    std_list_clear();
    ReleaseListNode(sentinel);
}
}   // namespace f4m_140272e60

// @f4 0x140272ea0
// std::map<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> > >::~map<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * con
namespace f4m_140272eb0 {
extern "C" void std_Tree_erase(void* self, void* value, void* field, void* node);
extern "C" void MemoryManager_UpdateInitState(void* manager, void* state);
extern "C" void MemoryManager_Deallocate(void* manager, void* object, bool unk);

extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

// The node held by the owner.  src: reasoned name
struct Node
{
    void* m_pField00;  // 0x00
};

// The owner being destroyed.  src: reasoned name
struct Owner
{
    Node* m_pField00;  // 0x00
};

// src: reasoned name — finishes the operation and frees the node.
void std_map_dtor(Owner* self)
{
    Node* node = self->m_pField00;
    {
        void* value;
        std_Tree_erase(self, &value, node->m_pField00, node);
    }

    Node* object = self->m_pField00;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(DAT_1438cc980, object, false);
}
}   // namespace f4m_140272eb0

// @f4 0x140272f00
// std::map<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > > >::~map<char const *,std::pair<long,double>,std::less<char c
namespace f4m_140272f10 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct ListNode {
    ListNode* next;
};

struct ListIter {
    ListNode* ptr;
    ListIter(ListNode* p) : ptr(p) {}
};

struct ListHead {
    ListNode* first;
    ListIter std_Tree_erase_2(ListNode* firstNode, ListNode* lastNode);
};

void* std_map_dtor_2(ListHead* head)
{
    ListNode* node = head->first;
    head->std_Tree_erase_2(node->next, node);
    node = head->first;
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return MemoryManager_Deallocate(&DAT_1438cc980, node, 0);
}
}   // namespace f4m_140272f10

// @f4 0x140272f60
// std::vector<char const *,std::allocator<char const *> >::~vector<char const *,std::allocator<char const *> >   vector:899
namespace f4m_140272f70 {
struct Self {
    void* p0;
    void* p8;
    void* p10;
};

struct Cache;

extern void* DAT_142c176f8;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);

// Releases the held entry through the cache, then clears the slot.
void std_vector_dtor(Self* self)
{
    if (self->p0) {
        ((void (*)(Self*))DAT_142c176f8)(self);
        void* entry = self->p0;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, entry, 0);
        self->p0 = 0;
        self->p8 = 0;
        self->p10 = 0;
    }
}
}   // namespace f4m_140272f70

// @f4 0x140273260
// std::_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<double,double> > > >::_Buyheadnode   list:772
namespace f4m_140273270 {
// The build's STL exception model: with exceptions off, <list>'s _Buynode0 has
// no EH state and the inliner folds it into _Buyheadnode (the target body).
#define _HAS_EXCEPTIONS 0


// Bethesda's memory-manager front end for operator new (inlined into the
// target; this is its out-of-line body).  src: PC_PDB_2019 0x1400030d0
extern "C" void MemoryManager_UpdateInitState(char* apMemoryManager, int* apiState);
extern "C" void* MemoryManager_Allocate(char* apMemoryManager, uint64_t auiSize,
                               unsigned int auiFlags, bool abFlag);
extern "C" char DAT_1438cc980[];   // memory-manager singleton storage
extern "C" int DAT_1438cce00;      // its initialization state

inline void* operator new(size_t auiSize)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(DAT_1438cc980, auiSize, 0, false);
}

// std::list<std::pair<double,double>>'s allocator base.
// src: PC_PDB_2019 0x140273270 (std::_List_alloc<0,...>::_Buyheadnode)
typedef std::pair<double, double> PairDD;
typedef std::_List_base_types<PairDD, std::allocator<PairDD> > TypesDD;
typedef std::_List_alloc<false, TypesDD> AllocDD;
typedef AllocDD::_Nodeptr (AllocDD::*BuyFn)();

// Taking the address emits _Buyheadnode out of line; the checker selects it as
// the one 86-byte COMDAT function.
BuyFn g_pBuyHeadnode = &AllocDD::_Buyheadnode;
}   // namespace f4m_140273270

// @f4 0x140273330
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > > >::_Buyheadnode   xtree:841
namespace f4m_140273340 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t*,int*);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, int alignment, int flags);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_140273340 {
    void* unk00;                
    void* unk08;                
    void* unk10;                
    uint8_t unk18;
    uint8_t unk18_hi;             
};

static inline void linkSelf_140273340(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

Node_140273340* std_Tree_alloc_Buyheadnode_2()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, (int*)&DAT_1438cce00);

    Node_140273340* node = static_cast<Node_140273340*>(MemoryManager_Allocate(&DAT_1438cc980, 0x38, 0, 0));
    if (!node)
        std::_Xbad_alloc();

    linkSelf_140273340(&node->unk00, node);
    linkSelf_140273340(&node->unk08, node);
    linkSelf_140273340(&node->unk10, node);
    node->unk18 = 0x1; node->unk18_hi = 0x1;
    return node;
}
}   // namespace f4m_140273340

// @f4 0x1402733c0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Erase   xtree:2060
namespace f4m_1402733d0 {
struct OrderedTree;

struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    uint8_t color;
    bool isSentinel;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

inline void FreeTreeNode(TreeNode* node)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
}

void std_Tree_Erase(OrderedTree* tree, TreeNode* root)
{
    for (TreeNode* node = root; !node->isSentinel; root = node)
    {
        std_Tree_Erase(tree, node->right);
        node = node->left;
        FreeTreeNode(root);
    }
}
}   // namespace f4m_1402733d0

// @f4 0x140273440
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Erase   xtree:2060
namespace f4m_140273450 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct TreeNode_140273450
{
    TreeNode_140273450* left;     // 0x00
    TreeNode_140273450* parent;   // 0x08
    TreeNode_140273450* right;    // 0x10
    char color;                   // 0x18
    char isNil;                   // 0x19
};

struct Tree_140273450
{
    void std_Tree_Erase_2(TreeNode_140273450* root);
};

// Frees the subtree rooted at root (right subtrees recursively, then walking left).
void Tree_140273450::std_Tree_Erase_2(TreeNode_140273450* root)
{
    for (TreeNode_140273450* node = root; !node->isNil; root = node)
    {
        std_Tree_Erase_2(node->right);
        node = node->left;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, root, false);
    }
}
}   // namespace f4m_140273450

// @f4 0x1402734c0
// std::_List_alloc<0,std::_List_base_types<std::pair<double,double>,std::allocator<std::pair<double,double> > > >::_Freeheadnode   list:777
namespace f4m_1402734d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_List_alloc_Freeheadnode(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402734d0

// @f4 0x140273500
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,double>,std::allocator<std::pair<char const * const,double> > > >::_Freeheadnode   xtree:862
namespace f4m_140273510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273510

// @f4 0x140273540
// std::_Tree_alloc<0,std::_Tree_base_types<std::pair<char const * const,std::pair<long,double> >,std::allocator<std::pair<char const * const,std::pair<long,double> > > > >::_Freeheadnode   xtree:862
namespace f4m_140273550 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Tree_alloc_Freeheadnode_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273550

// @f4 0x140273600
// std::vector<char const *,std::allocator<char const *> >::_Reallocate   vector:1500
namespace f4m_140273610 {
namespace std {
    struct __declspec(dllimport) _Container_base0 {
        void _Orphan_all();
    };
    __declspec(dllimport, noreturn) void _Xbad_alloc(void);
    template <class T> class allocator;
    template <class T, class A> class vector;
}

class MemoryManager {
    friend class std::vector<char const*, std::allocator<char const*> >;
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
public:
    void* Allocate(unsigned __int64 bytes, unsigned int align, bool clear);
    void Deallocate(void* block, bool aligned);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

namespace std {
    template <class T, class A> class vector : public _Container_base0 {
    protected:
        void _Reallocate(unsigned __int64 count);
    public:
        char* first_;
        char* last_;
        char* end_;
    };
}

// src: PC_PDB_2019 0x140273610
void std::vector<char const*, std::allocator<char const*> >::_Reallocate(unsigned __int64 count)
{
    MemoryManager* manager = reinterpret_cast<MemoryManager*>(DAT_1438cc980);

    char const** fresh = nullptr;
    if (count != 0) {
        if (count <= 0x1fffffffffffffffull) {
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            fresh = static_cast<char const**>(manager->Allocate(count * 8, 0, false));
        }
        if (!fresh)
            std::_Xbad_alloc();
    }

    size_t oldBytes = (size_t)(last_ - first_);
    memmove(fresh, first_, oldBytes & ~(size_t)7);

    char* oldFirst = first_;
    ptrdiff_t oldCount = (last_ - first_) >> 3;
    if (oldFirst) {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        manager->Deallocate(oldFirst, false);
    }

    _Orphan_all();
    end_ = reinterpret_cast<char*>(fresh + count);
    first_ = reinterpret_cast<char*>(fresh);
    last_ = reinterpret_cast<char*>(fresh + oldCount);
}
}   // namespace f4m_140273610

// @f4 0x140273710
// std::vector<char const *,std::allocator<char const *> >::_Reserve   vector:1525
namespace f4m_140273720 {
// The engine's vector of eight-byte elements: first, last and end.
// src: reasoned STL vector layout
struct OctetVector {
    void** first;   // +0x00
    void** last;    // +0x08
    void** end;     // +0x10

    size_t unusedCapacity() const { return (size_t)(end - last); }
    size_t size() const { return (size_t)(last - first); }
    size_t capacity() const { return (size_t)(end - first); }
    size_t maxSize() const { return 0x1fffffffffffffff; }

    // Grows by half or at least to the requested count.
    size_t growTo(size_t count) const
    {
        size_t grown = capacity();
        grown = maxSize() - grown / 2 < grown ? 0 : grown + grown / 2;
        if (grown < count)
            grown = count;
        return grown;
    }
};

void std_vector_Reallocate(OctetVector* self, size_t capacity);

namespace std {
__declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char*);
}

// The STL's length-error text, addressed by its placeholder.  src: STRING
extern "C" char DAT_142c67f50[];

// Makes room for the given number of extra elements, reallocating when the
// vector has to grow.  src: reasoned STL member
void std_vector_Reserve(OctetVector* self, size_t count)
{
    if (self->unusedCapacity() < count) {
        if (self->maxSize() - self->size() < count)
            std::_Xlength_error(DAT_142c67f50);

        return std_vector_Reallocate(self, self->growTo(self->size() + count));
    }
}
}   // namespace f4m_140273720

// @f4 0x1402737a0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::_Tidy   xtree:2215
namespace f4m_1402737b0 {
struct TreeContainer;
struct TreeNode;

// A node position in the tree.  src: reasoned name
struct TreeIterator
{
    TreeNode* m_pNode;  // 0x00
};

// Erases the node range [first, last) and stores the following position in
// result.  src: reasoned name
extern "C" TreeIterator* std_Tree_erase(TreeContainer* self, TreeIterator* result,
                                       TreeNode* first, TreeNode* last);

// One red-black tree node.  src: reasoned name
struct TreeNode
{
    TreeNode* m_pLeft;         // 0x00
    uint8_t m_auRemainder[0x19];
};

// The tree, whose header node anchors the node chain.  src: reasoned name
struct TreeContainer
{
    TreeNode* m_pHead;  // 0x00
};

// src: reasoned name — erases every node in the tree.
void std_Tree_Tidy(TreeContainer* self)
{
    TreeIterator next;
    TreeNode* head = self->m_pHead;
    std_Tree_erase(self, &next, head->m_pLeft, head);
}
}   // namespace f4m_1402737b0

// @f4 0x1402737c0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::_Tidy   xtree:2215
namespace f4m_1402737d0 {
// Stand-in for the intrusive node type shared with std_Tree_erase_2.
struct ListNode {
    ListNode* link;   // +0x00
};

// Stand-in for the owner object; its first member is the list head.
struct ListOwner {
    ListNode* head;   // +0x00
};

void std_Tree_erase_2(ListOwner* owner, ListNode** result, ListNode* node, ListNode* head);

void std_Tree_Tidy_2(ListOwner* owner) {
    ListNode* head = owner->head;
    ListNode* node = head->link;
    ListNode* result;
    std_Tree_erase_2(owner, &result, node, head);
}
}   // namespace f4m_1402737d0

// @f4 0x1402737f0
// std::vector<char const *,std::allocator<char const *> >::_Tidy   vector:1535
namespace f4m_140273800 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);

extern "C" void* DAT_142c176f8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Container_140273800 {
    void* data;
    void* unk08;
    void* unk10;
};

extern "C" void std_vector_Tidy(Container_140273800* self)
{
    if (self->data == nullptr) {
        return;
    }
    ((void(*)(void*))DAT_142c176f8)(self);
    void* ptr = self->data;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
    self->data = nullptr;
    self->unk08 = nullptr;
    self->unk10 = nullptr;
}
}   // namespace f4m_140273800

// @f4 0x140273880
// std::vector<char const *,std::allocator<char const *> >::_Xlen   vector:1666
namespace f4m_140273890 {
// src: the executable passes "vector<T> too long" to the Visual C++ runtime.
void ReportVectorLengthError()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_140273890

// @f4 0x1402738a0
// std::_Wrap_alloc<std::allocator<char const *> >::allocate   xmemory0:875
namespace f4m_1402738b0 {
// std_Wrap_alloc_allocate: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_1402738b0 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_1402738b0(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_1402738b0 {
    Item_1402738b0* std_Wrap_alloc_allocate(size_t a_count);
};

Item_1402738b0* Allocator_1402738b0::std_Wrap_alloc_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_1402738b0) < a_count ||
               (block = HeapAllocate_1402738b0(a_count * sizeof(Item_1402738b0))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_1402738b0*>(block);
}
}   // namespace f4m_1402738b0

// @f4 0x140273910
// std::allocator<char const *>::allocate   xmemory0:590
namespace f4m_140273920 {
// std_allocator_allocate: allocates room for a_count 8-byte items from the engine heap; throws bad_alloc when the size
// overflows or the heap has no room, returns null for a count of zero.
// src: reasoned (the shape of an STL allocator's allocate over the engine heap)

extern MemoryManager DAT_1438cc980;  // the heap
extern int32_t DAT_1438cce00;        // the heap start-up state: 2 once it is ready
void MemoryManager_UpdateInitState(MemoryManager* a_heap, int32_t* a_state);  // starts the heap on first use

struct Item_140273920 {
    uint64_t unk00;  // 00
};

// The engine's allocation: start the heap if needed, then take the block from it.
inline void* HeapAllocate_140273920(size_t a_size)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980.Allocate(a_size, 0, false);
}

// The allocator object; this function does not use it.
struct Allocator_140273920 {
    Item_140273920* std_allocator_allocate(size_t a_count);
};

Item_140273920* Allocator_140273920::std_allocator_allocate(size_t a_count)
{
    void* block = 0;
    if (a_count == 0) {
    } else if (static_cast<size_t>(-1) / sizeof(Item_140273920) < a_count ||
               (block = HeapAllocate_140273920(a_count * sizeof(Item_140273920))) == 0) {
        std::_Xbad_alloc();
    }
    return static_cast<Item_140273920*>(block);
}
}   // namespace f4m_140273920

// @f4 0x1402739a0
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::clear   xtree:1532
namespace f4m_1402739b0 {
extern "C" void std_Tree_Erase(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear(List_1402739b0* self)
{
    void* node = self->head;
    std_Tree_Erase(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_1402739b0

// @f4 0x1402739e0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::clear   xtree:1532
namespace f4m_1402739f0 {
extern "C" void std_Tree_Erase_2(void* self, void* node);

struct List_1402739b0 {
    void* head;
    uint64_t count;
};

extern "C" void std_Tree_clear_2(List_1402739b0* self)
{
    void* node = self->head;
    std_Tree_Erase_2(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(node) + 8));
    void* head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 8) = head;
    head = self->head;
    *reinterpret_cast<void**>(head) = head;
    head = self->head;
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(head) + 0x10) = head;
    self->count = 0;
}
}   // namespace f4m_1402739f0

// @f4 0x140273a20
// std::list<std::pair<double,double>,std::allocator<std::pair<double,double> > >::clear   list:1470
namespace f4m_140273a30 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void std_list_clear(int64_t *argument1)

{
  int64_t *destination1;
  int64_t *value2;
  
  destination1 = (int64_t *)*argument1;
  value2 = (int64_t *)*destination1;
  *destination1 = (int64_t)destination1;
  *(int64_t *)(*argument1 + 8) = *argument1;
  argument1[1] = 0;
  if (value2 != (int64_t *)*argument1) {
    do {
      destination1 = (int64_t *)*value2;
      if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
      value2 = destination1;
    } while (destination1 != (int64_t *)*argument1);
  }
  return;
}
}   // namespace f4m_140273a30

// @f4 0x140273ab0
// std::_Wrap_alloc<std::allocator<char const *> >::deallocate   xmemory0:886
namespace f4m_140273ac0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_Wrap_alloc_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273ac0

// @f4 0x140273af0
// std::allocator<char const *>::deallocate   xmemory0:585
namespace f4m_140273b00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void std_allocator_deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140273b00

// @f4 0x140273b40
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::erase   xtree:1508
namespace f4m_140273b50 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase(TreeNode* node);
    TreeIterator std_Tree_erase_3(TreeIterator position);
    TreeIterator std_Tree_erase(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_3(first++);
    return first;
}
}   // namespace f4m_140273b50

// @f4 0x140273c40
// std::_Tree<std::_Tmap_traits<char const *,double,std::less<char const *>,std::allocator<std::pair<char const * const,double> >,0> >::erase   xtree:1323
namespace f4m_140273c50 {
namespace std {__declspec(dllimport) __declspec(noreturn) void _Xout_of_range(const char*);}
extern const char DAT_142c67fd8[];
extern int DAT_1438cce00;
struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};
extern Allocator DAT_1438cc980;
struct EraseNode{EraseNode* _Left;EraseNode* _Parent;EraseNode* _Right;char _Color;char _Isnil;};
template<class T> void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree{
 typedef EraseNode* _Nodeptr;
 EraseNode* _Myhead;size_t _Mysize;
 enum {_Red,_Black};
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }

 struct const_iterator {
  _Nodeptr _Ptr;
  const_iterator():_Ptr(0){} const_iterator(_Nodeptr p,const EraseTree*):_Ptr(p){}
  _Nodeptr _Mynode()const{return _Ptr;}
  void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{_Nodeptr p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}
 };
 struct iterator:const_iterator{iterator(_Nodeptr p,const EraseTree* t):const_iterator(p,t){}};
 iterator _Make_iter(const_iterator p)const{return iterator(p._Ptr,this);}
 void std_Tree_Lrotate(_Nodeptr);void std_Tree_Rrotate(_Nodeptr);
 iterator std_Tree_erase_3(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_3(const_iterator _Where)

{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))
        std::_Xout_of_range(DAT_142c67fd8);
    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase
    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed
    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)
    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))
        _Fixnode = _Right(_Pnode);  // must stitch up right subtree
    else if (_Isnil(_Right(_Pnode)))
        _Fixnode = _Left(_Pnode);  // must stitch up left subtree
    else
    {                               // two subtrees, must lift successor node to replace erased
        _Pnode = _Where._Mynode();  // _Pnode is successor node
        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree
    }

    if (_Pnode == _Erasednode)
    {  // at most one subtree, relink it
        _Fixnodeparent = _Parent(_Erasednode);
        if (!_Isnil(_Fixnode))
            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)
            _Root() = _Fixnode;  // link down from root
        else if (_Left(_Fixnodeparent) == _Erasednode)
            _Left(_Fixnodeparent) = _Fixnode;  // link down to left
        else
            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)
            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node
                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)
            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node
                                        : _Max(_Fixnode);  // largest in relinked subtree
    }
    else
    {                                          // erased has two subtrees, _Pnode is successor to erased
        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up
        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))
            _Fixnodeparent = _Pnode;  // successor is next to erased
        else
        {                                      // successor further down, link in place of erased
            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's
            if (!_Isnil(_Fixnode))
                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up
            _Left(_Fixnodeparent) = _Fixnode;        // link fix down
            _Right(_Pnode) = _Right(_Erasednode);    // link successor down
            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up
        }

        if (_Root() == _Erasednode)
            _Root() = _Pnode;  // link down from root
        else if (_Left(_Parent(_Erasednode)) == _Erasednode)
            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left
        else
            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up
        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it
    }

    if (_Color(_Erasednode) == _Black)
    {  // erasing black link, must recolor/rebalance tree
        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))
            if (_Fixnode == _Left(_Fixnodeparent))
            {  // fixup left subtree
                _Pnode = _Right(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from right subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Lrotate(_Fixnodeparent);
                    _Pnode = _Right(_Fixnodeparent);
                }

                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)
                {  // redden right subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange right subtree
                    if (_Color(_Right(_Pnode)) == _Black)
                    {  // rotate red up from left sub-subtree
                        _Color(_Left(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Rrotate(_Pnode);
                        _Pnode = _Right(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Right(_Pnode)) = _Black;
                    std_Tree_Lrotate(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }
            else
            {  // fixup right subtree
                _Pnode = _Left(_Fixnodeparent);
                if (_Color(_Pnode) == _Red)
                {  // rotate red up from left subtree
                    _Color(_Pnode) = _Black;
                    _Color(_Fixnodeparent) = _Red;
                    std_Tree_Rrotate(_Fixnodeparent);
                    _Pnode = _Left(_Fixnodeparent);
                }
                if (_Isnil(_Pnode))
                    _Fixnode = _Fixnodeparent;  // shouldn't happen
                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)
                {  // redden left subtree with black children
                    _Color(_Pnode) = _Red;
                    _Fixnode = _Fixnodeparent;
                }
                else
                {  // must rearrange left subtree
                    if (_Color(_Left(_Pnode)) == _Black)
                    {  // rotate red up from right sub-subtree
                        _Color(_Right(_Pnode)) = _Black;
                        _Color(_Pnode) = _Red;
                        std_Tree_Lrotate(_Pnode);
                        _Pnode = _Left(_Fixnodeparent);
                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);
                    _Color(_Fixnodeparent) = _Black;
                    _Color(_Left(_Pnode)) = _Black;
                    std_Tree_Rrotate(_Fixnodeparent);
                    break;  // tree now recolored/rebalanced
                }
            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black
    }

    if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
    DAT_1438cc980.MemoryManager_Deallocate(_Erasednode,false);

    if (0 < _Mysize)
        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator
}
}   // namespace f4m_140273c50

// @f4 0x140273fb0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::erase   xtree:1508
namespace f4m_140273fc0 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void std_Tree_Erase_2(TreeNode* node);
    TreeIterator std_Tree_erase_4(TreeIterator position);
    TreeIterator std_Tree_erase_2(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::std_Tree_erase_2(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        std_Tree_Erase_2(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_4(first++);
    return first;
}
}   // namespace f4m_140273fc0

// @f4 0x1402740b0
// std::_Tree<std::_Tmap_traits<char const *,std::pair<long,double>,std::less<char const *>,std::allocator<std::pair<char const * const,std::pair<long,double> > >,0> >::erase   xtree:1323
namespace f4m_1402740c0 {
// Reference: FNV idvspline_ob1_variant.cpp; target red-black layout and wide-string payload cleanup.
extern void (*DAT_145b67280)(void*);
inline void FreeTreeMemory(void* p){if(DAT_145b67280)DAT_145b67280(p);else free(p);}
struct String {union {wchar_t buffer[8];wchar_t* pointer;};size_t size,capacity;};
struct EraseNode {EraseNode *_Left,*_Parent,*_Right;char _Color,_Isnil;unsigned short field1a;unsigned int field1c;};
template<class T> inline void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
extern MemoryManager DAT_1438cc980;extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager*,int*);
struct EraseTree {typedef EraseNode* _Nodeptr;EraseNode* _Myhead;size_t _Mysize;
    enum
    {
        _Red,
        _Black
    };
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }
struct const_iterator {_Nodeptr _Ptr;_Nodeptr _Mynode()const{return _Ptr;} void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{EraseNode* p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}};
struct iterator {_Nodeptr _Ptr;iterator(_Nodeptr p):_Ptr(p){}};
iterator _Make_iter(const_iterator where)const {return iterator(where._Ptr);}
void std_Tree_Lrotate_2(_Nodeptr);void std_Tree_Rrotate_2(_Nodeptr);
iterator std_Tree_erase_4(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_4(const_iterator _Where)
{  // erase element at _Where



    if (_Isnil(_Where._Mynode()))

        std::_Xout_of_range("invalid map/set<T> iterator");

    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase

    _Where.Increment();                       // save successor iterator for return



    _Nodeptr _Fixnode;        // the node to recolor as needed

    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)

    _Nodeptr _Pnode = _Erasednode;



    if (_Isnil(_Left(_Pnode)))

        _Fixnode = _Right(_Pnode);  // must stitch up right subtree

    else if (_Isnil(_Right(_Pnode)))

        _Fixnode = _Left(_Pnode);  // must stitch up left subtree

    else

    {                               // two subtrees, must lift successor node to replace erased

        _Pnode = _Where._Mynode();  // _Pnode is successor node

        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree

    }



    if (_Pnode == _Erasednode)

    {  // at most one subtree, relink it

        _Fixnodeparent = _Parent(_Erasednode);

        if (!_Isnil(_Fixnode))

            _Parent(_Fixnode) = _Fixnodeparent;  // link up



        if (_Root() == _Erasednode)

            _Root() = _Fixnode;  // link down from root

        else if (_Left(_Fixnodeparent) == _Erasednode)

            _Left(_Fixnodeparent) = _Fixnode;  // link down to left

        else

            _Right(_Fixnodeparent) = _Fixnode;  // link down to right



        if (_Lmost() == _Erasednode)

            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node

                                        : _Min(_Fixnode);  // smallest in relinked subtree



        if (_Rmost() == _Erasednode)

            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node

                                        : _Max(_Fixnode);  // largest in relinked subtree

    }

    else

    {                                          // erased has two subtrees, _Pnode is successor to erased

        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up

        _Left(_Pnode) = _Left(_Erasednode);    // link successor down



        if (_Pnode == _Right(_Erasednode))

            _Fixnodeparent = _Pnode;  // successor is next to erased

        else

        {                                      // successor further down, link in place of erased

            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's

            if (!_Isnil(_Fixnode))

                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up

            _Left(_Fixnodeparent) = _Fixnode;        // link fix down

            _Right(_Pnode) = _Right(_Erasednode);    // link successor down

            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up

        }



        if (_Root() == _Erasednode)

            _Root() = _Pnode;  // link down from root

        else if (_Left(_Parent(_Erasednode)) == _Erasednode)

            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left

        else

            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right



        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up

        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it

    }



    if (_Color(_Erasednode) == _Black)

    {  // erasing black link, must recolor/rebalance tree

        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))

            if (_Fixnode == _Left(_Fixnodeparent))

            {  // fixup left subtree

                _Pnode = _Right(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from right subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Lrotate_2(_Fixnodeparent);

                    _Pnode = _Right(_Fixnodeparent);

                }



                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)

                {  // redden right subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange right subtree

                    if (_Color(_Right(_Pnode)) == _Black)

                    {  // rotate red up from left sub-subtree

                        _Color(_Left(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Rrotate_2(_Pnode);

                        _Pnode = _Right(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Right(_Pnode)) = _Black;

                    std_Tree_Lrotate_2(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

            else

            {  // fixup right subtree

                _Pnode = _Left(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from left subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Rrotate_2(_Fixnodeparent);

                    _Pnode = _Left(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)

                {  // redden left subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange left subtree

                    if (_Color(_Left(_Pnode)) == _Black)

                    {  // rotate red up from right sub-subtree

                        _Color(_Right(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Lrotate_2(_Pnode);

                        _Pnode = _Left(_Fixnodeparent);

                    }



                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Left(_Pnode)) = _Black;

                    std_Tree_Rrotate_2(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }



        _Color(_Fixnode) = _Black;  // ensure stopping node is black

    }



    if(DAT_1438cce00!=2)MemoryManager_UpdateInitState(&DAT_1438cc980,&DAT_1438cce00);
    DAT_1438cc980.Deallocate(_Erasednode,false);

    if (0 < _Mysize)

        --_Mysize;



    return (_Make_iter(_Where));  // return successor iterator

}
}   // namespace f4m_1402740c0

// @f4 0x140274460
// std::vector<char const *,std::allocator<char const *> >::push_back   vector:1184
namespace f4m_140274470 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_140274470

// @f4 0x1429be360
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429be370 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429be370

// @f4 0x1429be370
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429be380 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429be380

// @f4 0x1429be380
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429be390 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429be390

// @f4 0x1429be390
// NVFlex::`dynamic initializer for 'timeStack''   timer.cpp:30
namespace f4m_1429be3a0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void std_Wrap_alloc_ctor(void* object);
void NVFlex_destroy_timeStack();

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_1429be3a0 {
    Node_1429be3a0* left;
    Node_1429be3a0* right;
};

extern Node_1429be3a0* volatile NVFlex_timeStack;

static inline void setSelfPointer_1429be3a0(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

void NVFlex_init_timeStack()
{
    {
        uint64_t allocator1;
        std_Wrap_alloc_ctor(&allocator1);
    }

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    Node_1429be3a0* node = (Node_1429be3a0*)MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    if (!node)
        std::_Xbad_alloc();

    {
        uint64_t allocator2;
        std_Wrap_alloc_ctor(&allocator2);
    }

    (&node->left)[0] = node;

    {
        uint64_t allocator3;
        std_Wrap_alloc_ctor(&allocator3);
    }

    setSelfPointer_1429be3a0((void**)&node->right, node);

    NVFlex_timeStack = node;
    atexit(NVFlex_destroy_timeStack);
}
}   // namespace f4m_1429be3a0

// @f4 0x1429be420
// NVFlex::`dynamic initializer for 'timings''   timer.cpp:28
namespace f4m_1429be430 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void std_Wrap_alloc_ctor_2(void* object);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xbad_alloc();
}

struct Node_1429be430 {
    Node_1429be430* unk00;               
    Node_1429be430* unk08;               
    Node_1429be430* unk10;               
    uint8_t unk18;
    uint8_t unk18_hi;                      
};

extern Node_1429be430* volatile NVFlex_timings;

typedef void (*Callback_1429be430)();
void NVFlex_destroy_timings();
void atexit_f(Callback_1429be430 callback);

static inline void setSelfPointer_1429be430(void** slot, void* self)
{
    if (slot)
        *slot = self;
}

static __forceinline void Help_1()
{
    uint64_t local4;
    std_Wrap_alloc_ctor_2(&local4);
}

void NVFlex_init_timings()
{
    {
      __declspec(align(16)) uint64_t local1;
    
      std_Wrap_alloc_ctor_2(&local1);
    }

    if (DAT_1438cce00 != 0x2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    {
      Node_1429be430* node = (Node_1429be430*)MemoryManager_Allocate(&DAT_1438cc980, 0x30, 0, false);
      if (!node)
          std::_Xbad_alloc();
      {

      uint64_t local2;
      std_Wrap_alloc_ctor_2(&local2);
      }
      (&node->unk00)[0] = node;

    
      __declspec(align(16)) uint64_t local3;
      std_Wrap_alloc_ctor_2(&local3);
      setSelfPointer_1429be430((void**)&node->unk08, node);

      {
          int64_t local4;
          std_Wrap_alloc_ctor_2(&local4);
      }
      setSelfPointer_1429be430((void**)&node->unk10, node);

      node->unk18 = 1; node->unk18_hi = 0x1;
      NVFlex_timings = node;
    }
    atexit_f(NVFlex_destroy_timings);
}
}   // namespace f4m_1429be430

// @f4 0x1429be4d0
// NVFlex::`dynamic initializer for 'timingsCountAndLast''   timer.cpp:29
namespace f4m_1429be4e0 {
// src: PC_PDB_2019 0x1429be4e0

extern "C" void atexit_f(void (*)(void));
extern "C" void NVFlex_destroy_timingsCountAndLast();

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t a_size, unsigned int a_alignment, bool a_aligned);

protected:
    static void UpdateInitState(char* a_buffer, unsigned int* a_initFence);
};

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();

    template <typename T1, typename T2>
    struct pair {
        T1 first;
        T2 second;
    };

    template <typename T_Value, typename T_VoidPtr>
    struct _Tree_node {
        _Tree_node* _Left;
        _Tree_node* _Parent;
        _Tree_node* _Right;
        char _Color;
        char _Isnil;
        T_Value _Myval;
        uint64_t _Unk30;
    };

    template <typename T>
    class allocator {
    public:
        allocator();

        T* allocate(size_t a_count)
        {
            T* p = static_cast<T*>(MemoryManager::GetSingleton()->Allocate(a_count * sizeof(T), 0, false));
            if (!p) {
                std::_Xbad_alloc();
            }
            return p;
        }

        void construct(T** a_where, T* const& a_value)
        {
            ::new (static_cast<void*>(a_where)) T*(a_value);
        }
    };
}

typedef std::_Tree_node<std::pair<const char* const, double>, void*> TimingTreeNode;
extern TimingTreeNode* NVFlex_timingsCountAndLast;

namespace NVFlex {
    void NVFlex_init_timingsCountAndLast()
    {
        {
            std::allocator<TimingTreeNode> alloc0;
            TimingTreeNode* node = alloc0.allocate(1);
            std::allocator<TimingTreeNode> alloc1;
            alloc1.construct(&node->_Left, node);
            std::allocator<TimingTreeNode> alloc2;
            alloc2.construct(&node->_Parent, node);
            std::allocator<TimingTreeNode> alloc3;
            alloc3.construct(&node->_Right, node);
            node->_Color = 1;
            node->_Isnil = 1;
            NVFlex_timingsCountAndLast = node;
        }
        return atexit_f(NVFlex_destroy_timingsCountAndLast);
    }
}
}   // namespace f4m_1429be4e0

// @f4 0x142b613b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b613c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b613c0

// @f4 0x142b613c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b613d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b613d0

// @f4 0x142b613d0
// NVFlex::`dynamic atexit destructor for 'timeStack''
namespace f4m_142b613e0 {
struct NVFlexTimeNode {
    NVFlexTimeNode* next;
    NVFlexTimeNode* prev;
    double first;
    double second;
};

extern "C" {
    extern NVFlexTimeNode* NVFlex_timeStack;
    extern size_t DAT_1458e13d0;
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    void std_Wrap_alloc_ctor(void* apAlloc);
    void std_Wrap_alloc_destroy(void* apAlloc, NVFlexTimeNode** apPtr);
    void std_Wrap_alloc_destroy_2(void* apAlloc, void* apPair);
}

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
    friend struct NVFlexWrapAlloc;
};

struct NVFlexWrapAlloc {
    NVFlexWrapAlloc() { std_Wrap_alloc_ctor(this); }
    void DestroyPtr(NVFlexTimeNode** apPtr) { std_Wrap_alloc_destroy(this, apPtr); }
    void DestroyVal(void* apPair) { std_Wrap_alloc_destroy_2(this, apPair); }
    void Deallocate(NVFlexTimeNode* apMem) {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Deallocate(apMem, false);
    }
};

inline NVFlexWrapAlloc GetNVFlexAlloc() {
    return NVFlexWrapAlloc();
}

inline void FreeNVFlexNode(NVFlexTimeNode* apNode) {
    GetNVFlexAlloc().DestroyPtr(&apNode->next);
    GetNVFlexAlloc().DestroyPtr(&apNode->prev);
    GetNVFlexAlloc().DestroyVal(&apNode->first);
    GetNVFlexAlloc().Deallocate(apNode);
}

// src: PC_PDB_2019 0x142b613e0
void NVFlex_destroy_timeStack() {
    NVFlexTimeNode* head = NVFlex_timeStack;
    NVFlexTimeNode* cur = head->next;
    head->next = head;
    NVFlex_timeStack->prev = NVFlex_timeStack;
    head = NVFlex_timeStack;
    DAT_1458e13d0 = 0;

    while (cur != head) {
        NVFlexTimeNode* next = cur->next;
        FreeNVFlexNode(cur);
        head = NVFlex_timeStack;
        cur = next;
    }

    GetNVFlexAlloc().DestroyPtr(&head->next);
    GetNVFlexAlloc().DestroyPtr(&head->prev);
    GetNVFlexAlloc().Deallocate(head);
}
}   // namespace f4m_142b613e0

// @f4 0x142b61520
// NVFlex::`dynamic atexit destructor for 'timings''
namespace f4m_142b61530 {
extern "C" void std_Tree_erase(void* a, void* b, void* c, void* d);
extern "C" void std_Wrap_alloc_ctor_2(void* self);
extern "C" void std_Wrap_alloc_destroy_3(void* self, void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* NVFlex_timings;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void NVFlex_destroy_timings()
{
    uint8_t local[8];
    void* r8 = NVFlex_timings;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    std_Tree_erase(&NVFlex_timings, local, r8, r9);
    void* rbx = NVFlex_timings;
    std_Wrap_alloc_ctor_2(local);
    std_Wrap_alloc_destroy_3(local, rbx);
    std_Wrap_alloc_ctor_2(local);
    std_Wrap_alloc_destroy_3(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    std_Wrap_alloc_ctor_2(local);
    std_Wrap_alloc_destroy_3(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    std_Wrap_alloc_ctor_2(local);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_142b61530

// @f4 0x142b615d0
// NVFlex::`dynamic atexit destructor for 'timingsCountAndLast''
namespace f4m_142b615e0 {
extern "C" void std_Tree_erase_2(void* a, void* b, void* c, void* d);
extern "C" void std_Wrap_alloc_ctor_3(void* self);
extern "C" void std_Wrap_alloc_destroy_4(void* self, void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* NVFlex_timingsCountAndLast;
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

extern "C" void NVFlex_destroy_timingsCountAndLast()
{
    uint8_t local[8];
    void* r8 = NVFlex_timingsCountAndLast;
    void* r9 = r8;
    r8 = *reinterpret_cast<void**>(r8);
    std_Tree_erase_2(&NVFlex_timingsCountAndLast, local, r8, r9);
    void* rbx = NVFlex_timingsCountAndLast;
    std_Wrap_alloc_ctor_3(local);
    std_Wrap_alloc_destroy_4(local, rbx);
    std_Wrap_alloc_ctor_3(local);
    std_Wrap_alloc_destroy_4(local, reinterpret_cast<uint8_t*>(rbx) + 8);
    std_Wrap_alloc_ctor_3(local);
    std_Wrap_alloc_destroy_4(local, reinterpret_cast<uint8_t*>(rbx) + 0x10);
    std_Wrap_alloc_ctor_3(local);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
}
}   // namespace f4m_142b615e0
