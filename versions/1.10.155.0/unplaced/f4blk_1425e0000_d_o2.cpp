#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <xutility>
#include <intrin.h>


// 1.10.163: 0x1425ed090
namespace f4m_1425ed090 {
// Job smart pointer: the object plus the function that destroys it.
struct UniquePtrJob
{
    void* object;
    void (*destroy)(void*);
};

// bnet::_impl::FixedVector<bnet::UniquePtr<bnet::Job>, 10, 1,
//     bnet::_impl::StdAllocator<bnet::UniquePtr<bnet::Job>>>  // src: PDB 1.10.155
class FixedVector
{
public:
    UniquePtrJob* first;     // heap storage begin
    UniquePtrJob* last;      // heap storage end
    UniquePtrJob* allocated; // heap storage capacity end
    size_t inlineCount;
    UniquePtrJob inlineItems[10];
};

// std::vector<bnet::UniquePtr<bnet::Job>, bnet::_impl::StdAllocator<...>>::clear
void FUN_1425ed130();

// Empties the vector's heap storage when it spilled, otherwise destroys the
// objects in the inline slots one by one.  // src: PDB 1.10.155
void FUN_1425ed090(FixedVector* a)
{
    if (a->first == a->last)
    {
        size_t i = 0;
        if (i < a->inlineCount)
        {
            UniquePtrJob* item = a->inlineItems;
            do
            {
                if (item->destroy != nullptr)
                    item->destroy(item->object);
                item->object = nullptr;
                ++i;
                ++item;
            } while (i < a->inlineCount);
        }
        else
        {
            a->inlineCount = 0;
            return;
        }
        a->inlineCount = 0;
    }
    else
    {
        FUN_1425ed130();
        a->inlineCount = 0;
    }
}
}   // namespace f4m_1425ed090

// 1.10.163: 0x1425ed130
namespace f4m_1425ed130 {
struct Object_1425ed130;
struct Object2_1425ed130;

struct Object_1425ed130
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2_1425ed130
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void FUN_1425ed130(Object_1425ed130* apArg1)
{
    Object2_1425ed130* end = (Object2_1425ed130*)apArg1->m8;
    Object2_1425ed130* cur = (Object2_1425ed130*)apArg1->m0;
    if (cur != end)
    {
        do
        {
            if (cur != 0)
            {
                if (cur->m8 != 0)
                {
                    ((void* (*)(void*))cur->m8)(cur->m0);
                }
                cur->m0 = 0;
            }
            ++cur;
        } while (cur != end);
    }
    apArg1->m8 = apArg1->m0;
}
}   // namespace f4m_1425ed130

// 1.10.163: 0x1425ed250
namespace f4m_1425ed250 {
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
    Iterator FUN_1425ed250(Iterator from, Iterator to);
};

Entry* FUN_1425ebb40(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_1425b0c30(EntryArray* array, Entry* from, Entry* to);
void FUN_1425ed130(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_1425ed250(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_1425ed130(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_1425ebb40(to.position, last, from.position, from);
        FUN_1425b0c30(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_1425ed250
