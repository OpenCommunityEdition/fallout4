#pragma once
#include <iterator>
#include <type_traits>
#include <utility>
#include <vector>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/stdallocator.h"

namespace bnet {

namespace _impl {

template <class T, int Size, int Overflow, class Allocator>
struct FixedVectorTraits {
    // Stands for the memory of its own in an array that cannot have any.
    class FakeVector {
    public:
        typedef T *iterator;
        typedef const T *const_iterator;

        T *data() { return nullptr; }
        const T *data() const { return nullptr; }
        T *begin() { return nullptr; }
        const T *begin() const { return nullptr; }
        T *end() { return nullptr; }
        const T *end() const { return nullptr; }
        bool empty() const { return true; }
        void clear() {}
        T *erase(const T *) { return nullptr; }
        T *erase(const T *, const T *) { return nullptr; }
        void resize(unsigned __int64) {}
        void resize(unsigned __int64, const T &) {}
        void reserve(unsigned __int64) {}
        unsigned __int64 size() const { return 0; }
        unsigned __int64 capacity() const { return 0; }
        unsigned __int64 max_size() const { return 0; }
        T &operator[](unsigned __int64) { return *data(); }
        const T &operator[](unsigned __int64) const { return *data(); }
        void push_back(const T &) {}
        void pop_back() {}
        T &back() { return *data(); }
    };

    typedef typename std::conditional<Overflow, std::vector<T, Allocator>, FakeVector>::type DynamicBufferT;
};

// An array in a buffer of Size elements, which with Overflow moves to memory of its own when it gets longer.
template <class T, int Size, int Overflow = true, class Allocator = StdAllocator<T> >
class FixedVector : private FixedVectorTraits<T, Size, Overflow, Allocator>::DynamicBufferT {
    typedef typename FixedVectorTraits<T, Size, Overflow, Allocator>::DynamicBufferT DynamicBufferT;

public:
    typedef unsigned __int64 size_type;
    typedef T NodeT;
    typedef T value_type;
    typedef T *iterator;
    typedef const T *const_iterator;
    typedef T &reference;
    typedef const T &const_reference;

    static const unsigned __int64 CAPACITY = Size;

    FixedVector() : m_size(0) {}

    explicit FixedVector(unsigned __int64 count) : m_size(0) {
        resize(count);
    }

    FixedVector(const FixedVector &other) : m_size(0) {
        assign(other.begin(), other.end());
    }

    FixedVector(FixedVector &&other) : m_size(0) {
        Move(other);
    }

    template <class Iterator>
    FixedVector(Iterator first, Iterator last) : m_size(0) {
        assign(first, last);
    }

    ~FixedVector() {
        clear();
    }

    FixedVector &operator=(const FixedVector &other) {
        if (this != &other)
            assign(other.begin(), other.end());
        return *this;
    }

    FixedVector &operator=(FixedVector &&other) {
        if (this != &other) {
            clear();
            Move(other);
        }
        return *this;
    }

    template <class Iterator>
    void assign(Iterator first, Iterator last) {
        clear();
        const unsigned __int64 newSize = std::distance(first, last);
        if (newSize > capacity()) {
            GetRefDynamicBuffer().assign(first, last);
        } else {
            for (unsigned __int64 i = 0; i < newSize; ++i, ++first)
                Memory::PlacementNew<T>(StaticBuffer(i), *first);
        }
        m_size = newSize;
    }

    T &front() { return *begin(); }
    const T &front() const { return *begin(); }

    T &back() {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer()[m_size - 1] : *StaticBuffer(m_size - 1);
    }

    const T &back() const {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer()[m_size - 1] : *StaticBuffer(m_size - 1);
    }

    T *begin() { return data(); }
    const T *begin() const { return data(); }
    const T *cbegin() const { return data(); }
    T *end() { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() + m_size : StaticBuffer(m_size); }
    const T *end() const { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() + m_size : StaticBuffer(m_size); }
    const T *cend() const { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() + m_size : StaticBuffer(m_size); }

    unsigned __int64 capacity() const {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().capacity() : CAPACITY;
    }

    void clear() {
        if (!IsUsingDynamicBuffer())
            ClearStaticBuffer();
        else
            GetRefDynamicBuffer().clear();
        m_size = 0;
    }

    bool empty() const { return m_size == 0; }

    const T *data() const {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() : StaticBuffer(0);
    }

    T *data() {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() : StaticBuffer(0);
    }

    const T &operator[](unsigned __int64 index) const {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer()[index] : *StaticBuffer(index);
    }

    T &operator[](unsigned __int64 index) {
        return IsUsingDynamicBuffer() ? GetRefDynamicBuffer()[index] : *StaticBuffer(index);
    }

    const T &at(unsigned __int64 index) const { return (*this)[index]; }
    T &at(unsigned __int64 index) { return (*this)[index]; }

    void pop_back();

    void push_back(T &&val) {
        if (IsUsingDynamicBuffer()) {
            GetRefDynamicBuffer().push_back(std::move(val));
            m_size = GetRefDynamicBuffer().size();
            return;
        }
        const unsigned __int64 newSize = m_size + 1;
        if (newSize > CAPACITY) {
            CopyStaticToDynamic(newSize);
            GetRefDynamicBuffer().push_back(std::move(val));
            m_size = GetRefDynamicBuffer().size();
        } else {
            Memory::PlacementNew<T>(StaticBuffer(newSize - 1), std::move(val));
            ++m_size;
        }
    }

    void push_back(const T &val) {
        if (IsUsingDynamicBuffer()) {
            GetRefDynamicBuffer().push_back(val);
            m_size = GetRefDynamicBuffer().size();
            return;
        }
        const unsigned __int64 newSize = m_size + 1;
        if (newSize > CAPACITY) {
            CopyStaticToDynamic(newSize);
            GetRefDynamicBuffer().push_back(val);
            m_size = GetRefDynamicBuffer().size();
        } else {
            Memory::PlacementNew<T>(StaticBuffer(newSize - 1), val);
            ++m_size;
        }
    }

    T &emplace_back();
    void resize(unsigned __int64 count);
    void resize(unsigned __int64 count, const T &val);
    T *erase(const T *pos);
    T *erase(const T *first, const T *last);

    unsigned __int64 size() const { return m_size; }
    unsigned __int64 max_size() const;
    void reserve(unsigned __int64 count);
    void swap(FixedVector &other);

private:
    void Move(FixedVector &other) {
        if (other.IsUsingDynamicBuffer()) {
            GetRefDynamicBuffer() = other.MoveDynamicBuffer();
        } else {
            for (unsigned __int64 i = 0; i < other.m_size; ++i)
                Memory::PlacementNew<T>(StaticBuffer(i), std::move(*other.StaticBuffer(i)));
        }
        m_size = other.m_size;
        other.clear();
    }

    DynamicBufferT &GetRefDynamicBuffer() { return *this; }
    const DynamicBufferT &GetRefDynamicBuffer() const { return *this; }
    DynamicBufferT &&MoveDynamicBuffer() { return std::move(GetRefDynamicBuffer()); }

    typename DynamicBufferT::iterator MakeDynamicIterator(const T *it);
    T *MakeStaticIterator(typename DynamicBufferT::iterator it);

    T *StaticBuffer(unsigned __int64 index) { return reinterpret_cast<T *>(m_buffer) + index; }
    const T *StaticBuffer(unsigned __int64 index) const { return reinterpret_cast<const T *>(m_buffer) + index; }

    void ClearStaticBuffer() {
        for (unsigned __int64 i = 0; i < m_size; ++i)
            StaticBuffer(i)->~T();
    }

    void CopyStaticToDynamic(unsigned __int64 newSize) {
        GetRefDynamicBuffer().reserve(newSize);
        for (unsigned __int64 i = 0; i < m_size; ++i)
            GetRefDynamicBuffer().push_back(std::move(*StaticBuffer(i)));
        ClearStaticBuffer();
    }

    bool IsUsingDynamicBuffer() const { return !GetRefDynamicBuffer().empty(); }

    static bool IsOverflowEnabled() { return Overflow; }

    unsigned __int64 m_size;
    unsigned char m_buffer[sizeof(T) * Size];
};

}  // namespace _impl

}  // namespace bnet
