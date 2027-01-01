#include "f4_common.h"
#include <vector>
#include <new>
#include <type_traits>
#include <memory>
#include <stdint.h>
#include <cstdint>


// 1.10.163: 0x14268a1c0
namespace f4m_14268a1c0 {
struct Element64
{
    void* text;
    unsigned __int64 length;
    unsigned __int64 capacity;
    char pad[0x28];
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void FUN_14268a1c0();  // std::vector<FixedString>::clear  // src: PDB 1.10.155
};

extern void (*DAT_1465a34c0)(void* text);

void Element64Vector::FUN_14268a1c0()
{
    Element64* const lastElement = last;
    if (first != lastElement)
    {
        Element64* element = first;
        do
        {
            if (element != nullptr && element->text != nullptr)
            {
                DAT_1465a34c0(element->text);
                element->text = nullptr;
                element->length = 0;
                element->capacity = 0;
            }
            ++element;
        } while (element != lastElement);
        last = first;
    }
    else
    {
        last = first;
    }
}
}   // namespace f4m_14268a1c0

// 1.10.163: 0x14268a380
namespace f4m_14268a380 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_14268a380(Iterator from, Iterator to);
};

Entry* FUN_142687770(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142689ce0(EntryArray* array, Entry* from, Entry* to);
void FUN_14268a1c0(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_14268a380(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_14268a1c0(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142687770(to.position, last, from.position, from);
        FUN_142689ce0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_14268a380

// 1.10.163: 0x14268af70
namespace f4m_14268af70 {
struct _Vec_14268af70 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14268af70 {
    _Vec_14268af70 a;
    uint8_t pad18[0x30];
    _Vec_14268af70 b;
    uint8_t pad_tail[0x138];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14268af70(_Vec_14268af70* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14268af70(_Elem_14268af70* e) {
    if (e) {
        ClearVec_14268af70(&e->b);
        ClearVec_14268af70(&e->a);
    }
}

// Destroys vector pairs across [0x48] stride 0x198.
// src: reasoned name
void DestroyRange_14268af70(_Elem_14268af70* first, _Elem_14268af70* last) {
    for (; first != last; ++first) {
        DestroyElem_14268af70(first);
    }
}
}   // namespace f4m_14268af70
