#pragma once

namespace bnet { namespace _impl { template <class T, int U, int V, class W> class FixedVector; }}

namespace bnet {

namespace _impl {

template <class T, int U, int V, class W>
struct FixedVectorTraits {
    class FakeVector {
    public:
        typedef T * iterator;
        typedef const T * const_iterator;
        const T * data() const;
        T * data();
        const T * begin() const;
        T * begin();
        const T * end() const;
        T * end();
        bool empty() const;
        void clear();
        T * erase(const T *, const T *);
        T * erase(const T *);
        void resize(unsigned __int64, const T &);
        void resize(unsigned __int64);
        void reserve(unsigned __int64);
        unsigned __int64 size() const;
        unsigned __int64 capacity() const;
        unsigned __int64 max_size() const;
        T & operator[](unsigned __int64);
        const T & operator[](unsigned __int64) const;
        void push_back(const T &);
        void pop_back();
        T & back();
    };
    // TODO typedef DEPENDENT DynamicBufferT
};

template <class T, int U, int V, class W>
class FixedVector : private DEPENDENT {
    // TODO typedef DEPENDENT DynamicBufferT
public:
    typedef unsigned __int64 size_type;
    typedef T NodeT;
    typedef T value_type;
    typedef T * iterator;
    typedef const T * const_iterator;
    typedef T & reference;
    typedef const T & const_reference;
    FixedVector(bnet::_impl::FixedVector<T, U, V, W> &&);
    FixedVector(const bnet::_impl::FixedVector<T, U, V, W> &);
    FixedVector(unsigned __int64);
    FixedVector();
    ~FixedVector();
    bnet::_impl::FixedVector<T, U, V, W> & operator=(const bnet::_impl::FixedVector<T, U, V, W> &);
    bnet::_impl::FixedVector<T, U, V, W> & operator=(bnet::_impl::FixedVector<T, U, V, W> &&);
    const T & front() const;
    T & front();
    const T & back() const;
    T & back();
    const T * begin() const;
    T * begin();
    const T * cbegin() const;
    const T * end() const;
    T * end();
    const T * cend() const;
    unsigned __int64 capacity() const;
    void clear();
    bool empty() const;
    const T * data() const;
    T * data();
    const T & operator[](unsigned __int64) const;
    T & operator[](unsigned __int64);
    const T & at(unsigned __int64) const;
    T & at(unsigned __int64);
    void pop_back();
    void push_back(const T & val);
    void push_back(T && val);
    T & emplace_back();
    void resize(unsigned __int64, const T &);
    void resize(unsigned __int64);
    T * erase(const T *, const T *);
    T * erase(const T *);
    unsigned __int64 size() const;
    unsigned __int64 max_size() const;
    void reserve(unsigned __int64);
    void swap(bnet::_impl::FixedVector<T, U, V, W> &);
    // TODO GetRefDynamicBuffer: const DEPENDENT & GetRefDynamicBuffer()
    // TODO GetRefDynamicBuffer: DEPENDENT & GetRefDynamicBuffer()
    // TODO MoveDynamicBuffer: DEPENDENT && MoveDynamicBuffer()
    // TODO MakeDynamicIterator: DEPENDENT MakeDynamicIterator(const T *)
    // TODO MakeStaticIterator: T * MakeStaticIterator(DEPENDENT)
private:
    const T * StaticBuffer(unsigned __int64 index) const;
    T * StaticBuffer(unsigned __int64 index);
    void ClearStaticBuffer();
    void CopyStaticToDynamic(unsigned __int64 newSize);
    bool IsUsingDynamicBuffer() const;
    static bool IsOverflowEnabled();
public:
    static const unsigned __int64 CAPACITY;
    // TODO m_buffer: its type differs between instantiations, such as unsigned char[256]
private:
    unsigned __int64 m_size;
};

}  // namespace _impl

}  // namespace bnet
