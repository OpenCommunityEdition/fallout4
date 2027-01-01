#include "f4_common.h"
#include <new>
#include <vector>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x14269ef20
// ??$_Umove@PEAV?$BasicSubString@D@bnet@@@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@IEAAPEAV?$BasicSubString@D@bnet@@PEAV23@00@Z
namespace f4m_14269ef30 {
struct Tag
{
};
void std_Uninit_move(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14269ef30

// @f4 0x14269ef70
// ??$_Uninit_move@PEAV?$BasicSubString@D@bnet@@PEAV12@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@V12@@std@@YAPEAV?$BasicSubString@D@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V?$StdAllocator@V?$BasicSubSt
namespace f4m_14269ef80 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct Elem16_14262f440
{
    uint64_t a;
    uint64_t b;
};

struct Alloc_14262f440 { int unk; };

Elem16_14262f440* std_Uninit_move(Elem16_14262f440* first, Elem16_14262f440* last, Elem16_14262f440* dest, Alloc_14262f440& al)
{
    Elem16_14262f440* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14269ef80

// @f4 0x14269efb0
// ??$_Uninitialized_move@PEAV?$BasicSubString@D@bnet@@PEAV12@U?$_Wrap_alloc@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@bnet@@@std@@@std@@YAPEAV?$BasicSubString@D@bnet@@PEAV12@00AEAU?$_Wrap_alloc@V
namespace f4m_14269efc0 {
// std_Uninitialized_move: passes its four arguments on to std_Uninit_move with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14269efc0 {
};

void std_Uninit_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14269efc0 a_tag);

void std_Uninitialized_move(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14269efc0 tag;
    std_Uninit_move(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14269efc0

// @f4 0x14269f050
// ??$find_if@PEBVElementNode@bnet@@UKeyIs@2@@std@@YAPEBVElementNode@bnet@@PEBV12@0UKeyIs@2@@Z
namespace f4m_14269f060 {
uint64_t std_Find_if(uint64_t, uint64_t, uint64_t);

uint64_t std_find_if(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    localState1.value2 = value3;
    const uint64_t callResult1 = std_Find_if(arg1, arg2, reinterpret_cast<uintptr_t>(&localState1));
    return callResult1;
}
}   // namespace f4m_14269f060

// @f4 0x14269f090
// ??$str@V?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@@?$BasicSubString@D@bnet@@QEBA?AV?$FixedString@$0CA@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@1@XZ
namespace f4m_14269f0a0 {
// A bnet string value (bnet::_impl::_detail::FixedString storage), built from a pointer and a length and returned by value.
struct Buffer_14269f0a0
{
    void* first;
    void* last;
    void* end;
    Buffer_14269f0a0() : first(0), last(0), end(0) {}
    ~Buffer_14269f0a0();
};

struct String_14269f0a0
{
    Buffer_14269f0a0 buffer;
    void* extra;
    char flags;
    String_14269f0a0(const char* text, unsigned __int64 length) : extra(0), flags(0)
    {
        buffer.last = buffer.first;
        detail_FixedString_Append(text, length);
    }
    void detail_FixedString_Append(const char* text, unsigned __int64 length); // FixedString::Append
};

struct View_14269f0a0
{
    const char* text;
    unsigned __int64 length;
    String_14269f0a0 bnet_BasicSubString_str() const;
};

String_14269f0a0 View_14269f0a0::bnet_BasicSubString_str() const
{
    return String_14269f0a0(text, length);
}
}   // namespace f4m_14269f0a0

// @f4 0x14269f1c0
// ??1?$FixedVector@V?$BasicSubString@D@bnet@@$09$00V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@_impl@bnet@@QEAA@XZ
namespace f4m_14269f1d0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedVector_dtor(ArrayBuffer* buffer)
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
}   // namespace f4m_14269f1d0

// @f4 0x14269f210
// ??1?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@QEAA@XZ
namespace f4m_14269f220 {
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
}   // namespace f4m_14269f220

// @f4 0x14269f280
// ?AllocateChildren@ElementNode@bnet@@QEAAX_K@Z
namespace f4m_14269f290 {
// An element of the owner's table; each one points back at the owner's shared value.
struct UnkEntry1426
{
    unsigned char ucPad[0x40];  // 0x00
    void* pShared;              // 0x40
};

// A counted table of entries.
struct UnkTable1426
{
    unsigned __int64 unk00;       // 0x00
    unsigned __int64 uiCount;     // 0x08
    UnkEntry1426* pEntries;       // 0x10

    UnkEntry1426* begin() { return pEntries; }
    UnkEntry1426* end() { return pEntries + uiCount; }

    void impl_Array_clear(void* const* appShared, void* apArg);
};

class UnkOwner1426
{
public:
    void bnet_ElementNode_AllocateChildren(void* apArg);

    unsigned char ucPad[0x28];  // 0x00
    UnkTable1426 kTable;        // 0x28
    void* pShared;              // 0x40
};

// src: PC_PDB_2019 0x14269f290
void UnkOwner1426::bnet_ElementNode_AllocateChildren(void* apArg)
{
    kTable.impl_Array_clear(&pShared, apArg);
    for (UnkEntry1426* pIter = kTable.begin(), *pEnd = kTable.end(); pIter != pEnd; ++pIter)
        pIter->pShared = pShared;
}
}   // namespace f4m_14269f290

// @f4 0x14269f770
// ?GetBool@ElementNode@bnet@@QEBA?AW4ErrorCode@12@PEBDAEA_N@Z
namespace f4m_14269f780 {
struct Object_14269f780
{
    unsigned char m0; // +0x0
};

struct StackObj20_14269f780
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern const char DAT_142c937f4[];

extern "C" void* impl_StringUtil_CodePointLength(const char*);
extern "C" int impl_StringUtil_Compare(void*, const char*, void*);
extern "C" int bnet_ElementNode_GetNodeValue(void*, void*, void*, int);

int bnet_ElementNode_GetBool(void* apArg1, void* apArg2, Object_14269f780* apArg3)
{
    StackObj20_14269f780 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result = bnet_ElementNode_GetNodeValue(apArg1, apArg2, &tmp, 5);
    if (result == 0)
    {
        apArg3->m0 = (tmp.m8 == impl_StringUtil_CodePointLength(DAT_142c937f4) && impl_StringUtil_Compare(tmp.m0, DAT_142c937f4, tmp.m8) == 0) ? 1 : 0;
    }
    return result;
}
}   // namespace f4m_14269f780

// @f4 0x14269fb00
// ?GetNode@ElementNode@bnet@@QEBA?AW4ErrorCode@12@PEBDPEAPEBV12@@Z
namespace f4m_14269fb10 {
void bnet_ElementNode_GetNodeReference(void*, void*, void*, int);

void bnet_ElementNode_GetNode(void* apArg1, void* apArg2, void* apArg3)
{
    bnet_ElementNode_GetNodeReference(apArg1, apArg2, apArg3, 1);
}
}   // namespace f4m_14269fb10

// @f4 0x14269fe70
// ?GetNumberAsString@ElementNode@bnet@@QEBA?AW4ErrorCode@12@PEBDAEAVJsonSubString@2@@Z
namespace f4m_14269fe80 {
struct Pair_14269fe80 {
    void* a;
    void* b;
};
void* bnet_ElementNode_GetNodeValue(void* object, void* key, Pair_14269fe80* out, uint32_t kind);

// Runs bnet_ElementNode_GetNodeValue for kind 4 into a cleared pair, then copies it out, returning its result.
void* bnet_ElementNode_GetNumberAsString(void* object, void* key, Pair_14269fe80* out)
{
    Pair_14269fe80 result = {};
    void* found = bnet_ElementNode_GetNodeValue(object, key, &result, 4);
    *out = result;
    return found;
}
}   // namespace f4m_14269fe80

// @f4 0x14269feb0
// ?GetObjectAsString@ElementNode@bnet@@QEBA?AW4ErrorCode@12@PEBDAEAV?$FixedString@$0DOI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_14269fec0 {
// A range given by its two ends.
struct Range {
    Range() : first(0), last(0) {}

    void* first;
    void* last;
};

// The result a lookup fills in.
struct LookupResult {
    void* begin;
    void* current;
    uint64_t unknown10;
    void* match;
    bool done;
};

int32_t bnet_ElementNode_GetNodeValue(void* source, void* key, Range* range, uint32_t count);
void detail_FixedString_Append_2(LookupResult* result, void* first, void* last);

// Finds the range for key and resets result to walk it; returns the lookup's error code.
int32_t bnet_ElementNode_GetObjectAsString(void* source, void* key, LookupResult* result)
{
    Range range;
    int32_t error = bnet_ElementNode_GetNodeValue(source, key, &range, 1);
    if (error == 0) {
        result->match = 0;
        result->done = false;
        void** start = &result->begin;
        result->current = *start;
        detail_FixedString_Append_2(result, range.first, range.last);
    }
    return error;
}
}   // namespace f4m_14269fec0

// @f4 0x1426a0020
// ?GetString@ElementNode@bnet@@QEBA?AW4ErrorCode@12@PEBDAEAVJsonSubString@2@@Z
namespace f4m_1426a0030 {
struct Pair_1426a0030 {
    void* a;
    void* b;
};
void* bnet_ElementNode_GetNodeValue(void* object, void* key, Pair_1426a0030* out, uint32_t kind);

// Runs bnet_ElementNode_GetNodeValue for kind 3 into a cleared pair, then copies it out, returning its result.
void* bnet_ElementNode_GetString(void* object, void* key, Pair_1426a0030* out)
{
    Pair_1426a0030 result = {};
    void* found = bnet_ElementNode_GetNodeValue(object, key, &result, 3);
    *out = result;
    return found;
}
}   // namespace f4m_1426a0030

// @f4 0x1426a04f0
// ?_Reallocate@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426a0500 {
// The VS2012 std::vector<T>::_Reallocate of a 16-byte element, with the unit's allocation hooks (reasoned name pending).
extern void* (*impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// An owning pointer with its deleter (bnet).
// A 16-byte element of the vector (two pointer-sized words, no destructor).
struct VectorItem
{
    void* first;
    void* second;
};

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ItemAllocator
{
    VectorItem* allocate(size_t aCount) { return (VectorItem*)impl_Memory_s_allocator(aCount * sizeof(VectorItem)); }
    void deallocate(VectorItem* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(VectorItem*) {}
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(VectorItem*&, VectorItem*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<VectorItem*, VectorItem*, ItemAllocator, VectorItem>
VectorItem* std_Uninit_move(VectorItem* _First, VectorItem* _Last, VectorItem* _Dest,
                            ItemAllocator& _Al, VectorItem* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ItemVector
{
public:
    void std_vector_Reallocate(size_t _Count);

    void _Destroy(VectorItem* _First, VectorItem* _Last)
    {
        ItemAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    VectorItem* _Myfirst;   // 00
    VectorItem* _Mylast;    // 08
    VectorItem* _Myend;     // 10
};

void ItemVector::std_vector_Reallocate(size_t _Count)
{
    ItemAllocator _Al;
    VectorItem* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move(_Myfirst, _Mylast, _Ptr, _Al, (VectorItem*)0, _Ptr_cat(_Myfirst, _Ptr));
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
}   // namespace f4m_1426a0500

// @f4 0x1426a0590
// ?_Reserve@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426a05a0 {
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
void std_vector_Reallocate(Vector_1426a0a60* vector, size_t capacity);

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

// Makes room for count more 0x10-byte elements (reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xFFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, GrowTo_1426a05a0(vector, size + count));
    }
}
}   // namespace f4m_1426a05a0

// @f4 0x1426a0620
// ?_Tidy@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@IEAAXXZ
namespace f4m_1426a0630 {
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
}   // namespace f4m_1426a0630

// @f4 0x1426a0660
// ?_Xlen@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@IEBAXXZ
namespace f4m_1426a0670 {
// std_vector_Xlen: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426a0670

// @f4 0x1426a06a0
// ?append@?$FixedString@D$0DOI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426a06b0 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426a06b0

// @f4 0x1426a0900
// ?push_back@?$FixedVector@V?$BasicSubString@D@bnet@@$09$00V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAV?$BasicSubString@D@3@@Z
namespace f4m_1426a0910 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void std_vector_push_back(void* vector, const PairItem* item);

// A vector that keeps up to 10 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector_1426a0910 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[10];

    void impl_FixedVector_CopyStaticToDynamic(size_t needed);
    void impl_FixedVector_push_back(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector_1426a0910::impl_FixedVector_push_back(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 10) {
            impl_FixedVector_CopyStaticToDynamic(needed);
            std_vector_push_back(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        std_vector_push_back(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_1426a0910

// @f4 0x1426a0980
// ?push_back@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@QEAAX$$QEAV?$BasicSubString@D@bnet@@@Z
namespace f4m_1426a0990 {
extern "C" void std_vector_Reserve(void* self, int flag);

struct Cls_1426a0990 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void std_vector_push_back(Cls_1426a0990* self, uint8_t* pos)
{
    uint8_t* rax = self->end;
    uint8_t* rdi = pos;
    if (pos < rax && self->begin <= pos) {
        uint64_t diff = static_cast<uint64_t>(pos - self->begin);
        if (rax == self->capacity) {
            std_vector_Reserve(self, 1);
        }
        rdi = reinterpret_cast<uint8_t*>((diff & 0xfffffffffffffff0ULL) + reinterpret_cast<uint64_t>(self->begin));
    } else {
        if (rax == self->capacity) {
            std_vector_Reserve(self, 1);
        }
    }
    uint8_t* rcx = self->end;
    if (rcx != nullptr) {
        *reinterpret_cast<uint64_t*>(rcx) = *reinterpret_cast<uint64_t*>(rdi);
        *reinterpret_cast<uint64_t*>(rcx + 8) = *reinterpret_cast<uint64_t*>(rdi + 8);
    }
    self->end += 0x10;
}
}   // namespace f4m_1426a0990

// @f4 0x1426a0a00
// ?reserve@?$FixedVector@E$0DOI@$00V?$StdAllocator@E@_impl@bnet@@@_impl@bnet@@QEAAX_K@Z
namespace f4m_1426a0a10 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Bytes_1426a0a10 {
    char* first;
    char* last;
    char* end;
};
void std_vector_Reallocate_2(Bytes_1426a0a10* bytes, size_t count);

// Reserves room for count bytes.
inline void Reserve_1426a0a10(Bytes_1426a0a10* bytes, size_t count)
{
    if (static_cast<size_t>(bytes->end - bytes->first) < count) {
        if (count > static_cast<size_t>(-1)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(bytes, count);
    }
}

// Grows the buffer when count exceeds its capacity (1000 when empty).
void impl_FixedVector_reserve(Bytes_1426a0a10* bytes, size_t count)
{
    size_t capacity = bytes->first != bytes->last ? bytes->end - bytes->first : 1000;
    if (count > capacity) {
        Reserve_1426a0a10(bytes, count);
    }
}
}   // namespace f4m_1426a0a10

// @f4 0x1426a0a50
// ?reserve@?$vector@V?$BasicSubString@D@bnet@@V?$StdAllocator@V?$BasicSubString@D@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426a0a60 {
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
void std_vector_Reallocate(Vector_1426a0a60* vector, size_t count);

// Reserves room for count 16-byte elements.
void std_vector_reserve(Vector_1426a0a60* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xFFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, count);
    }
}
}   // namespace f4m_1426a0a60
