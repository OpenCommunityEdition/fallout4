#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdexcept>
#include <stdint.h>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1426d6270
// ??8JsonSubString@bnet@@QEBA_NPEBD@Z
namespace f4m_1426d6280 {
__int64 impl_StringUtil_CodePointLength(__int64);
int impl_StringUtil_Compare(__int64, __int64, __int64, __int64);

unsigned char bnet_JsonSubString_op_equals(__int64 a0, __int64 a1)
{
    __int64 selfPtr;
    __int64 textPtr;
    __int64 textCopy;
    __int64 value;
    __int64 fieldValue;
    __int64 firstPtr;
    __int64 firstValue;
    __int64 secondValue;
    __int64 secondPtr;
    __int64 textValue;
    __int64 chosenPtr;
    __int64 firstField;
    __int64 chosenValue;
    unsigned char returnTrue;
    unsigned char returnFalse;
    selfPtr = (__int64)((__int64)(a0));
    textPtr = (__int64)((__int64)(a1));
    textCopy = (__int64)((__int64)(a1));
    value = (__int64)impl_StringUtil_CodePointLength((__int64)(textPtr));
    fieldValue = (__int64)(*(__int64*)((char*)(selfPtr) + 8));
    if (fieldValue == value) {
        firstPtr = (__int64)((__int64)&firstValue);
        firstValue = (__int64)(value);
        secondValue = (__int64)(fieldValue);
        secondPtr = (__int64)((__int64)&secondValue);
        textValue = (__int64)(textCopy);
        chosenPtr = (__int64)(((unsigned __int64)(value) < (unsigned __int64)(fieldValue)) ? firstPtr : secondPtr);
        firstField = (__int64)(*(__int64*)((char*)(selfPtr)));
        chosenValue = (__int64)(*(__int64*)((char*)(chosenPtr)));
        value = (int)impl_StringUtil_Compare((__int64)(firstField), (__int64)(textValue), (__int64)(chosenValue), (__int64)(fieldValue));
        if ((unsigned int)(value) == (unsigned int)0) {
            returnTrue = (unsigned char)((unsigned char)1);
            return (unsigned char)(returnTrue);
        }
    }
    returnFalse = (unsigned char)((unsigned char)0);
    return (unsigned char)(returnFalse);
}
}   // namespace f4m_1426d6280

// @f4 0x1426d6450
// ?ConvertImageFile@MediaConverter@bnet@@SAXAEBVElementNode@2@AEAVMediaImageFile@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426d6460 {
extern uint8_t DAT_142d19c24;
extern uint8_t DAT_142ec6cc8;
uint64_t impl_StringUtil_CodePointLength(char *);
uint8_t detail_FixedString_Append(int64_t, char *, uint64_t);
char bnet_BasicSubString_op_equals(int64_t, char *);
int bnet_ElementNode_GetSizeType(int64_t, uint8_t *, uint64_t *);
int bnet_ElementNode_GetString(int64_t, uint8_t *, uint64_t *);
uint8_t bnet_JsonSubString_CopyTo(uint64_t *, int64_t);

void bnet_MediaConverter_ConvertImageFile(int64_t a1,int64_t a2,uint64_t *a3,int64_t a4)
{
    char v1;
    int v2;
    uint64_t v3;
    uint64_t home_8;
    struct { uint64_t f0; uint64_t f1; } m_s28;

    v1 = bnet_BasicSubString_op_equals(a1 + 8,"small");
    if (v1 != '\0') {
        *(uint32_t *)(a2 + 0x160) = 0;
        *(uint64_t *)(a2 + 0x168) = 0x300;
        *(uint64_t *)(a2 + 0x170) = 0x1b0;
    }
    else {
        v1 = bnet_BasicSubString_op_equals(a1 + 8,"medium");
        if (v1 != '\0') {
            *(uint32_t *)(a2 + 0x160) = 1;
            *(uint64_t *)(a2 + 0x168) = 0x400;
            *(uint64_t *)(a2 + 0x170) = 0x240;
        }
        else {
            v1 = bnet_BasicSubString_op_equals(a1 + 8,"large");
            if (v1 != '\0') {
                *(uint32_t *)(a2 + 0x160) = 2;
                *(uint64_t *)(a2 + 0x168) = 0x523;
                *(uint64_t *)(a2 + 0x170) = 0x2e4;
            }
            else {
                *a3 = 0x7000000000067;
                return;
            }
        }
    }
    m_s28.f0 = 0;
    m_s28.f1 = 0;
    v2 = bnet_ElementNode_GetString(a1,&DAT_142ec6cc8,&m_s28.f0);
    if (v2 != 0) {
        *a3 = 0x2000000000005;
        *(uint64_t *)(a4 + 8) = 0;
        *(uint8_t *)(a4 + 0x10) = 0;
        v3 = impl_StringUtil_CodePointLength("Media converter: \"url\" not found in Json");
        detail_FixedString_Append(a4,"Media converter: \"url\" not found in Json",v3);
    }
    else {
        bnet_JsonSubString_CopyTo(&m_s28.f0,a2);
        home_8 = 0;
        v2 = bnet_ElementNode_GetSizeType(a1,&DAT_142d19c24,&home_8);
        if (v2 != 0) {
            *a3 = 0x2000000000005;
            *(uint64_t *)(a4 + 8) = 0;
            *(uint8_t *)(a4 + 0x10) = 0;
            v3 = impl_StringUtil_CodePointLength("Media converter: \"size\" not found in Json");
            detail_FixedString_Append(a4,"Media converter: \"size\" not found in Json",v3);
        }
        else {
            *(uint64_t *)(a2 + 0x158) = home_8;
        }
    }
    return;
}
}   // namespace f4m_1426d6460

// @f4 0x1426d6610
// ?ConvertLink@MediaConverter@bnet@@SAXAEBVElementNode@2@AEAVMediaLink@2@AEAW4BNetError@2@AEAV?$FixedString@$0CAA@$0A@$0A@V?$StdAllocator@D@_impl@bnet@@@_impl@2@@Z
namespace f4m_1426d6620 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    void* m10;
};

struct Object2
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    void* m18;
    unsigned char m20;
    uint8_t pad21[0x4f];
    unsigned char m70;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned char m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

void* impl_StringUtil_CodePointLength(const char*);
void* detail_FixedString_Append(void*, const char*, void*);
int bnet_ElementNode_GetString(Object*, const char*, void*);
void* detail_FixedString_Append_2(void*, void*, void*, void*);
void* bnet_JsonSubString_CopyTo(void*, void*);

void bnet_MediaConverter_ConvertLink(Object* apArg1, Object2* apArg2, Object3* apArg3, Object4* apArg4)
{
    StackObj20 tmp;
    void* value = apArg1->m8;
    void* value2 = apArg1->m10;
    apArg2->m18 = 0;
    (&apArg2->m20)[0] = 0;
    apArg2->m8 = apArg2->m0;
    detail_FixedString_Append_2(apArg2, value, value2, apArg4);
    tmp.m0 = 0;
    tmp.m8 = 0;
    int result2 = bnet_ElementNode_GetString(apArg1, "url", &tmp);
    if (result2 != 0)
    {
        apArg3->m0 = (void*)0x2000000000005;
        apArg4->m8 = 0;
        apArg4->m10 = 0;
        void* result3 = impl_StringUtil_CodePointLength("Media converter: \"url\" not found in Json");
        detail_FixedString_Append(apArg4, "Media converter: \"url\" not found in Json", result3);
    }
    else
    {
        bnet_JsonSubString_CopyTo(&tmp, &apArg2->m70);
    }
}
}   // namespace f4m_1426d6620

// @f4 0x1426d69b0
// ?CopyStaticToDynamic@?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426d69c0 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426d69c0 {
    uint8_t raw[0x4f0];
};

struct DynArray_1426d69c0;
extern void std_vector_Reallocate(DynArray_1426d69c0* self, size_t count);
extern void std_vector_push_back(DynArray_1426d69c0* self, const Elem_1426d69c0& val);
extern void impl_FixedVector_ClearStaticBuffer(DynArray_1426d69c0* self);

struct DynArray_1426d69c0 {
    Elem_1426d69c0* m_first;
    Elem_1426d69c0* m_last;
    Elem_1426d69c0* m_end;
    size_t m_inlineSize;
    Elem_1426d69c0 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d69c0::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x33d91d2a2067b2ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        std_vector_push_back(this, m_inlineBuf[i]);
    }
    impl_FixedVector_ClearStaticBuffer(this);
}
}   // namespace f4m_1426d69c0

// @f4 0x1426d6a60
// ?CopyStaticToDynamic@?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@AEAAX_K@Z
namespace f4m_1426d6a70 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_1426d6a70 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x160];
};

struct DynArray_1426d6a70;
extern void std_vector_Reallocate_2(DynArray_1426d6a70* self, size_t count);
extern void std_vector_push_back_2(DynArray_1426d6a70* self, const Elem_1426d6a70& val);

struct DynArray_1426d6a70 {
    Elem_1426d6a70* m_first;
    Elem_1426d6a70* m_last;
    Elem_1426d6a70* m_end;
    size_t m_inlineSize;
    Elem_1426d6a70 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d6a70::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xae4c415c9882b9ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(this, newCap);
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
}   // namespace f4m_1426d6a70

// @f4 0x1426d6db0
// ?_Reallocate@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d6dc0 {
extern void* (*impl_Memory_s_allocator)(size_t bytes);
extern void (*DAT_1465a34c0)(void* memory);
struct Record { char storage[0x4f0]; };
struct RecordAllocator {};
struct MoveTag {};
void std_Uninit_move(Record* first, Record* last, Record* destination, RecordAllocator&, Record*, MoveTag);
void std_Destroy_range(Record* first, Record* last, RecordAllocator&, MoveTag);
struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
    void std_vector_Reallocate(size_t capacity);
};
void RecordVector::std_vector_Reallocate(size_t capacity) {
    Record* replacement = static_cast<Record*>(impl_Memory_s_allocator(capacity * sizeof(Record)));
    try {
        RecordAllocator allocator;
        MoveTag tag;
        std_Uninit_move(first, last, replacement, allocator, 0, tag);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t count = last - first;
    if (first) {
        RecordAllocator allocator;
        MoveTag tag;
        std_Destroy_range(first, last, allocator, tag);
        DAT_1465a34c0(first);
    }
    end = replacement + capacity;
    last = replacement + count;
    first = replacement;
}
}   // namespace f4m_1426d6dc0

// @f4 0x1426d6e90
// ?_Reallocate@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d6ea0 {
extern void* (*impl_Memory_s_allocator)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& source);

    ~FixedString_1426a8e00() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct Element {
    FixedString_1426a8e00 text;
    unsigned int field150;
    unsigned long long field158;
    unsigned int field160;
    unsigned long long field168;
    unsigned long long field170;
};
static_assert(sizeof(Element) == 376, "record stride");
struct StringAllocator {};
struct MoveTag {};
Element* std_Uninit_move_2(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_2(begin,end,out,alloc,nullptr,tag);
}
struct Vector_1426d6ea0 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_2(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426d6ea0::std_vector_Reallocate_2(size_t count) {
    Element* replacement = static_cast<Element*>(impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426d6ea0

// @f4 0x1426d6fa0
// ?_Reallocate@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d6fb0 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate for a 0x1C0-byte element, inlined into a bnet translation unit)
// Grows the storage: moves the elements into a new block from the unit's allocation hook, destroys the old ones and
// frees the old block.

extern void* (*impl_Memory_s_allocator)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// The 0x1C0-byte element of the vector (layout not needed here).
struct _Elem_142623e80
{
    char bytes[0x1c0];
};

// Destroys [first, last) of the vector (the vector's _Destroy member).
void DestroyRange_142623e80(void* apVector, _Elem_142623e80* apFirst, _Elem_142623e80* apLast);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct Elem1C0Allocator
{
    _Elem_142623e80* allocate(size_t aCount) { return (_Elem_142623e80*)impl_Memory_s_allocator(aCount * sizeof(_Elem_142623e80)); }
    void deallocate(_Elem_142623e80* apBlock, size_t) { DAT_1465a34c0(apBlock); }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(_Elem_142623e80*&, _Elem_142623e80*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<_Elem*, _Elem*, Elem1C0Allocator, _Elem>
_Elem_142623e80* std_Uninit_move_3(_Elem_142623e80* _First, _Elem_142623e80* _Last, _Elem_142623e80* _Dest,
                               Elem1C0Allocator& _Al, _Elem_142623e80* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class Elem1C0Vector
{
public:
    void _Reallocate(size_t _Count);

    _Elem_142623e80* _Myfirst;   // 00
    _Elem_142623e80* _Mylast;    // 08
    _Elem_142623e80* _Myend;     // 10
};

void Elem1C0Vector::_Reallocate(size_t _Count)
{
    Elem1C0Allocator _Al;
    _Elem_142623e80* _Ptr = _Al.allocate(_Count);

    try {
        std_Uninit_move_3(_Myfirst, _Mylast, _Ptr, _Al, (_Elem_142623e80*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        DestroyRange_142623e80(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d6fb0

// @f4 0x1426d7070
// ?_Reserve@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d7080 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d7080 {
    char data[0x4f0];
};
struct Vector_1426d7080 {
    Element_1426d7080* first;
    Element_1426d7080* last;
    Element_1426d7080* end;
};
size_t std_vector_Grow_to(Vector_1426d7080* vector, size_t count);
void std_vector_Reallocate(Vector_1426d7080* vector, size_t capacity);

// Makes room for count more 0x4f0-byte elements (growth from std_vector_Grow_to, reallocation by std_vector_Reallocate).
void std_vector_Reserve(Vector_1426d7080* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x33D91D2A2067B2 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(vector, std_vector_Grow_to(vector, size + count));
    }
}
}   // namespace f4m_1426d7080

// @f4 0x1426d7110
// ?_Reserve@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d7120 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d7120 {
    char data[0x178];
};
struct Vector_1426d7120 {
    Element_1426d7120* first;
    Element_1426d7120* last;
    Element_1426d7120* end;
};
size_t std_vector_Grow_to_2(Vector_1426d7120* vector, size_t count);
void std_vector_Reallocate_2(Vector_1426d7120* vector, size_t capacity);

// Makes room for count more 0x178-byte elements (growth from std_vector_Grow_to_2, reallocation by std_vector_Reallocate_2).
void std_vector_Reserve_2(Vector_1426d7120* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xAE4C415C9882B9 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate_2(vector, std_vector_Grow_to_2(vector, size + count));
    }
}
}   // namespace f4m_1426d7120

// @f4 0x1426d71b0
// ?_Reserve@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@IEAAX_K@Z
namespace f4m_1426d71c0 {
// 448-byte vector element; its fields are not used here.
struct Record
{
    uint8_t bytes[0x1c0];
};

// std::vector<Record> storage (first, last, end of capacity).
struct RecordVector
{
    Record* first;
    Record* last;
    Record* end;

    size_t size() const { return last - first; }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(Record); }
    size_t unused_capacity() const { return end - last; }

    size_t std_vector_Grow_to_3(size_t count);  // grow-to
    void std_vector_Reallocate_3(size_t count);    // reallocate
    void std_vector_Reserve_3(size_t count);
};

// Reserve: make room for count more elements, growing geometrically.
void RecordVector::std_vector_Reserve_3(size_t count)
{
    if (unused_capacity() < count)
    {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_3(std_vector_Grow_to_3(size() + count));
    }
}
}   // namespace f4m_1426d71c0

// @f4 0x1426d7250
// ?append@?$FixedString@D$0EG@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAAAEAV1234@PEBD_K@Z
namespace f4m_1426d7260 {
void detail_FixedString_Append_2(void* apThis);

void* detail_FixedString_append(void* apThis)
{
	detail_FixedString_Append_2(apThis);
	return apThis;
}
}   // namespace f4m_1426d7260

// @f4 0x1426d7270
// ?back@?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAVMediaImage@3@XZ
namespace f4m_1426d7280 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f0 + base;
    }
    return offset - 0x4d0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d7280

// @f4 0x1426d72a0
// ?back@?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAVMediaImageFile@3@XZ
namespace f4m_1426d72b0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride178(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x178;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x178 + base;
    }
    return offset - 0x158 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d72b0

// @f4 0x1426d72d0
// ?back@?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAAAEAVMediaLink@3@XZ
namespace f4m_1426d72e0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride1C0(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x1c0;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x1c0 + base;
    }
    return offset - 0x1a0 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d72e0

// @f4 0x1426d7300
// ?capacity@?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d7310 {
struct Entry_1426d7310 {
    char data[0x4f0];
};
struct Object_1426d7310 {
    Entry_1426d7310* begin;     // 00
    Entry_1426d7310* end;       // 08
    Entry_1426d7310* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t impl_FixedVector_capacity(Object_1426d7310* object)
{
    Entry_1426d7310* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426d7310

// @f4 0x1426d7340
// ?capacity@?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d7350 {
struct Entry_1426d7350 {
    char data[0x178];
};
struct Object_1426d7350 {
    Entry_1426d7350* begin;     // 00
    Entry_1426d7350* end;       // 08
    Entry_1426d7350* capacity;  // 10
};

// The capacity in entries, or 3 when the array is empty.
size_t impl_FixedVector_capacity_2(Object_1426d7350* object)
{
    Entry_1426d7350* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 3;
}
}   // namespace f4m_1426d7350

// @f4 0x1426d7380
// ?capacity@?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEBA_KXZ
namespace f4m_1426d7390 {
struct Entry_1426d7390 {
    char data[0x1c0];
};
struct Object_1426d7390 {
    Entry_1426d7390* begin;     // 00
    Entry_1426d7390* end;       // 08
    Entry_1426d7390* capacity;  // 10
};

// The capacity in entries, or 10 when the array is empty.
size_t impl_FixedVector_capacity_3(Object_1426d7390* object)
{
    Entry_1426d7390* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 10;
}
}   // namespace f4m_1426d7390

// @f4 0x1426d73c0
// ?cbegin@?$Array@VElementNode@bnet@@V?$CustomArrayAllocator@VElementNode@bnet@@@2@@_impl@bnet@@QEBAPEBVElementNode@3@XZ
namespace f4m_1426d73d0 {
struct C {
    long long unk00;
    long long unk08;
    void* unk10;
};

void* impl_Array_cbegin(C* self)
{
    return self->unk10;
}
}   // namespace f4m_1426d73d0

// @f4 0x1426d73d0
// ?cend@?$Array@VElementNode@bnet@@V?$CustomArrayAllocator@VElementNode@bnet@@@2@@_impl@bnet@@QEBAPEBVElementNode@3@XZ
namespace f4m_1426d73e0 {
struct Entry_1426d73e0 {
    char data[0x48];
};
struct Object_1426d73e0 {
    char pad00[8];
    size_t index;             // 08
    Entry_1426d73e0* entries; // 10
};

// The entry at the object's index.
Entry_1426d73e0* impl_Array_cend(Object_1426d73e0* object)
{
    return &object->entries[object->index];
}
}   // namespace f4m_1426d73e0

// @f4 0x1426d73f0
// ?data@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAAPEAVMediaImage@bnet@@XZ
namespace f4m_1426d7400 {
// Returns the record's leading word.
void* std_vector_data(void** record)
{
    return *record;
}
}   // namespace f4m_1426d7400

// @f4 0x1426d7400
// ?data@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAPEAVMediaImageFile@bnet@@XZ
namespace f4m_1426d7410 {
void* std_vector_data_2(void** slot)
{
    return *slot;
}
}   // namespace f4m_1426d7410

// @f4 0x1426d7410
// ?data@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAPEAVMediaLink@bnet@@XZ
namespace f4m_1426d7420 {
void* std_vector_data_3(void** slot)
{
    return *slot;
}
}   // namespace f4m_1426d7420

// @f4 0x1426d7420
// ?push_back@?$FixedVector@VMediaImage@bnet@@$09$00V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVMediaImage@3@@Z
namespace f4m_1426d7430 {
struct Element_FUN_1426a1c90
{
    Element_FUN_1426a1c90(const Element_FUN_1426a1c90& o) throw();
    char data[0x4f0];
};

struct DynArray_1426d69c0
{
    void MigrateToDynamic(uint64_t count) throw();

    Element_FUN_1426a1c90* first;       // 0x00
    Element_FUN_1426a1c90* last;        // 0x08
    uint64_t pad10;
    uint64_t count;                     // 0x18
    Element_FUN_1426a1c90 inlineData[10];   // 0x20

    void impl_FixedVector_push_back(const Element_FUN_1426a1c90* element);
};

void std_vector_push_back(DynArray_1426d69c0* self, const Element_FUN_1426a1c90* element) throw();

void DynArray_1426d69c0::impl_FixedVector_push_back(const Element_FUN_1426a1c90* element)
{
    if (first != last)
    {
        std_vector_push_back(this, element);
        count = last - first;
        return;
    }
    uint64_t needed = count + 1;
    if (needed > 10)
    {
        MigrateToDynamic(needed);
        std_vector_push_back(this, element);
        count = last - first;
    }
    else
    {
        Element_FUN_1426a1c90* p = &inlineData[needed - 1];
        p->Element_FUN_1426a1c90::Element_FUN_1426a1c90(*element);
        ++count;
    }
}
}   // namespace f4m_1426d7430

// @f4 0x1426d74d0
// ?push_back@?$FixedVector@VMediaImageFile@bnet@@$02$00V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVMediaImageFile@3@@Z
namespace f4m_1426d74e0 {
struct Item_1426d77a0;
void bnet_MediaImageFile_ctor(Item_1426d77a0* slot, const Item_1426d77a0& item);

struct Item_1426d77a0
{
    uint8_t data[0x178];
    __forceinline Item_1426d77a0(const Item_1426d77a0& other)
    {
        bnet_MediaImageFile_ctor(this, other);
    }
};

struct Vec_1426d77a0
{
    uint8_t* begin;
    uint8_t* end;
    uint64_t unk10;
    uint64_t count;
};

void std_vector_push_back_2(Vec_1426d77a0* vec, const Item_1426d77a0& item);
void impl_FixedVector_CopyStaticToDynamic(Vec_1426d77a0* vec, uint64_t newCount);

// src: PDB 1.10.155 bnet::_impl::FixedVector<bnet::MediaImageFile,3,1,bnet::_impl::StdAllocator<bnet::MediaImageFile> >::push_back
void impl_FixedVector_push_back_2(Vec_1426d77a0* vec, const Item_1426d77a0& item)
{
    uint64_t next = static_cast<uint64_t>(-2);

    if (vec->begin != vec->end)
    {
        std_vector_push_back_2(vec, item);
        next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
    }
    else
    {
        uint64_t newCount = vec->count + 1;
        if (newCount > 3)
        {
            impl_FixedVector_CopyStaticToDynamic(vec, newCount);
            std_vector_push_back_2(vec, item);
            next = static_cast<uint64_t>((vec->end - vec->begin) / 0x178);
        }
        else
        {
            Item_1426d77a0* slot = reinterpret_cast<Item_1426d77a0*>(
                reinterpret_cast<uint8_t*>(vec) - 0x158 + newCount * 0x178);
            ::new (static_cast<void*>(slot)) Item_1426d77a0(item);
            ++vec->count;
            return;
        }
    }

    vec->count = next;
}
}   // namespace f4m_1426d74e0

// @f4 0x1426d7590
// ?push_back@?$FixedVector@VMediaLink@bnet@@$09$00V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@_impl@bnet@@QEAAX$$QEAVMediaLink@3@@Z
namespace f4m_1426d75a0 {
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& other);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};
struct TextValue {
    FixedString_1426a8e00 data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    FixedString_1426a9130 key;
    unsigned int value;
    TextValue text;

    TextEntry(TextEntry&& other)
        : key(std::move(other.key)), value(other.value), text(std::move(other.text)) {}
};
static_assert(sizeof(TextEntry) == 448, "text entry stride");


typedef TextEntry Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicVector {
public:
    void std_vector_push_back_3(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class InlineTextEntries {
public:
    void impl_FixedVector_CopyStaticToDynamic_2(size_t capacity);
    void impl_FixedVector_push_back_3(Element&& item);
private:
    DynamicVector dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[10];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void InlineTextEntries::impl_FixedVector_push_back_3(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.std_vector_push_back_3(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 10) {
            impl_FixedVector_CopyStaticToDynamic_2(required);
            dynamic.std_vector_push_back_3(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_1426d75a0

// @f4 0x1426d7670
// ?push_back@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAAX$$QEAVMediaImage@bnet@@@Z
namespace f4m_1426d7680 {
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& source);
    void impl_FixedString_dtor();
    ~FixedString_1426a9130() { impl_FixedString_dtor(); }
};
struct ContainerStorage {
    void* first;
    void* last;
    void* limit;
    size_t count;
    unsigned char local[0x488 - 32];
    ContainerStorage() : first(nullptr), last(nullptr), limit(nullptr) {}
    void std_vector_dtor();
    ~ContainerStorage() { std_vector_dtor(); }
};
struct ElementContainer : ContainerStorage {
    void impl_FixedVector_op_assign(ElementContainer& source);
    // Zero count after ContainerStorage finishes constructing so it sits inside the base-constructed EH state.
    ElementContainer(ElementContainer&& source) { count = 0; impl_FixedVector_op_assign(source); }
};
struct Record {
    FixedString_1426a9130 name;
    ElementContainer elements;
    Record(Record&& source) : name(std::move(source.name)), elements(std::move(source.elements)) {}
};
static_assert(sizeof(Record) == 0x4f0, "record stride");
class ElementRecordVector {
public:
    Record* first;
    Record* last;
    Record* limit;

    void std_vector_Reserve(size_t extra);
    void push_back(Record&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void ElementRecordVector::push_back(Record&& entry)
{
    std::allocator<Record> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_Reserve(1);
        std::allocator_traits<std::allocator<Record> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426d7680

// @f4 0x1426d7790
// ?push_back@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAX$$QEAVMediaImageFile@bnet@@@Z
namespace f4m_1426d77a0 {
// src: PDB 1.10.155

struct Item_1426d77a0;
void bnet_MediaImageFile_ctor(Item_1426d77a0* dst, const Item_1426d77a0* src);
void std_vector_Reserve_2(void* self, size_t count);

struct Item_1426d77a0 {
    uint8_t unk00[0x178];
    Item_1426d77a0(const Item_1426d77a0& o) { bnet_MediaImageFile_ctor(this, &o); }
};

struct Vec_1426d77a0 {
    Item_1426d77a0* _Myfirst;
    Item_1426d77a0* _Mylast;
    Item_1426d77a0* _Myend;

    void construct(Item_1426d77a0* _Ptr, const Item_1426d77a0& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426d77a0(_Val);
    }
    void push_back(const Item_1426d77a0& _Val);
};

void Vec_1426d77a0::push_back(const Item_1426d77a0& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        const Item_1426d77a0& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            std_vector_Reserve_2(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426d77a0

// @f4 0x1426d7860
// ?push_back@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAX$$QEAVMediaLink@bnet@@@Z
namespace f4m_1426d7870 {
// The two string sizes follow from the field offsets and the vector stride.
// Their move constructor names are bound in the shared symbol map.
struct FixedString_1426a9130 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[72];
    FixedString_1426a9130(FixedString_1426a9130&& other);
    ~FixedString_1426a9130();
};
struct FixedString_1426a8e00 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[304];
    FixedString_1426a8e00(FixedString_1426a8e00&& other);
};
struct TextValue {
    FixedString_1426a8e00 data;
    TextValue(TextValue&& other) : data(std::move(other.data)) {}
};
struct TextEntry {
    FixedString_1426a9130 key;
    unsigned int value;
    TextValue text;

    TextEntry(TextEntry&& other)
        : key(std::move(other.key)), value(other.value), text(std::move(other.text)) {}
};
static_assert(sizeof(TextEntry) == 448, "text entry stride");

class TextEntryVector {
public:
    TextEntry* first;
    TextEntry* last;
    TextEntry* limit;

    void std_vector_Reserve_3(size_t extra);
    void push_back(TextEntry&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void TextEntryVector::push_back(TextEntry&& entry)
{
    std::allocator<TextEntry> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            std_vector_Reserve_3(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            std_vector_Reserve_3(1);
        std::allocator_traits<std::allocator<TextEntry> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_1426d7870

// @f4 0x1426d7970
// ?reserve@?$vector@VMediaImage@bnet@@V?$StdAllocator@VMediaImage@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426d7980 {
struct _1426d7980_Item {
    uint8_t data[0x4f0];
};

extern "C" void __fastcall std_vector_Reallocate(void* v, size_t n);


struct _1426d7980_Vec {
    _1426d7980_Item* first;
    _1426d7980_Item* last;
    _1426d7980_Item* end;

    // src: reasoned name
    void Reserve_1426d7980(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _1426d7980_Vec::Reserve_1426d7980(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x33d91d2a2067b2ull) {
            std::_Xlength_error("vector<T> too long");
        }
        std_vector_Reallocate(this, n);
    }
}
}   // namespace f4m_1426d7980

// @f4 0x1426d79d0
// ?reserve@?$vector@VMediaImageFile@bnet@@V?$StdAllocator@VMediaImageFile@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426d79e0 {
struct VectorElement
{
    uint8_t serializedState[376];
};

struct ElementVector
{
    VectorElement* begin;
    VectorElement* end;
    VectorElement* capacityEnd;
};

void std_vector_Reallocate_2(ElementVector* vector, size_t capacity);

void std_vector_reserve(ElementVector* vector, size_t capacity)
{
    if (static_cast<size_t>(vector->capacityEnd - vector->begin) < capacity)
    {
        if (capacity > static_cast<size_t>(-1) / sizeof(VectorElement))
            std::_Xlength_error("vector<T> too long");
        return std_vector_Reallocate_2(vector, capacity);
    }
}
}   // namespace f4m_1426d79e0

// @f4 0x1426d7a30
// ?reserve@?$vector@VMediaLink@bnet@@V?$StdAllocator@VMediaLink@bnet@@@_impl@2@@std@@QEAAX_K@Z
namespace f4m_1426d7a40 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1426d7a40 {
public:
    char* f00;          // +0x00
    char* f08;          // +0x08
    char* f10;          // +0x10
};

namespace std {
    __declspec(dllimport) __declspec(noreturn) void _Xlength_error(const char*);
}

extern void std_vector_Reallocate_3(void*, uint64_t);

void std_vector_reserve_2(Cls1426d7a40* self, uint64_t p2)
{
    int64_t span = self->f10 - self->f00;
    int64_t count = span / 448;
    if ((uint64_t)count >= p2) {
        return;
    }
    if (p2 > 0x92492492492492ULL) {
        std::_Xlength_error("vector<T> too long");
    }
    std_vector_Reallocate_3(self, p2);
}
}   // namespace f4m_1426d7a40
