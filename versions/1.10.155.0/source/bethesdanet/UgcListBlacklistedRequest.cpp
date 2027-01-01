#include "f4_common.h"
#include <memory>
#include <new>
#include <algorithm>
#include <utility>
#include <vector>
#include <stdexcept>
#include <type_traits>
#include <stdint.h>

// @f4 0x142639790
// ??$Create@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_1426397a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, impl_Memory_Deleter);
}
}   // namespace f4m_1426397a0

// @f4 0x1426397d0
// ??$Delete@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_1426397e0 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_1426397e0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_1426397e0() { std_vector_Tidy(this); }
};

struct Obj_1426397e0
{
    Vector_1426397e0 items;
    unsigned __int64 count;
    ~Obj_1426397e0();
};

void impl_FixedVector_ClearStaticBuffer(Obj_1426397e0* self);

inline Obj_1426397e0::~Obj_1426397e0()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Delete(Obj_1426397e0* p)
{
    if (p)
    {
        p->~Obj_1426397e0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_1426397e0

// @f4 0x142639820
// ??$Deleter@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@
namespace f4m_142639830 {
// Deletes a std::vector-based bnet container: empties the vector, clears the count, destroys it, then frees the block.
extern void (*DAT_1465a34c0)(void* p); // bnet free function

void std_vector_Tidy(void* v); // std::vector::~vector

struct Vector_1426397e0
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void std_vector_clear(); // std::vector::clear
    ~Vector_1426397e0() { std_vector_Tidy(this); }
};

struct Obj_1426397e0
{
    Vector_1426397e0 items;
    unsigned __int64 count;
    ~Obj_1426397e0();
};

void impl_FixedVector_ClearStaticBuffer(Obj_1426397e0* self);

inline Obj_1426397e0::~Obj_1426397e0()
{
    if (items.empty())
        impl_FixedVector_ClearStaticBuffer(this);
    else
        items.std_vector_clear();
    count = 0;
}

void impl_Memory_Deleter(Obj_1426397e0* p)
{
    if (p)
    {
        p->~Obj_1426397e0();
        DAT_1465a34c0(p);
    }
}
}   // namespace f4m_142639830

// @f4 0x142639870
// ??$New@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@@Me
namespace f4m_142639880 {
extern void* (*impl_Memory_s_allocator)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0x320-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* impl_Memory_New()
{
    void* memory = impl_Memory_s_allocator(0x320);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_142639880

// @f4 0x1426398b0
// ??$PlacementNew@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@Memory@_impl@bnet@@SAPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@12@PEAX$$QEAV312@@Z
namespace f4m_1426398c0 {
struct Base_FUN_14262bc20
{
    Base_FUN_14262bc20();
};

struct Obj_1426398c0 : Base_FUN_14262bc20
{
};

Obj_1426398c0* impl_Memory_PlacementNew(void* p, void* unused)
{
    return new (p) Obj_1426398c0;
}
}   // namespace f4m_1426398c0

// @f4 0x1426398f0
// ??$SetData@V?$UniquePtr@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23
namespace f4m_142639900 {
typedef void (*Callback)(void*);

struct Guard
{
    Callback first;
    Callback second;
    Guard() : first(NULL), second(NULL) {}

    ~Guard()
    {
        if (second != NULL)
            second(NULL);
    }
};

struct Object
{
    uint8_t unknown000[0x10];
    uint8_t flag010;
    uint8_t unknown011[0x7];
    Callback unknown018;
    Callback unknown020;
};

struct Entry
{
    Callback unknown000;
    Callback unknown008;
};

void bnet_Callback_SetData(Object* object, Entry* entry)
{
    object->flag010 = 1;
    Callback newFirst = entry->unknown000;
    Callback newSecond = entry->unknown008;
    entry->unknown000 = NULL;
    entry->unknown008 = NULL;
    Guard guard;
    Callback oldSecond = object->unknown020;
    object->unknown020 = newSecond;
    guard.second = oldSecond;
    Callback oldFirst = object->unknown018;
    object->unknown018 = newFirst;
    guard.first = oldFirst;
    if (guard.second != NULL)
        guard.second(guard.first);
}
}   // namespace f4m_142639900

// @f4 0x1426399c0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdA
namespace f4m_1426399d0 {
namespace bnet {

class BaseTarget_1426399d0 {};
class DerivedSource_1426399d0 : public BaseTarget_1426399d0 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_1426399d0> bnet_UniquePtr_StaticCast(
    bnet::UniquePtr<bnet::DerivedSource_1426399d0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426399d0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426399d0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426399d0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426399d0>(static_cast<bnet::BaseTarget_1426399d0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426399d0

// @f4 0x1426399f0
// ??$StaticCast@VBaseCallback@bnet@@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdA
namespace f4m_142639a00 {
struct Request142639a00;
// The completion callback.
void impl_Memory_Deleter_2(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast(Request142639a00* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142639a00 {
    Request142639a00* impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context);
};

// Constructor: the base request with impl_Memory_Deleter_2 as its callback.
Request142639a00* Request142639a00::impl_UniquePtrFactory_StaticCast(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast(this, name, impl_Memory_Deleter_2, context, 0);
    return this;
}
}   // namespace f4m_142639a00

// @f4 0x142639c50
// ??$_Fn@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@23@V423@@_Alloc_construct@std@@SAXHAEAV?$S
namespace f4m_142639c60 {
// src: placeholder name std_Alloc_construct_Fn (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void detail_FixedString_ctor(void *dst, void *src);

struct Element {
	Element(Element &other) { detail_FixedString_ctor(this, &other); }
};

void std_Alloc_construct_Fn(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_142639c60

// @f4 0x14263a160
// ??$_Med3@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00@Z
namespace f4m_14263a170 {
// src: PDB 1.10.155

int impl_StringUtil_Compare(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return impl_StringUtil_Compare(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

void std_swap(FixedStringT* apLeft, FixedStringT* apRight);

void std_Med3(FixedStringT* apFirst, FixedStringT* apMid, FixedStringT* apLast)
{
	if (*apMid < *apFirst)
		std_swap(apMid, apFirst);
	if (*apLast < *apMid) {
		std_swap(apLast, apMid);
		if (*apMid < *apFirst)
			std_swap(apMid, apFirst);
	}
}
}   // namespace f4m_14263a170

// @f4 0x14263a490
// ??$_Pop_heap@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@00$$QEAV123@PEA_J@Z
namespace f4m_14263a4a0 {
struct Buffer;
struct BufferLess;

void std_vector_op_assign(Buffer* dest, Buffer* source);
void detail_FixedString_Append(Buffer* dest, const char* data, size_t size);
void std_Adjust_heap(Buffer* first, ptrdiff_t hole, ptrdiff_t count, BufferLess* less);

// Growable byte buffer with a small inline store.
struct Buffer
{
    char* data;          // 0x00
    char* cursor;        // 0x08
    char* end;           // 0x10
    size_t size;         // 0x18
    char inlineData[16]; // 0x20

    // Bytes of heap storage owned; zero while the inline store is in use.
    ptrdiff_t HeapCapacity() const { return end - data; }

    // Empties the buffer, keeping its storage.
    void Clear()
    {
        size = 0;
        inlineData[0] = 0;
        cursor = data;
    }
};

// Moves the first element of a heap out into value and restores the heap
// over the remaining range.
void std_Pop_heap(Buffer* first, Buffer* last, Buffer* value, BufferLess* less)
{
    value->Clear();
    if (first->HeapCapacity())
    {
        std_vector_op_assign(value, first);
        value->size = first->size;
    }
    else
    {
        detail_FixedString_Append(value, first->inlineData, first->size);
    }
    first->Clear();
    std_Adjust_heap(first, 0, last - first, less);
}
}   // namespace f4m_14263a4a0

// @f4 0x14263a680
// ??$_Push_heap@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_JV123@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_J1$$QEAV123@@Z
namespace f4m_14263a690 {
extern void (*DAT_1465a34c0)(void* memory);

template <class T>
struct HeapAllocator : std::allocator<T>
{
    template <class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template <class U> HeapAllocator(const HeapAllocator<U>&) {}
    void deallocate(T* memory, size_t) { DAT_1465a34c0(memory); }
};

// Growable character buffer with a small inline store, used as a heap element.
struct SmallBuffer
{
    std::vector<char, HeapAllocator<char> > heapStore;
    uint64_t length;
    char local[16];

    const char* Data() const { return heapStore.capacity() != 0 ? heapStore.data() : local; }

    void Reset()
    {
        length = 0;
        local[0] = 0;
        heapStore.clear();
    }

    SmallBuffer& operator=(SmallBuffer&& other);
};

void detail_FixedString_Append(SmallBuffer* buffer, const char* text, uint64_t length);
int impl_StringUtil_Compare(const char* lhs, const char* rhs, uint64_t count);

inline SmallBuffer& SmallBuffer::operator=(SmallBuffer&& other)
{
    Reset();
    if (other.heapStore.capacity() != 0) {
        heapStore = std::move(other.heapStore);
        length = other.length;
    } else {
        detail_FixedString_Append(this, other.local, other.length);
    }
    other.Reset();
    return *this;
}

inline bool operator<(const SmallBuffer& lhs, const SmallBuffer& rhs)
{
    return impl_StringUtil_Compare(lhs.Data(), rhs.Data(), std::min(lhs.length + 1, rhs.length + 1)) < 0;
}

// Sift a value up from the hole toward the top of a binary heap (std::_Push_heap).
void std_Push_heap(SmallBuffer* heap, int64_t hole, int64_t top, SmallBuffer* value)
{
    for (int64_t parent = (hole - 1) / 2; top < hole && heap[parent] < *value; parent = (hole - 1) / 2) {
        heap[hole] = static_cast<SmallBuffer&&>(heap[parent]);
        hole = parent;
    }
    heap[hole] = static_cast<SmallBuffer&&>(*value);
}
}   // namespace f4m_14263a690

// @f4 0x14263a860
// ??$_Sort@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@_J@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0_J@Z
namespace f4m_14263a870 {
// src: PDB 1.10.155

int impl_StringUtil_Compare(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return impl_StringUtil_Compare(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

std::pair<FixedStringT*, FixedStringT*> std_Unguarded_partition(FixedStringT* apFirst, FixedStringT* apLast);
void std_Make_heap(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue);
void std_Sort_heap(FixedStringT* apFirst, FixedStringT* apLast);
void std_Insertion_sort1(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue);

void std_Sort(FixedStringT* apFirst, FixedStringT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<FixedStringT*, FixedStringT*> kMid = std_Unguarded_partition(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			std_Sort(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			std_Sort(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			std_Make_heap(apFirst, apLast, 0, 0);
		std_Sort_heap(apFirst, apLast);
	} else if (1 < iCount) {
		std_Insertion_sort1(apFirst, apLast, 0);
	}
}
}   // namespace f4m_14263a870

// @f4 0x14263aa00
// ??$_Sort_heap@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@0@Z
namespace f4m_14263aa10 {
// A 48-byte heap element (its layout is used only by the pop step).
struct HeapEntry
{
    char m_pad[0x30];
};

// The pop step; its third argument is the value-type tag pointer (always null), as in the standard library's heap code.
void std_Pop_heap_0(HeapEntry* first, HeapEntry* last, HeapEntry* valueTypeTag);

// src: reasoned name (std::_Sort_heap shape): pops the heap's top to the back until one element is left.
void SortHeapEntries(HeapEntry* first, HeapEntry* last)
{
    for (; 1 < last - first; --last)
        std_Pop_heap_0(first, last, 0);
}
}   // namespace f4m_14263aa10

// @f4 0x14263aaa0
// ??$_Umove@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$
namespace f4m_14263aab0 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14263aab0

// @f4 0x14263aaf0
// ??$_Unguarded_partition@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@std@@YA?AU?$pair@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@@0@PEAV?$F
namespace f4m_14263ab00 {
// src: PDB 1.10.155 - bnet::_impl::FixedString<10,1,1,StdAllocator<char> >
struct GameString
{
    char* m_begin;        // m_dynamicBuffer._Myfirst, 0x00
    char* m_last;         // m_dynamicBuffer._Mylast, 0x08
    char* m_end;          // m_dynamicBuffer._Myend, 0x10
    size_t m_length;      // 0x18
    char m_buffer[16];    // 0x20

    const char* data() const { return m_end == m_begin ? m_buffer : m_begin; }
    size_t size() const { return m_length; }
};

extern "C"
{
    int impl_StringUtil_Compare(const char* a, const char* b, size_t count);
    void std_Median(GameString* first, GameString* mid, GameString* last);
    void std_swap(GameString* a, GameString* b);
}

// src: PDB 1.10.155 - the sort predicate compares string contents.
struct StringLess
{
    bool operator()(const GameString& a, const GameString& b) const
    {
        return impl_StringUtil_Compare(a.data(), b.data(),
                    (std::min)(a.size() + 1, b.size() + 1)) < 0;
    }
};

// src: PDB 1.10.155 - std::_Unguarded_partition for FixedString iterators.
void std_Unguarded_partition(std::pair<GameString*, GameString*>* result,
                   GameString* first, GameString* last)
{
    GameString* mid = first + (last - first) / 2;
    std_Median(first, mid, last - 1);
    GameString* pfirst = mid;
    GameString* plast = pfirst + 1;
    StringLess pred;

    while (first < pfirst && !pred(*(pfirst - 1), *pfirst)
                          && !pred(*pfirst, *(pfirst - 1)))
        --pfirst;

    while (plast < last && !pred(*plast, *pfirst)
                        && !pred(*pfirst, *plast))
        ++plast;

    GameString* gfirst = plast;
    GameString* glast = pfirst;

    for (;;)
    {
        for (; gfirst < last; ++gfirst)
        {
            if (!pred(*pfirst, *gfirst))
            {
                if (pred(*gfirst, *pfirst))
                    break;
                GameString* swapWith = plast++;
                std_swap(swapWith, gfirst);
            }
        }

        for (; first < glast; --glast)
        {
            if (!pred(*(glast - 1), *pfirst))
            {
                if (pred(*pfirst, *(glast - 1)))
                    break;
                std_swap(--pfirst, glast - 1);
            }
        }

        if (glast == first && gfirst == last)
        {
            result->first = pfirst;
            result->second = plast;
            return;
        }

        if (glast == first)
        {
            if (plast != gfirst)
                std_swap(pfirst, plast);
            ++plast;
            GameString* swapLast = gfirst;
            GameString* swapFirst = pfirst;
            ++pfirst;
            ++gfirst;
            std_swap(swapFirst, swapLast);
        }
        else if (gfirst == last)
        {
            if (--glast != --pfirst)
                std_swap(glast, pfirst);
            std_swap(pfirst, --plast);
        }
        else
        {
            std_swap(gfirst++, --glast);
        }
    }
}
}   // namespace f4m_14263ab00

// @f4 0x14263af10
// ??$_Uninit_move@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@V123@@std@@YAPEAV?$
namespace f4m_14263af20 {
void detail_FixedString_ctor(void* dst, void* src);
extern "C" void std_Wrap_alloc_destroy(void* alloc, void* elem);

struct Elem_14263af20 {
    uint8_t data[0x30];
    __forceinline Elem_14263af20(Elem_14263af20& other) { detail_FixedString_ctor(this, &other); }
};

struct Alloc_14263af20 {
    void destroy(Elem_14263af20* p) { std_Wrap_alloc_destroy(this, p); }
};

Elem_14263af20* std_Uninit_move(Elem_14263af20* first, Elem_14263af20* last, Elem_14263af20* dest, Alloc_14263af20& alloc) {
    Elem_14263af20* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (static_cast<void*>(dest)) Elem_14263af20(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            alloc.destroy(next);
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_14263af20

// @f4 0x14263af70
// ??$_Uninitialized_move@PEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@PEAV123@U?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@
namespace f4m_14263af80 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14263af80 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14263af80 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14263af80 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14263af80

// @f4 0x14263afc0
// ??$construct@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$_Wrap_alloc@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@@std
namespace f4m_14263afd0 {
// src: placeholder name std_Wrap_alloc_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void std_Wrap_alloc_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14263afd0

// @f4 0x14263aff0
// ??$construct@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V123@@?$allocator_traits@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@
namespace f4m_14263b000 {
// src: placeholder name std_allocator_traits_construct (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void detail_FixedString_ctor(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { detail_FixedString_ctor(this, &other); }
};

void std_allocator_traits_construct(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_14263b000

// @f4 0x14263b270
// ??0?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@
namespace f4m_14263b280 {
// src: PDB 1.10.155

extern "C" const char bnet_MediaTypes_APPLICATION_JSON[];

struct SmallVec_14263b280;
void impl_FixedVector_CopyStaticToDynamic(SmallVec_14263b280* self, size_t cap);
void std_vector_push_back(SmallVec_14263b280* self, const char* const* val);

struct SmallVec_14263b280 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            std_vector_push_back(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                impl_FixedVector_CopyStaticToDynamic(this, next);
                std_vector_push_back(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_14263b280 {
    uint8_t unk00[0x18];
    ~CbSlot_14263b280();
};

struct CbBase_14263b280 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14263b280 Clone() const;
};

struct Member215d8_14263b280;
void impl_JsonBuilder_ctor(Member215d8_14263b280* self);
struct Member215d8_14263b280 {
    uint8_t unk00[0x1070];
    Member215d8_14263b280() { impl_JsonBuilder_ctor(this); }
    ~Member215d8_14263b280();
};

struct HttpRequestBase_14263b280;
void bnet_BaseHttpRequest_ctor(HttpRequestBase_14263b280* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14263b280 {
    virtual ~HttpRequestBase_14263b280();
    uint8_t unk08[0x1158];
    SmallVec_14263b280 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14263b280(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        bnet_BaseHttpRequest_ctor(this, globalInfo, method, a4, a5, a7);
    }
};

void bnet_HttpRequest_AddUserAgentHeader(void* self, const void* globalInfo);

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_14263b280 {
public:
    Member215d8_14263b280 m_215d8;
    CbSlot_14263b280 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263b280& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<const bnet::_impl::FixedVector<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >, 16, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<10, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14263b280& cb, bool a7)
    : HttpRequestBase_14263b280(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    bnet_HttpRequest_AddUserAgentHeader(this, globalInfo);
    headers.PushBack(bnet_MediaTypes_APPLICATION_JSON);
}
}   // namespace f4m_14263b280

// @f4 0x14263b460
// ??1?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@
namespace f4m_14263b470 {
struct Member_14263b470 {
    ~Member_14263b470();   // 0x14260c2a0
};

struct Base_14263b470 {
    virtual ~Base_14263b470();   // 0x14260c030
};

struct HttpRequest_14263b470 : public Base_14263b470 {
    char unk08[0x215d0];
    Member_14263b470 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263b470();
};

// src: PDB 1.10.155
HttpRequest_14263b470::~HttpRequest_14263b470() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263b470

// @f4 0x14263b4c0
// ??1?$UniquePtr@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@b
namespace f4m_14263b4d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14263b4d0

// @f4 0x14263b500
// ??1UgcListBlacklistedRequest@bnet@@UEAA@XZ
namespace f4m_14263b510 {
struct Member_14263b510 {
    ~Member_14263b510();   // 0x14260c2a0
};

struct Base_14263b510 {
    virtual ~Base_14263b510();   // 0x14260c030
};

struct HttpRequest_14263b510 : public Base_14263b510 {
    char unk08[0x215d0];
    Member_14263b510 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263b510();
};

// src: PDB 1.10.155
HttpRequest_14263b510::~HttpRequest_14263b510() {
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263b510

// @f4 0x14263b560
// ??4?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAAAEAV012@$$QEAV012@@Z
namespace f4m_14263b570 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* impl_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14263b570

// @f4 0x14263b5d0
// ??4?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV0123@$$QEAV0123@@Z
namespace f4m_14263b5e0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void std_vector_op_assign(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void detail_FixedString_Append(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* detail_FixedString_op_assign(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        std_vector_op_assign(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        detail_FixedString_Append(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14263b5e0

// @f4 0x14263b680
// ??M?$FixedString@D$09$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEBA_NAEBV0123@@Z
namespace f4m_14263b690 {
int impl_StringUtil_Compare(const char* a, const char* b, size_t n);

// bnet fixed-capacity string: heap vector when grown, inline buffer otherwise (see work/0x14261ad70)
struct FixedString_14263b690
{
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;   // 0x00
    size_t m_length;            // 0x18
    char m_buffer[1];           // 0x20
};

// operator<: compares the strings including the terminator.
bool detail_FixedString_op_less(const FixedString_14263b690& a, const FixedString_14263b690& b)
{
    return impl_StringUtil_Compare(a.c_str(), b.c_str(), std::min(a.length() + 1, b.length() + 1)) < 0;
}
}   // namespace f4m_14263b690

// @f4 0x14263b6e0
// ??_G?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAAPEA
namespace f4m_14263b6f0 {
extern void impl_FixedVector_ClearStaticBuffer(void*);
extern void std_vector_clear(void*);
extern void std_vector_Tidy(void*);

struct SBase {
    ~SBase() {
        std_vector_Tidy(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            impl_FixedVector_ClearStaticBuffer(this);
        } else {
            std_vector_clear(this);
        }
        f18 = nullptr;
    }
};

void* FUN_14263b6e0(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_14263b6f0

// @f4 0x14263b740
// ??_G?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl
namespace f4m_14263b750 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263b750 {
    ~Member_14263b750();   // 0x14260c2a0
};

struct Base_14263b750 {
    virtual ~Base_14263b750();   // 0x14260c030
};

struct HttpRequest_14263b750 : public Base_14263b750 {
    char unk08[0x215d0];
    Member_14263b750 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263b750() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263b750(HttpRequest_14263b750* p, unsigned int flags) {
    p->HttpRequest_14263b750::~HttpRequest_14263b750();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263b750

// @f4 0x14263b7c0
// ??_GUgcListBlacklistedRequest@bnet@@UEAAPEAXI@Z
namespace f4m_14263b7d0 {
extern "C" {
    void op_delete(void* p);
}

struct Member_14263b7d0 {
    ~Member_14263b7d0();   // 0x14260c2a0
};

struct Base_14263b7d0 {
    virtual ~Base_14263b7d0();   // 0x14260c030
};

struct HttpRequest_14263b7d0 : public Base_14263b7d0 {
    char unk08[0x215d0];
    Member_14263b7d0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    virtual ~HttpRequest_14263b7d0() {
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263b7d0(HttpRequest_14263b7d0* p, unsigned int flags) {
    p->HttpRequest_14263b7d0::~HttpRequest_14263b7d0();
    if (flags & 1) {
        op_delete(p);
    }
    return p;
}
}   // namespace f4m_14263b7d0

// @f4 0x14263bc30
// ?BuildUrl@?A0x07e81331@bnet@@YA?AVUrl@2@AEBVGlobalInfo@2@W4Platform@2@@Z
namespace f4m_14263bc40 {
// bnet::Url, named after its destructor.
class bnet_Url_dtor;
typedef bnet_Url_dtor Url;

void bnet_Url_ctor(Url* url, const char* text);
void bnet_Url_AppendQuery(Url* url, const char* key, const char* value);

class bnet_Url_dtor
{
public:
    bnet_Url_dtor(const char* text) { bnet_Url_ctor(this, text); }
    ~bnet_Url_dtor();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* bnet_GlobalInfo_GetProduct(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace WorkshopBlacklistFile
{
// src: PDB 1.10.155 0x14263bc40
Url BuildUrl(const GlobalInfo& info, Platform platform)
{
    Url url("/ugc-workshop/blacklist");
    bnet_Url_AppendQuery(&url, "platform", PlatformEnumToString(platform));
    bnet_Url_AppendQuery(&url, "product", bnet_GlobalInfo_GetProduct(info));
    return url;
}
}
}
}   // namespace f4m_14263bc40

// @f4 0x14263bd20
// ?CopyStaticToDynamic@?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_i
namespace f4m_14263bd30 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_14263bd30 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x18];
};

struct DynArray_14263bd30;
extern void std_vector_Reallocate(DynArray_14263bd30* self, size_t count);
extern void std_vector_push_back_2(DynArray_14263bd30* self, const Elem_14263bd30& val);

struct DynArray_14263bd30 {
    Elem_14263bd30* m_first;
    Elem_14263bd30* m_last;
    Elem_14263bd30* m_end;
    size_t m_inlineSize;
    Elem_14263bd30 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_14263bd30::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x555555555555555ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back_2(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_14263bd30

// @f4 0x14263be00
// ?GetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAl
namespace f4m_14263be10 {
extern void* bnet_BaseHttpRequest_GetAdditionalInfo(void* a1);

class DataContainer {
public:
    void* bnet_HttpRequest_GetAdditionalInfo();
};

void* DataContainer::bnet_HttpRequest_GetAdditionalInfo()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return bnet_BaseHttpRequest_GetAdditionalInfo(this);
}
}   // namespace f4m_14263be10

// @f4 0x14263be20
// ?GetBody@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@
namespace f4m_14263be30 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* bnet_HttpRequest_GetBody(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_14263be30

// @f4 0x14263be40
// ?GetBodySize@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocato
namespace f4m_14263be50 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* bnet_HttpRequest_GetBodySize(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_14263be50

// @f4 0x14263be50
// ?GetOperationId@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAlloc
namespace f4m_14263be60 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* bnet_HttpRequest_GetOperationId(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_14263be60

// @f4 0x14263be60
// ?GetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAlloca
namespace f4m_14263be70 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* bnet_HttpRequest_GetSetupError(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_14263be70

// @f4 0x14263be70
// ?IsOverflowEnabled@?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_imp
namespace f4m_14263be80 {
// Always true (a trivial override).
bool impl_FixedVector_IsOverflowEnabled()
{
    return true;
}
}   // namespace f4m_14263be80

// @f4 0x14263be80
// ?IsSslCertificateIgnored@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?
namespace f4m_14263be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void bnet_GlobalInfo_IsSslCertificateIgnored(void*);

void bnet_HttpRequest_IsSslCertificateIgnored(Object* apArg1)
{
    bnet_GlobalInfo_IsSslCertificateIgnored(&apArg1->m22658);
}
}   // namespace f4m_14263be90

// @f4 0x14263be90
// ?SetAdditionalInfo@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAl
namespace f4m_14263bea0 {
void detail_FixedString_Append_2(void* apArg1);

void bnet_HttpRequest_SetAdditionalInfo(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    detail_FixedString_Append_2(apArg1);
}
}   // namespace f4m_14263bea0

// @f4 0x14263bec0
// ?SetError@?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_
namespace f4m_14263bed0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void bnet_Callback_SetError(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_14263bed0

// @f4 0x14263bed0
// ?SetError@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D
namespace f4m_14263bee0 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void impl_UniquePtrFactory_StaticCast(void* target, Nested** field, void* value, void* context, int flags);

void* bnet_HttpRequest_SetError(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    impl_UniquePtrFactory_StaticCast(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14263bee0

// @f4 0x14263c070
// ?SetSetupError@?$HttpRequest@V?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAlloca
namespace f4m_14263c080 {
void bnet_HttpRequest_SetSetupError(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14263c080

// @f4 0x14263c080
// ?SetStatus@?$Callback@V?$UniquePtr@$$CBV?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@
namespace f4m_14263c090 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void bnet_HttpResponseInfo_op_assign(void*);

void bnet_Callback_SetStatus(Object* apArg1)
{
    bnet_HttpResponseInfo_op_assign(&apArg1->m30);
}
}   // namespace f4m_14263c090

// @f4 0x14263c090
// ?_Grow_to@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBA_K_K@Z
namespace f4m_14263c0a0 {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t std_vector_Grow_to(size_t count) const;
};
size_t Vec::std_vector_Grow_to(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14263c0a0

// @f4 0x14263c0f0
// ?_Inside@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBA_NPEBV?$FixedStrin
namespace f4m_14263c100 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14263c100

// @f4 0x14263c110
// ?_Orphan_range@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBAXPEAV?$Fixed
namespace f4m_14263c120 {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range()
{
}
}   // namespace f4m_14263c120

// @f4 0x14263c120
// ?_Reallocate@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_14263c130 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct SmallString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[10];
    ~SmallString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
static_assert(sizeof(SmallString) == 48, "fixed string stride");
struct StringAllocator {};
struct MoveTag {};
SmallString* std_Uninit_move(SmallString* first, SmallString* last,
    SmallString* destination, StringAllocator& alloc, SmallString*, MoveTag);

inline SmallString* MoveRange(SmallString* begin, SmallString* end, SmallString* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    SmallString* first;
    SmallString* last;
    SmallString* limit;
    void std_vector_Reallocate(size_t count);
};
// src: the move helper calls the bound bnet fixed string constructor for ten inline characters.
void FixedStringVector::std_vector_Reallocate(size_t count) {
    typedef SmallString String;
    String* replacement = static_cast<String*>(impl_Memory_s_allocator(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_14263c130

// @f4 0x14263c230
// ?_Reserve@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_14263c240 {
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_14263c240

// @f4 0x14263c300
// ?_Xlen@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@IEBAXXZ
namespace f4m_14263c310 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14263c310

// @f4 0x14263c3d0
// ?construct@?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@_impl@bnet@@QEAAXPEAV?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@23@$$QEAV423@@Z
namespace f4m_14263c3e0 {
// src: PC_PDB_2019 0x14263c3e0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void detail_FixedString_ctor(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { detail_FixedString_ctor(this, &other); }
};

void impl_StdAllocator_construct(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14263c3e0

// @f4 0x14263c4c0
// ?push_back@?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_impl@bnet@@
namespace f4m_14263c4d0 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<10,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void std_vector_push_back_2(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_14263bd30 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_14263bd30::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_2(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.std_vector_push_back_2(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_14263c4d0

// @f4 0x14263c580
// ?push_back@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX$$QEAV?$FixedSt
namespace f4m_14263c590 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<10,true,true,bnet::_impl::StdAllocator<char> > Element;
class bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void push_back(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_14263c590

// @f4 0x14263c650
// ?reserve@?$vector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_14263c660 {
struct _14263c660_Item {
    uint8_t data[0x30];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);


struct _14263c660_Vec {
    _14263c660_Item* first;
    _14263c660_Item* last;
    _14263c660_Item* end;

    // src: reasoned name
    void Reserve_14263c660(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _14263c660_Vec::Reserve_14263c660(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x555555555555555ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, n);
    }
}
}   // namespace f4m_14263c660

// @f4 0x14263c6b0
// ?reset@?$UniquePtr@V?$FixedVector@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@$0BA@$00V?$StdAllocator@V?$FixedString@$09$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@23@@_im
namespace f4m_14263c6c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14263c6c0
