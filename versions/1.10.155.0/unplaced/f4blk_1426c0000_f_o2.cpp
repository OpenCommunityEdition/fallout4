#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>


// 1.10.163: 0x1426cf470
namespace f4m_1426cf470 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426cf470 {
    uint64_t raw[0x730 / 8];
};

struct Vec_1426cf470 {
    Elem_1426cf470* first;
    Elem_1426cf470* last;
    Elem_1426cf470* end;

    void FUN_1426cf470();
};

void FUN_142672d70(Elem_1426cf470* p);

// src: reasoned name (destroy and free element range)
void Vec_1426cf470::FUN_1426cf470() {
    Elem_1426cf470* p = first;
    if (p) {
        for (Elem_1426cf470* q = last; p != q; ++p) {
            if (p) {
                FUN_142672d70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426cf470

// 1.10.163: 0x1426cf640
namespace f4m_1426cf640 {
extern "C" {
extern void* DAT_1465a22c8;
extern int32_t DAT_1438b09d4;
extern int32_t DAT_1438b09d8;
extern const char DAT_1430383c0[];
extern const char DAT_14303b180[];
void FUN_142577820(int32_t level, const char* file, const char* msg);
void FUN_14259b0e0(void* self, size_t newCap);
}

static inline void LogMsg(const char* msg) {
    if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
        FUN_142577820(4, DAT_1430383c0, msg);
    }
}

static inline const size_t& MinSize(const size_t& a, const size_t& b) {
    return (b < a) ? b : a;
}

class FixedString {
public:
    size_t GetCapacity() const {
        size_t diff = static_cast<size_t>(heapEnd - heapStart);
        return diff ? (diff - 1) : 36;
    }

    void FUN_1426cf640(const char* src, size_t count);

    char* heapStart;
    uint64_t unk08;
    char* heapEnd;
    size_t length;
    char inlineBuf[37];
};

void FixedString::FUN_1426cf640(const char* src, size_t count) {
    if (src) {
        if (count) {
            size_t newLen = length + count;
            bool isHeap = (heapEnd - heapStart) != 0;
            if (isHeap || newLen > GetCapacity()) {
                FUN_14259b0e0(this, newLen + 1);
                if (!isHeap) {
                    LogMsg(DAT_14303b180);
                    memcpy(heapStart, inlineBuf, length + 1);
                    inlineBuf[0] = '\0';
                }
                memcpy(heapStart + length, src, count);
                heapStart[newLen] = '\0';
                length = newLen;
            } else {
                if (GetCapacity() < newLen) {
                    LogMsg("Source is bigger than available space on buffer");
                }
                size_t avail = GetCapacity() - length;
                size_t toCopy = MinSize(avail, count);
                memcpy(inlineBuf + length, src, toCopy);
                length += toCopy;
                inlineBuf[length] = '\0';
            }
        }
    } else if (count) {
        LogMsg("Appending FixedString with nullptr");
    }
}
}   // namespace f4m_1426cf640

// 1.10.163: 0x1426cf870
namespace f4m_1426cf870 {
struct Element_1426cfc60 {
    char data[0x730];
};
struct Array_1426cf870 {
    char pad00[0x18];
    size_t count;                 // 18
    Element_1426cfc60 items[1];   // 20
};
void FUN_142672d70(Element_1426cfc60* element);

// Destroys the count elements of the inline array (FUN_142672d70).
void FUN_1426cf870(Array_1426cf870* array)
{
    for (size_t i = 0; i < array->count; ++i) {
        FUN_142672d70(&array->items[i]);
    }
}
}   // namespace f4m_1426cf870

// 1.10.163: 0x1426cfb10
namespace f4m_1426cfb10 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426cfb10 {
    uint8_t raw[0x730];
};

struct DynArray_1426cfb10;
extern void FUN_1426cfd40(DynArray_1426cfb10* self, size_t count);
extern void FUN_1426d0410(DynArray_1426cfb10* self, const Elem_1426cfb10& val);
extern void FUN_142672d70(Elem_1426cfb10* elem);

struct DynArray_1426cfb10 {
    Elem_1426cfb10* m_first;
    Elem_1426cfb10* m_last;
    Elem_1426cfb10* m_end;
    size_t m_inlineSize;
    Elem_1426cfb10 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426cfb10::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x239e0d5b450239ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426cfd40(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d0410(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142672d70(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426cfb10

// 1.10.163: 0x1426cfcb0
namespace f4m_1426cfcb0 {
size_t FUN_1426cfcb0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1840);
    const size_t maxSize = 0x239e0d5b450239ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1426cfcb0

// 1.10.163: 0x1426cfd10
namespace f4m_1426cfd10 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426cfd10(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426cfd10

// 1.10.163: 0x1426cfd30
namespace f4m_1426cfd30 {
// Does nothing (an empty override or callback).
void FUN_1426cfd30()
{
}
}   // namespace f4m_1426cfd30

// 1.10.163: 0x1426cfd40
namespace f4m_1426cfd40 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Object_142672d70 {
    unsigned long long storage[230];
    ~Object_142672d70();
};
typedef Object_142672d70 Element;
static_assert(sizeof(Element) == 0x730, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426ce950(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426ce950(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426cfd40 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426cfd40(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426cfd40::FUN_1426cfd40(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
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
}   // namespace f4m_1426cfd40

// 1.10.163: 0x1426cfe30
namespace f4m_1426cfe30 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426cfe30 {
    char data[0x730];
};
struct Vector_1426cfe30 {
    Element_1426cfe30* first;
    Element_1426cfe30* last;
    Element_1426cfe30* end;
};
size_t FUN_1426cfcb0(Vector_1426cfe30* vector, size_t count);
void FUN_1426cfd40(Vector_1426cfe30* vector, size_t capacity);

// Makes room for count more 0x730-byte elements (growth from FUN_1426cfcb0, reallocation by FUN_1426cfd40).
void FUN_1426cfe30(Vector_1426cfe30* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x239E0D5B450239 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426cfd40(vector, FUN_1426cfcb0(vector, size + count));
    }
}
}   // namespace f4m_1426cfe30

// 1.10.163: 0x1426cfed0
namespace f4m_1426cfed0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426cfed0 {
    uint64_t raw[0x730 / 8];
};

struct Vec_1426cfed0 {
    Elem_1426cfed0* first;
    Elem_1426cfed0* last;
    Elem_1426cfed0* end;

    void FUN_1426cfed0();
};

void FUN_142672d70(Elem_1426cfed0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426cfed0::FUN_1426cfed0() {
    Elem_1426cfed0* p = first;
    if (p) {
        for (Elem_1426cfed0* q = last; p != q; ++p) {
            if (p) {
                FUN_142672d70(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426cfed0

// 1.10.163: 0x1426cff70
namespace f4m_1426cff70 {
// FUN_1426cff70: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426cff70()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426cff70

// 1.10.163: 0x1426cffd0
namespace f4m_1426cffd0 {
void FUN_1426cf640(void* apThis);

void* FUN_1426cffd0(void* apThis)
{
	FUN_1426cf640(apThis);
	return apThis;
}
}   // namespace f4m_1426cffd0

// 1.10.163: 0x1426cfff0
namespace f4m_1426cfff0 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride730(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x730;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x730 + base;
    }
    return offset - 0x710 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426cfff0
