#pragma once

namespace bnet { template <class T> class UniquePtr; }

namespace bnet {

template <class T>
class UniquePtr {
public:
    typedef void (*Deleter)(T *);
private:
    UniquePtr(const bnet::UniquePtr<T> & other);
protected:
    UniquePtr(T * ptr, void (*deleter)(T *));
public:
    UniquePtr(bnet::UniquePtr<T> && other);
    UniquePtr(void * other);
    UniquePtr();
    ~UniquePtr();
    T * get() const;
    void swap(bnet::UniquePtr<T> & other);
    void reset();
    T * release();
    T & operator*() const;
    T * operator->() const;
    T & operator[](unsigned __int64) const;
private:
    bnet::UniquePtr<T> & operator=(const bnet::UniquePtr<T> & other);
public:
    bnet::UniquePtr<T> & operator=(bnet::UniquePtr<T> && other);
    bool operator==(const void *) const;
    bool operator!=(const void * ptr) const;
private:
    T * m_ptr;
    void (*m_deleter)(T *);
};

}  // namespace bnet
