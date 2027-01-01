#include "f4_common.h"
#include <stdarg.h>
#include <new>
#include <type_traits>
#include <utility>


// 1.10.163: 0x1426b3060
namespace f4m_1426b3060 {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void FUN_142621120(void* first, void* last, Alloc* al, Tag t);
void* FUN_1426a4930(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter FUN_1426b3060(Iter from, Iter to);
};

Iter Vec::FUN_1426b3060(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        FUN_142621120(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = FUN_1426a4930(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        FUN_142621120(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace f4m_1426b3060

// 1.10.163: 0x1426b3120
namespace f4m_1426b3120 {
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
    Iterator FUN_1426b3120(Iterator from, Iterator to);
};

Entry* FUN_1426a4a50(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142623e20(EntryArray* array, Entry* from, Entry* to);
void FUN_142624590(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1426b3120(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142624590(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_1426a4a50(to.position, last, from.position, from);
        FUN_142623e20(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1426b3120

// 1.10.163: 0x1426b31c0
namespace f4m_1426b31c0 {
struct _Elem_1426667f0 {
    uint8_t dummy;
};

struct EmptyTag {};

void FUN_142623e80(void* self, _Elem_1426667f0* first, _Elem_1426667f0* last);
_Elem_1426667f0* FUN_1426a4b80(_Elem_1426667f0* first, _Elem_1426667f0* last, _Elem_1426667f0* dest, EmptyTag tag);

struct VecIter {
    _Elem_1426667f0* ptr;
    VecIter(_Elem_1426667f0* p) : ptr(p) {}
};

struct Vec142666e70 {
    _Elem_1426667f0* first;
    _Elem_1426667f0* last;

    VecIter FUN_1426b31c0(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec142666e70::FUN_1426b31c0(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        FUN_142623e80(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        _Elem_1426667f0* newLast = FUN_1426a4b80(l.ptr, last, f.ptr, tag);
        FUN_142623e80(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace f4m_1426b31c0

// 1.10.163: 0x1426b3270
namespace f4m_1426b3270 {
struct Tag {
};

struct Alloc {
};

struct Iter {
    void* p;
    Iter(void* v) : p(v) {}
};

void FUN_142621370(void* first, void* last, Alloc* al, Tag t);
void* FUN_1426a4d30(void* first, void* last, void* dest, Tag t);

static inline Tag Cat(const Iter& a)
{
    return *(const Tag*)&a;
}

struct Vec {
    void* first;
    void* last;

    Iter FUN_1426b3270(Iter from, Iter to);
};

Iter Vec::FUN_1426b3270(Iter from, Iter to)
{
    Alloc al;
    if (from.p == first && to.p == last) {
        Tag t = Cat(from);
        FUN_142621370(first, last, &al, t);
        last = first;
    } else if (from.p != to.p) {
        Tag t1 = Cat(from);
        void* ptr = FUN_1426a4d30(to.p, last, from.p, t1);
        Tag t2 = Cat(from);
        FUN_142621370(ptr, last, &al, t2);
        last = ptr;
    }
    return from;
}
}   // namespace f4m_1426b3270

// 1.10.163: 0x1426b3330
namespace f4m_1426b3330 {
extern "C" void FUN_1426246e0(void* vec);

struct NonscalarPtrIteratorTag
{
};

extern "C" void* FUN_1426a4ef0(void* first, void* last, void* dest, NonscalarPtrIteratorTag tag);
extern "C" void FUN_142622cb0(void* note);

struct UgcReleaseNote
{
    char bytes[0x330];
};

struct NoteIterator
{
    UgcReleaseNote* ptr;
};

struct NoteVector
{
    UgcReleaseNote* first;
    UgcReleaseNote* last;
    UgcReleaseNote* capacity;

    NoteIterator FUN_1426b3330(NoteIterator first, NoteIterator last); // src: PDB 1.10.155
};

NoteIterator NoteVector::FUN_1426b3330(NoteIterator first, NoteIterator last)
{
    if (first.ptr == this->first && last.ptr == this->last)
        FUN_1426246e0(this);
    else if (first.ptr != last.ptr)
    {
        NonscalarPtrIteratorTag tag;
        UgcReleaseNote* moved = (UgcReleaseNote*)FUN_1426a4ef0(last.ptr, this->last, first.ptr, tag);
        UgcReleaseNote* end = this->last;

        for (UgcReleaseNote* node = moved; node != end; ++node)
        {
            if (node)
                FUN_142622cb0(node);
        }

        this->last = moved;
    }

    NoteIterator result;
    result.ptr = first.ptr;
    return result;
}
}   // namespace f4m_1426b3330
