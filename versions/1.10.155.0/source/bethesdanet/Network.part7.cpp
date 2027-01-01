#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>
#include <vector>

// @f4 0x1425f7ff0
// ?push_back@?$FixedVector@VBNetErrorResult@bnet@@$02$00V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@_impl@bnet@@QEAAXAEBVBNetErrorResult@3@@Z
namespace f4m_1425f8000 {
namespace bnet
{
	namespace _impl
	{
		template <class T>
		class StdAllocator
		{
		};

		namespace _detail
		{
			template <class CharT, size_t N, int A, int B, class Alloc>
			class FixedString
			{
			public:
				FixedString() : uiLength(0) { Buffer[0] = 0; }

				const CharT* data() const { return Buffer; }
				size_t size() const { return uiLength; }

			private:
				void Append(const CharT* apString, size_t auiLength);

			public:
				FixedString& operator=(const FixedString& arString);
				FixedString(const FixedString& arString) : uiLength(0)
				{
					Buffer[0] = 0;
					Append(arString.data(), arString.size());
				}

				CharT* pHeap;
				size_t uiLength;
				CharT Buffer[N];
			};
		}
	}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > BnetString;

// A key and its string value (0x118 bytes).
struct KeyedString
{
	unsigned __int64 uiKey;
	BnetString Value;
};

// A vector of KeyedString that keeps up to three elements inline before moving to the heap.
class KeyedStringSmallVector
{
public:
	void impl_FixedVector_push_back(const KeyedString& arElement);
	void std_vector_push_back(const KeyedString& arElement);
	void impl_FixedVector_CopyStaticToDynamic(size_t auiCount);

	KeyedString* pBegin;
	KeyedString* pEnd;
	KeyedString* pCapacityEnd;
	size_t uiSize;
	KeyedString Inline[3];
};

void KeyedStringSmallVector::impl_FixedVector_push_back(const KeyedString& arElement)
{
	if (pBegin != pEnd)
	{
		std_vector_push_back(arElement);
		uiSize = pEnd - pBegin;
	}
	else
	{
		const size_t newSize = uiSize + 1;
		if (newSize > 3)
		{
			impl_FixedVector_CopyStaticToDynamic(newSize);
			std_vector_push_back(arElement);
			uiSize = pEnd - pBegin;
		}
		else
		{
			KeyedString* pSlot = &Inline[newSize - 1];
			new (pSlot) KeyedString(arElement);
			++uiSize;
		}
	}
}
}   // namespace f4m_1425f8000

// @f4 0x1425f80d0
// ?push_back@?$FixedVector@_K$03$00V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@QEAAXAEB_K@Z
namespace f4m_1425f80e0 {
extern void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back_2(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0x4) {
            impl_FixedVector_CopyStaticToDynamic_2(self, nextCount);
            std_vector_push_back_2(self, val);
        } else {
            uint64_t* slot = reinterpret_cast<uint64_t*>(base + 0x18 + nextCount * 8);
            if (slot != nullptr) {
                *slot = *val;
            }
            ++(*reinterpret_cast<uint64_t*>(base + 0x18));
            return;
        }
    } else {
        std_vector_push_back_2(self, val);
    }
    *reinterpret_cast<int64_t*>(base + 0x18) =
        *reinterpret_cast<uint64_t**>(base + 8) - *reinterpret_cast<uint64_t**>(base);
}
}   // namespace f4m_1425f80e0

// @f4 0x1425f8150
// ?push_back@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@QEAAX$$QEAPEAV?$OneToManyObs
namespace f4m_1425f8160 {
extern void std_vector_Reserve(void* self, uint32_t count);

// A growable array of pointer-sized elements, with a write cursor.
struct ElementStack {
    uint64_t* begin; // +0
    uint64_t* write; // +8
    uint64_t* end;   // +0x10
};

// Inserts an element at the write cursor.  When ptr points inside the live
// portion of the array the existing element at that index is copied, otherwise
// the value at ptr is taken.
void std_vector_push_back_3(ElementStack* self, uint64_t* ptr)
{
    uint64_t* write = self->write;
    if (ptr >= write || self->begin > ptr) {
        if (write == self->end)
            std_vector_Reserve(self, 1);
        if (self->write)
            *self->write = *ptr;
        self->write++;
    } else {
        uint64_t index = ptr - self->begin;
        if (write == self->end)
            std_vector_Reserve(self, 1);
        if (self->write)
            *self->write = self->begin[index];
        self->write++;
    }
}
}   // namespace f4m_1425f8160

// @f4 0x1425f81e0
// ?push_back@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@QEAAXAEBQEAV?$OneToManyObser
namespace f4m_1425f81f0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_4(PointerVector* vector, void** value)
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
}   // namespace f4m_1425f81f0

// @f4 0x1425f8270
// ?push_back@?$vector@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@@std@@QEAAX$$QEAV?$UniquePtr@VBaseCallback@bnet@@@bnet@@@Z
namespace f4m_1425f8280 {
extern "C" void std_vector_Reserve_2(void* self, int32_t flag);

struct Container_1425ed3c0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void std_vector_push_back_5(Container_1425ed3c0* self, uint64_t param)
{
    uint64_t end = self->unk08;
    uint64_t ptr;

    if (param < end && self->unk00 <= param) {
        ptr = param - self->unk00;
        if (end == self->unk10) {
            std_vector_Reserve_2(self, 1);
        }
        ptr = (ptr & 0xFFFFFFFFFFFFFFF0ULL) + self->unk00;
    } else {
        if (end == self->unk10) {
            std_vector_Reserve_2(self, 1);
        }
        ptr = param;
    }

    uint64_t dst = self->unk08;
    if (dst != 0) {
        *(uint64_t*)dst = *(uint64_t*)ptr;
        *(uint64_t*)(dst + 8) = *(uint64_t*)(ptr + 8);
        *(uint64_t*)ptr = 0;
        *(uint64_t*)(ptr + 8) = 0;
    }
    self->unk08 += 0x10;
}
}   // namespace f4m_1425f8280

// @f4 0x1425f8300
// ?push_back@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAAX$$QEAVBNetErrorResult@bnet@@@Z
namespace f4m_1425f8310 {
struct VectorEntry
{
    uint8_t storage[0x118];
};

struct EntryVector
{
    VectorEntry* first;
    VectorEntry* last;
    VectorEntry* endOfStorage;

    void std_vector_push_back_6(const VectorEntry& value);
};

void std_vector_Reserve_3(EntryVector* vector, size_t extraEntries);
void impl_Memory_PlacementNew(VectorEntry* destination, const VectorEntry& source);

void EntryVector::std_vector_push_back_6(const VectorEntry& value)
{
    const VectorEntry* source = &value;
    if (source < last && first <= source)
    {
        const size_t index = source - first;
        if (last == endOfStorage)
        {
            std_vector_Reserve_3(this, 1);
        }
        impl_Memory_PlacementNew(last, first[index]);
        ++last;
    }
    else
    {
        if (last == endOfStorage)
        {
            std_vector_Reserve_3(this, 1);
        }
        impl_Memory_PlacementNew(last, value);
        ++last;
    }
}
}   // namespace f4m_1425f8310

// @f4 0x1425f83a0
// ?push_back@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAAXAEBVBNetErrorResult@bnet@@@Z
namespace f4m_1425f83b0 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Expand, bool Terminate, class Alloc> class FixedString;
template<class C, size_t N, class Alloc>
class FixedString<C,N,false,false,Alloc> {
    unsigned long long field0;
    size_t length;
    C text[N];
    void Append(const C* source, size_t count);
public:
    FixedString(const FixedString& source) : length(0) {
        text[0] = 0;
        Append(source.text, source.length);
    }
};
}
}}
namespace bnet {
struct BNetErrorResult {
    unsigned long long field0;
    _impl::_detail::FixedString<char,256,false,false,_impl::StdAllocator<char> > message;
};
}
typedef bnet::BNetErrorResult Element;
static_assert(sizeof(Element) == 0x118, "error result stride");
class bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void std_vector_push_back(const Element& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::std_vector_push_back(const Element& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, first[index]);
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, entry);
    }
    ++last;
}
}   // namespace f4m_1425f83b0

// @f4 0x1425f84a0
// ?push_back@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@QEAAX$$QEA_K@Z
namespace f4m_1425f84b0 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve_4(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_7(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve_4(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve_4(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1425f84b0

// @f4 0x1425f8530
// ?push_back@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@QEAAXAEB_K@Z
namespace f4m_1425f8540 {
struct PointerVector {
    void** first;
    void** last;
    void** end;
};

void std_vector_Reserve_4(PointerVector* vector, size_t count);

// Appends a copy of an element, handling a source that lies inside the vector.
void std_vector_push_back_2(PointerVector* vector, void** value)
{
    if (value < vector->last && vector->first <= value) {
        size_t index = value - vector->first;
        if (vector->last == vector->end)
            std_vector_Reserve_4(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = vector->first[index];
    } else {
        if (vector->last == vector->end)
            std_vector_Reserve_4(vector, 1);
        void** slot = vector->last;
        if (slot)
            *slot = *value;
    }
    ++vector->last;
}
}   // namespace f4m_1425f8540

// @f4 0x1425f85c0
// ?reserve@?$FixedVector@H$03$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425f85d0 {
struct _1425f85d0_Item {
    uint8_t data[0x4];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);

struct _1425f85d0_Vec {
    _1425f85d0_Item* first;
    _1425f85d0_Item* last;
    _1425f85d0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x3fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425f85d0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425f85d0(_1425f85d0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425f85d0_Helper::EnsureVecCap_1425f85d0(_1425f85d0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425f85d0

// @f4 0x1425f8620
// ?reserve@?$FixedVector@_K$03$00V?$StdAllocator@_K@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1425f8630 {
struct _1425f8630_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall std_vector_Reallocate_2(void* v, size_t n);

struct _1425f8630_Vec {
    _1425f8630_Item* first;
    _1425f8630_Item* last;
    _1425f8630_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            std_vector_Reallocate_2(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 4;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1425f8630_Helper {
    // src: reasoned name
    static void EnsureVecCap_1425f8630(_1425f8630_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1425f8630_Helper::EnsureVecCap_1425f8630(_1425f8630_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1425f8630

// @f4 0x1425f8680
// ?reserve@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@QEAAX_K@Z
namespace f4m_1425f8690 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_3(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, count);
    }
}
}   // namespace f4m_1425f8690

// @f4 0x1425f86c0
// ?reserve@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1425f86d0 {
struct _1425f86d0_Item {
    uint8_t data[0x118];
};

extern "C" void __fastcall std_vector_Reallocate_4(void* v, size_t n);


struct _1425f86d0_Vec {
    _1425f86d0_Item* first;
    _1425f86d0_Item* last;
    _1425f86d0_Item* end;

    // src: reasoned name
    void Reserve_1425f86d0(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1425f86d0_Vec::Reserve_1425f86d0(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0xea0ea0ea0ea0eaull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_4(this, n);
    }
}
}   // namespace f4m_1425f86d0

// @f4 0x1425f8720
// ?reserve@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@QEAAX_K@Z
namespace f4m_1425f8730 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_14268a5c0 {
    void** first;
    void** last;
    void** end;
};
void std_vector_Reallocate_2(Vector_14268a5c0* vector, size_t count);

// Reserves room for count pointers.
void std_vector_reserve_2(Vector_14268a5c0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x1FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(vector, count);
    }
}
}   // namespace f4m_1425f8730

// @f4 0x1425f8760
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_9399aef1f3d23d97f9f1ddcffcd7a809>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425f8770 {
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
}   // namespace f4m_1425f8770

// @f4 0x1425f87a0
// ?reset@?$UniquePtr@V?$CallbackWrapper@V?$Callback@Uvoid_t@bnet_std@@VHttpResponseInfo@bnet@@@bnet@@V<lambda_d7c73fab7dc6a0b97bfa0a1cf0071488>@@@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425f87b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_2(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f87b0

// @f4 0x1425f87e0
// ?reset@?$UniquePtr@VHttpTransport@bnet@@@bnet@@QEAAXXZ
namespace f4m_1425f87f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_UniquePtr_reset_3(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1425f87f0
