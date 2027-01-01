#pragma once
#include <type_traits>
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/container/detail/iterator.h"

namespace bnet {

// A range of elements that belong to somebody else.
template <class T>
class ArrayView {
public:
    typedef const T value_type;
    typedef unsigned __int64 size_type;
    typedef value_type &reference;
    typedef value_type &const_reference;
    typedef value_type *pointer;
    typedef value_type *const_pointer;
    typedef value_type *iterator;
    typedef value_type *const_iterator;

    ArrayView() : m_array(nullptr), m_size(0) {}
    ArrayView(const T *array, unsigned __int64 size) : m_array(array), m_size(size) {}
    ArrayView(const T *first, const T *last) : m_array(first), m_size(last - first) {}

    const T *begin() const { return m_array; }
    const T *cbegin() const { return m_array; }
    const T *end() const { return m_array + m_size; }
    const T *cend() const { return m_array + m_size; }

    bool empty() const { return m_size == 0; }
    unsigned __int64 size() const { return m_size; }

    const T &operator[](unsigned __int64 index) const { return m_array[index]; }
    const T &front() const { return m_array[0]; }
    const T &back() const { return m_array[m_size - 1]; }
    const T *data() const { return m_array; }

private:
    const T *m_array;
    unsigned __int64 m_size;
};

template <class Range>
ArrayView<typename std::remove_const<typename std::remove_pointer<decltype(_impl::data(std::declval<const Range &>()))>::type>::type>
MakeView(const Range &range) {
    typedef typename std::remove_pointer<decltype(_impl::data(std::declval<const Range &>()))>::type ElementT;
    return ArrayView<typename std::remove_const<ElementT>::type>(_impl::data(range), _impl::size(range));
}

}  // namespace bnet
