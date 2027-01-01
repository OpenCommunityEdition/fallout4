#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <intrin.h>

// @f4 0x1425f7550
// ?construct@?$StdAllocator@VBNetErrorResult@bnet@@@_impl@bnet@@QEAAXPEAVBNetErrorResult@3@AEBV43@@Z
namespace f4m_1425f7560 {
namespace bnet {
namespace _impl {
// src: PDB 1.10.155
template <class T>
class StdAllocator {
public:
    void construct(T* dest, const T& source);
};

namespace _detail {
// src: reasoned from FixedString::Append and the string copy constructor
template <class CharT, unsigned int N, bool B1, bool B2, class Alloc>
class FixedString {
public:
    FixedString(const FixedString& other) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(other.m_buffer, other.m_length);
    }

private:
    void Append(const CharT* text, unsigned __int64 count);
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    CharT m_buffer[N];
};
}
}

// src: PDB 1.10.155
class BNetErrorResult {
    // src: reasoned from the error value and bounded message copied together
    unsigned __int64 m_error;
    _impl::_detail::FixedString<char, 256, false, false, _impl::StdAllocator<char> > m_message;
};

namespace _impl {
// src: PDB 1.10.155
template <>
void StdAllocator<BNetErrorResult>::construct(BNetErrorResult* dest, const BNetErrorResult& source)
{
    ::new (dest) BNetErrorResult(source);
}
}
}
}   // namespace f4m_1425f7560

// @f4 0x1425f7710
// ?destroy@?$StdAllocator@V?$UniquePtr@VBaseCallback@bnet@@@bnet@@@_impl@bnet@@QEAAXPEAV?$UniquePtr@VBaseCallback@bnet@@@3@@Z
namespace f4m_1425f7720 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void impl_StdAllocator_destroy(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425f7720

// @f4 0x1425f7b90
// ?erase@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAA?AV?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VBNetErrorResult@bnet@@@std@@@std@@@2@V?$_Vector_
namespace f4m_1425f7ba0 {
struct Vec_1425f7ba0 {
    void* begin;
    void* end;
};
struct It_1425f7ba0 { void* p; };
// Empty iterator-category tag (std::_Ptr_cat style), passed by value to the move helper.
struct Tag_1425f7ba0 { };
inline Tag_1425f7ba0 PtrCat_1425f7ba0(void*, void*) { Tag_1425f7ba0 t; return t; }

void* std_Move(void* last, void* end, void* first, Tag_1425f7ba0 tag);

// vector erase(first, last)
void** std_vector_erase(Vec_1425f7ba0* self, void** result, It_1425f7ba0 first, void* last) {
    if (first.p == self->begin && last == self->end) {
        self->end = self->begin;
    } else if (first.p != last) {
        self->end = std_Move(last, self->end, first.p, PtrCat_1425f7ba0(last, first.p));
    }
    *result = first.p;
    return result;
}
}   // namespace f4m_1425f7ba0

// @f4 0x1425f7c00
// ?erase@?$vector@VBNetErrorResult@bnet@@V?$StdAllocator@VBNetErrorResult@bnet@@@_impl@2@@std@@QEAA?AV?$_Vector_iterator@V?$_Vector_val@U?$_Simple_types@VBNetErrorResult@bnet@@@std@@@std@@@2@V?$_Vector_
namespace f4m_1425f7c10 {
struct Record;
struct MovePolicy {};
struct RecordConstIterator
{
    Record* position;
};
struct RecordIterator
{
    Record* position;

    explicit RecordIterator(Record* record) : position(record) {}
};

struct RecordStorage
{
    Record* begin;
    Record* end;
    RecordIterator std_vector_erase_2(RecordConstIterator where);
};

Record* std_Move(Record* first, Record* last, Record* destination, MovePolicy policy);

RecordIterator RecordStorage::std_vector_erase_2(RecordConstIterator where)
{
    const size_t recordSize = 0x118;
    Record* next = reinterpret_cast<Record*>(reinterpret_cast<char*>(where.position) + recordSize);
    MovePolicy policy;
    std_Move(next, end, where.position, policy);
    end = reinterpret_cast<Record*>(reinterpret_cast<char*>(end) - recordSize);
    return RecordIterator(where.position);
}
}   // namespace f4m_1425f7c10

// @f4 0x1425f7d40
// ?lock@?$weak_ptr@PEAUHINSTANCE__@@@std@@QEBA?AV?$shared_ptr@PEAUHINSTANCE__@@@2@XZ
namespace f4m_1425f7d50 {
void std_Ptr_base_Reset0(__int64, __int64, __int64);

__int64 std_weak_ptr_lock(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    __int64 value;
    unsigned int value2;
    *(__int64*)obj2 = 0;
    *(__int64*)((char*)obj2 + 8) = 0;
    ptr = *(__int64*)((char*)obj + 8);
    value = *(__int64*)obj;
    if (ptr != 0) {
        value2 = *(int*)((char*)ptr + 8);
        if (value2 != 0) {
            again:
            if (_InterlockedCompareExchange((long*)((char*)ptr + 8), (long)(int)(value2 + 1), (long)(int)value2) != (int)value2) {
                value2 = *(int*)((char*)ptr + 8);
                if (value2 != 0) goto again;
                return obj2;
            }
            std_Ptr_base_Reset0(obj2, value, ptr);
        }
    }
    return obj2;
}
}   // namespace f4m_1425f7d50

// @f4 0x1425f7ef0
// ?push_back@?$FixedVector@H$03$00V?$StdAllocator@H@_impl@bnet@@@_impl@bnet@@QEAAXAEBH@Z
namespace f4m_1425f7f00 {
extern "C" void impl_FixedVector_CopyStaticToDynamic(void* self, uint64_t count);
extern "C" void std_vector_push_back(void* self, void* value);

struct Cls_1425f7f00 {
    void* begin;
    void* end;
    uint64_t unk10;
    uint64_t count;
    uint8_t unk20[0x1c];
    uint32_t inlineData[4];
};

extern "C" void impl_FixedVector_push_back(Cls_1425f7f00* self, void* value)
{
    if (self->begin == self->end) {
        uint64_t n = self->count + 1;
        if (n > 4) {
            impl_FixedVector_CopyStaticToDynamic(self, n);
            std_vector_push_back(self, value);
            self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
            return;
        }
        uint32_t* slot = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x1c + n * 4);
        if (slot != nullptr) {
            *slot = *static_cast<uint32_t*>(value);
        }
        ++self->count;
        return;
    }
    std_vector_push_back(self, value);
    self->count = (static_cast<uint8_t*>(self->end) - static_cast<uint8_t*>(self->begin)) >> 2;
}
}   // namespace f4m_1425f7f00

// @f4 0x1425f7f70
// ?push_back@?$FixedVector@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@$09$00V?$StdAllocator@PEAV?$OneToManyObserver@VConfigurationEntry@bnet@@@_impl@bnet@@@23@@_impl@bnet@@QEAAXAEBQE
namespace f4m_1425f7f80 {
extern void impl_FixedVector_CopyStaticToDynamic_2(void* self, uint64_t newCap);
extern void std_vector_push_back_2(void* self, const uint64_t* val);

void impl_FixedVector_push_back_2(void* self, const uint64_t* val)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint64_t* begin = *reinterpret_cast<uint64_t**>(base);
    uint64_t* end = *reinterpret_cast<uint64_t**>(base + 8);
    if (begin == end) {
        uint64_t nextCount = *reinterpret_cast<uint64_t*>(base + 0x18) + 1;
        if (nextCount > 0xa) {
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
}   // namespace f4m_1425f7f80
