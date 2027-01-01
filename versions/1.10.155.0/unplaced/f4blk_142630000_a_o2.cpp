#include "f4_common.h"
#include <algorithm>
#include <utility>
#include <vector>
#include <new>


// 1.10.163: 0x14263a2b0
namespace f4m_14263a2b0 {
struct Entry_14263a2b0 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28;
};
void FUN_14263a170(Entry_14263a2b0*, Entry_14263a2b0*, Entry_14263a2b0*);

void FUN_14263a2b0(Entry_14263a2b0* first, Entry_14263a2b0* middle, Entry_14263a2b0* last)
{
    if (last - first > 40) {
        __int64 step = (last - first + 1) / 8;
        FUN_14263a170(first, first + step, first + 2 * step);
        FUN_14263a170(middle - step, middle, middle + step);
        FUN_14263a170(last - 2 * step, last - step, last);
        FUN_14263a170(first + step, middle, last - step);
    } else {
        FUN_14263a170(first, middle, last);
    }
}
}   // namespace f4m_14263a2b0

// 1.10.163: 0x14263a3b0
namespace f4m_14263a3b0 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 10, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 48, "fixed string stride");


// src: the ten-character append helper and the backward traversal in the target.
String* FUN_14263a3b0(String* first, String* last, String* destinationEnd)
{
    while (first != last)
        *--destinationEnd = std::move(*--last);
    return destinationEnd;
}
}   // namespace f4m_14263a3b0
