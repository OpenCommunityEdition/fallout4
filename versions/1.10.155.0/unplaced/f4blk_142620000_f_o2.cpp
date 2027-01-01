#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include <new>


// 1.10.163: 0x14262f2b0
namespace f4m_14262f2b0 {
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
typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 96, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_14262f2b0(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_14262f2b0
