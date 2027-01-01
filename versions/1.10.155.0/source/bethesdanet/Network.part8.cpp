#include "f4_common.h"
#include <stdexcept>
#include <intrin.h>
#include <windows.h>
#include <vector>
#include <memory>

// @f4 0x1425f6700
// ?_Reallocate@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_1425f6710 {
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
}   // namespace f4m_1425f6710

// @f4 0x1425f6790
// ?_Reallocate@?$vector@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425f67a0 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, inlined into a bnet translation unit)
// Grows the storage of a vector of owning {pointer, deleter} pairs: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
struct OwnedPointer
{
    ~OwnedPointer()
    {
        if (deleter)
            deleter(ptr);
        ptr = 0;
    }

    void* ptr;
    void (*deleter)(void*);
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct OwnedPointerAllocator
{
    OwnedPointer* allocate(size_t aCount) { return (OwnedPointer*)impl_Memory_s_allocator(aCount * sizeof(OwnedPointer)); }
    void deallocate(OwnedPointer* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(OwnedPointer* apItem)
    {
        if (apItem)
            apItem->~OwnedPointer();
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(OwnedPointer*&, OwnedPointer*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<OwnedPointer*, OwnedPointer*, OwnedPointerAllocator, OwnedPointer>
OwnedPointer* std_Uninit_move_2(OwnedPointer* _First, OwnedPointer* _Last, OwnedPointer* _Dest,
                            OwnedPointerAllocator& _Al, OwnedPointer* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class OwnedPointerVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(OwnedPointer* _First, OwnedPointer* _Last)
    {
        OwnedPointerAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    OwnedPointer* _Myfirst;   // 00
    OwnedPointer* _Mylast;    // 08
    OwnedPointer* _Myend;     // 10
};

void OwnedPointerVector::_Reallocate(size_t _Count)
{
    OwnedPointerAllocator _Al;
    OwnedPointer* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_2(_Myfirst, _Mylast, _Ptr, _Al, (OwnedPointer*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1425f67a0

// @f4 0x1425f6870
// ?_Reallocate@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425f6880 {
// The library's allocation hooks (the unit allocates through these pointers).
extern void* (*impl_Memory_s_allocator)(size_t stSize);
extern void (*DAT_1465a34c0)(void* pMem);


// Reasoned layout: a 0x118-byte element with a user copy and no destructor.
struct Element118 {
    Element118(const Element118& other);

    uint8_t data[0x118];
};

// An allocator that routes the vector's storage through the hooks.
template <class T>
struct HookAllocator {
    T* allocate(size_t n) { return static_cast<T*>(impl_Memory_s_allocator(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
};

// std::_Uninit_move over the elements (the instantiation the original calls; its element type is not known).
Element118* std_Uninit_move_3(Element118* first, Element118* last, Element118* dest, HookAllocator<Element118>& al,
                          Element118* valType, std::_Nonscalar_ptr_iterator_tag tag);

// Reasoned layout: std::vector<Element118, HookAllocator<Element118> > (VS2012).
struct Element118Vector {
    void Reallocate(size_t count);

    Element118* pFirst;  // 00
    Element118* pLast;   // 08
    Element118* pEnd;    // 10
};

// src: inferred 0x1425f6880 (std::vector<Element118>::_Reallocate, VS2012 body)
void Element118Vector::Reallocate(size_t count)
{
    HookAllocator<Element118> al;
    Element118* pNew = al.allocate(count);
    try {
        std::_Nonscalar_ptr_iterator_tag tag;
        std_Uninit_move_3(pFirst, pLast, pNew, al, nullptr, tag);
    } catch (...) {
        al.deallocate(pNew, count);
        throw;
    }

    const size_t size = pLast - pFirst;
    if (pFirst) {
        al.deallocate(pFirst, pEnd - pFirst);
    }
    pEnd = pNew + count;
    pLast = pNew + size;
    pFirst = pNew;
}
}   // namespace f4m_1425f6880

// @f4 0x1425f6930
// ?_Reallocate@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_1425f6940 {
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
void** std_Uninit_move_4(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void std_vector_Reallocate_2(size_t newCapacity);
};

void PointerVector::std_vector_Reallocate_2(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        std_Uninit_move_4(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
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
}   // namespace f4m_1425f6940

// @f4 0x1425f69f0
// ?_Reserve@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@IEAAX_K@Z
namespace f4m_1425f6a00 {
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
}   // namespace f4m_1425f6a00

// @f4 0x1425f6a80
// ?_Reserve@?$vector@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425f6a90 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426a0a60 {
    char data[0x10];
};
struct Vector_1426a0a60 {
    Element_1426a0a60* first;
    Element_1426a0a60* last;
    Element_1426a0a60* end;
};
void std_vector_Reallocate_3(Vector_1426a0a60* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426a05a0(const Vector_1426a0a60* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xFFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate_3).
void std_vector_Reserve_2(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_3(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1425f6a90

// @f4 0x1425f6b10
// ?_Reserve@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1425f6b20 {
// std::vector<bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector {
    // bnet::BNetErrorResult,bnet::_impl::StdAllocator<bnet::BNetErrorResult>: 280 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[280];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_4(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_BNetErrorResult_bnet_impl_StdAllocator_bnet_BNetErrorResult_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_4(std_vector_Grow_to(size() + count));
    }
}
}   // namespace f4m_1425f6b20

// @f4 0x1425f6bb0
// ?_Reserve@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEAAX_K@Z
namespace f4m_1425f6bc0 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void std_vector_Reallocate_2(std::vector<void*>* vec, unsigned __int64 newCapacity);

void std_vector_Reserve_3(std::vector<void*>* vec, unsigned __int64 count)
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
        std_vector_Reallocate_2(vec, cap);
    }
}
}   // namespace f4m_1425f6bc0

// @f4 0x1425f6d50
// ?_Reset@?$_Ptr_base@PEAUHINSTANCE__@@@std@@QEAAXPEAPEAUHINSTANCE__@@PEAV_Ref_count_base@2@_N@Z
namespace f4m_1425f6d60 {
void std_Ptr_base_Reset0(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep);

// Assigns a shared_ptr from another owner and its control block: takes the block over again when it is still live,
// and otherwise either leaves the target untouched or raises bad_weak_ptr.
void std_Ptr_base_Reset(void* _This, const void* _Other_ptr, std::_Ref_count_base* _Other_rep, bool _Throw)
{
	if (_Other_rep && _Other_rep->_Incref_nz())
	{
		std_Ptr_base_Reset0(_This, _Other_ptr, _Other_rep);
	}
	else if (_Throw)
	{
		throw std::bad_weak_ptr(0);
	}
}
}   // namespace f4m_1425f6d60

// @f4 0x1425f6e70
// ?_Tidy@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1425f6e80 {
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
}   // namespace f4m_1425f6e80

// @f4 0x1425f6ea0
// ?_Tidy@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEAAXXZ
namespace f4m_1425f6eb0 {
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
}   // namespace f4m_1425f6eb0

// @f4 0x1425f6f40
// ?_Xlen@?$vector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@std@@IEBAXXZ
namespace f4m_1425f6f50 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f50

// @f4 0x1425f6f60
// ?_Xlen@?$vector@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@V?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1425f6f70 {
// std_vector_Xlen_2: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_2()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f70

// @f4 0x1425f6f80
// ?_Xlen@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1425f6f90 {
// std_vector_Xlen_3: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_3()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6f90

// @f4 0x1425f6fa0
// ?_Xlen@?$vector@_KV?$StdAllocator@_K@_impl@bnet@@@std@@IEBAXXZ
namespace f4m_1425f6fb0 {
// std_vector_Xlen_4: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_4()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1425f6fb0
