#pragma once

namespace bnet { namespace _impl { template <class T> class StdAllocator; }}

namespace bnet {

namespace _impl {

template <class T>
class StdAllocator {
public:
    template <class U>
    struct rebind {
        typedef bnet::_impl::StdAllocator<U> other;
    };
    typedef T value_type;
    typedef T * pointer;
    typedef const T * const_pointer;
    typedef unsigned __int64 size_type;
    typedef __int64 difference_type;
    StdAllocator(bnet::_impl::StdAllocator<T> &&);
    StdAllocator(const bnet::_impl::StdAllocator<T> &);
    StdAllocator();
    bnet::_impl::StdAllocator<T> & operator=(bnet::_impl::StdAllocator<T> &&);
    bnet::_impl::StdAllocator<T> & operator=(const bnet::_impl::StdAllocator<T> &);
    T * allocate(unsigned __int64 count);
    void deallocate(T *, unsigned __int64);
    unsigned __int64 max_size() const;
    bool operator==(const bnet::_impl::StdAllocator<T> &) const;
    bool operator!=(const bnet::_impl::StdAllocator<T> &) const;
    void construct(T * ptr, T && other);
    void construct(T * ptr, const T & other);
    void destroy(T * ptr);
};

template <class T>
class StdAllocatorNoConstruct {
public:
    typedef T value_type;
};

}  // namespace _impl

}  // namespace bnet
