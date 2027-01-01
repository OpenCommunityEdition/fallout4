#pragma once

namespace bnet {

template <class T>
class ArrayView {
public:
    typedef const T value_type;
    typedef unsigned __int64 size_type;
    typedef const T & reference;
    typedef const T & const_reference;
    typedef const T * pointer;
    typedef const T * const_pointer;
    typedef const T * iterator;
    typedef const T * const_iterator;
    ArrayView(const T * array, const T * size);
    ArrayView(const T * array, unsigned __int64 size);
    ArrayView();
    const T * begin() const;
    const T * cbegin() const;
    const T * end() const;
    const T * cend() const;
    bool empty() const;
    unsigned __int64 size() const;
    const T & operator[](unsigned __int64) const;
    const T & front() const;
    const T & back() const;
    const T * data() const;
private:
    const T * m_array;
    unsigned __int64 m_size;
};

}  // namespace bnet
