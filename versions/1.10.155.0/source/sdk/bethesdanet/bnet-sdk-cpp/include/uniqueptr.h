#pragma once
#include <type_traits>
#include <utility>

namespace bnet {

namespace _impl {
class UniquePtrFactory;
}

// Owns an object of the SDK, which _impl::UniquePtrFactory gives to it together with the function that deletes it.
template <class T>
class UniquePtr {
    template <class U> friend class UniquePtr;
    friend class _impl::UniquePtrFactory;

public:
    typedef void (*Deleter)(T *);

    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(void *) : m_ptr(nullptr), m_deleter(nullptr) {}

    ~UniquePtr() {
        reset();
    }

    T *get() const { return m_ptr; }

    T *release() {
        T *ptr = m_ptr;
        m_ptr = nullptr;
        return ptr;
    }

    T &operator*() const { return *m_ptr; }
    T *operator->() const { return m_ptr; }
    T &operator[](unsigned __int64 index) const { return m_ptr[index]; }

    bool operator==(const void *ptr) const { return m_ptr == ptr; }
    bool operator!=(const void *ptr) const { return m_ptr != ptr; }

    UniquePtr(UniquePtr &&other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = nullptr;
        other.m_deleter = nullptr;
    }

    template <class U>
    UniquePtr(UniquePtr<U> &&other, typename std::enable_if<std::is_convertible<U *, T *>::value, void *>::type * = nullptr);

    void swap(UniquePtr &other) {
        Deleter deleter = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = deleter;
        T *ptr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = ptr;
    }

    void reset() {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }

    UniquePtr &operator=(UniquePtr &&other) {
        swap(other);
        other.reset();
        return *this;
    }

protected:
    UniquePtr(T *ptr, Deleter deleter);

    template <class U, class V>
    static UniquePtr<U> StaticCast(UniquePtr<V> &&ptr, void (*newDeleter)(U *)) {
        UniquePtr<U> result;
        result.m_ptr = static_cast<U *>(ptr.release());
        result.m_deleter = newDeleter;
        return std::move(result);
    }

private:
    UniquePtr(const UniquePtr &other);
    UniquePtr &operator=(const UniquePtr &other);

    T *m_ptr;
    Deleter m_deleter;
};

template <class T>
template <class U>
UniquePtr<T>::UniquePtr(UniquePtr<U> &&other, typename std::enable_if<std::is_convertible<U *, T *>::value, void *>::type *)
    : m_ptr(other.m_ptr), m_deleter(reinterpret_cast<Deleter>(other.m_deleter)) {
    other.m_ptr = nullptr;
    other.m_deleter = nullptr;
}

}  // namespace bnet
