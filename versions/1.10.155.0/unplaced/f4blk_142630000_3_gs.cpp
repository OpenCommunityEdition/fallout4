#include "f4_common.h"
#include <vector>
#include <new>


// 1.10.163: 0x142633270
namespace f4m_142633270 {
extern "C" void (*DAT_1465a34c0)(void*);

namespace bnet
{

struct HeapCharBuffer
{
    char* m_first;
    char* m_last;
    char* m_end;

    ~HeapCharBuffer()
    {
        if (m_first)
        {
            DAT_1465a34c0(m_first);
        }
    }

    size_t Capacity() const
    {
        return static_cast<size_t>(m_end - m_first);
    }
};

struct FixedString128
{
    HeapCharBuffer m_heap;
    size_t m_length;
    char m_inline[0x80];

    const char* CStr() const
    {
        return m_heap.Capacity() ? m_heap.m_first : m_inline;
    }
};

struct StringSlice
{
    const char* m_data;
    size_t m_length;

    FixedString128 FUN_142634be0() const;
};

}

uint32_t FUN_142634440(const char* apPlatformName);

uint32_t FUN_142633270(const bnet::StringSlice& arSlice)
{
    return FUN_142634440(bnet::StringSlice(arSlice).FUN_142634be0().CStr());
}
}   // namespace f4m_142633270

// 1.10.163: 0x142633d20
namespace f4m_142633d20 {
extern void (*DAT_1465a34c0)(void*);     // bnet free hook

namespace bnet {
namespace _impl {

template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type) { DAT_1465a34c0(p); }
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    const C* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }

    std::vector<C, Alloc> m_data;   // 0x00
    size_t m_length;                // 0x18
    C m_buffer[N];                  // 0x20
};

}

template <int N, int A, int B, class Alloc>
class FixedString : public _detail::FixedString<char, N, A, B, Alloc>
{
};

}
}

typedef bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> > FixedString128;

struct Source_142633d20
{
    FixedString128 FUN_142634be0() const;
};

int FUN_142634440(const char* apString);

struct Owner_142633d20
{
    int FUN_142633d20(const Source_142633d20& arSource);
};

int Owner_142633d20::FUN_142633d20(const Source_142633d20& arSource)
{
    return FUN_142634440(arSource.FUN_142634be0().c_str());
}
}   // namespace f4m_142633d20
