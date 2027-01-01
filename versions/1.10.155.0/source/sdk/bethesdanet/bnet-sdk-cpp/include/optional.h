#pragma once
#include <type_traits>
#include <utility>
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/assertion.h"
#include "sdk/bethesdanet/bnet-sdk-cpp/include/impl/memory/memory.h"

#undef BNET_FILE
#define BNET_FILE "g:\\_f4\\code\\gamesln\\sdk\\bethesdanet\\bnet-sdk-cpp\\include\\Optional.h"

namespace bnet {

struct NullOptT {
    NullOptT() {}
};

namespace detail {

template <class T>
class Optional {
public:
    typedef T DataT;
    typedef typename std::conditional<std::is_scalar<T>::value, T, const T &>::type DataReturnT;
    typedef typename std::conditional<std::is_scalar<T>::value, T, T &&>::type DataMoveT;
    typedef typename std::conditional<std::is_scalar<T>::value, T, const T &>::type DataArgumentT;
    typedef T &DataRefT;

    Optional(NullOptT = NullOptT()) : m_hasData(false) {}

    Optional(const Optional &other) : m_hasData(other.m_hasData) {
        if (other.m_hasData)
            _impl::Memory::PlacementNew<T>(&m_data, *other.GetPtrData());
    }

    Optional(Optional &&other) : m_hasData(other.m_hasData) {
        if (other.m_hasData)
            _impl::Memory::PlacementNew<T>(&m_data, std::move(*other.GetPtrData()));
    }

    Optional &operator=(NullOptT) {
        if (m_hasData)
            DestroyData();
        return *this;
    }

    Optional &operator=(const Optional &other);
    Optional &operator=(Optional &&other);

    template <class U>
    Optional &operator=(U &&data) {
        if (m_hasData) {
            GetRefData() = std::forward<U>(data);
        } else {
            _impl::Memory::PlacementNew<T>(&m_data, std::forward<U>(data));
            m_hasData = true;
        }
        return *this;
    }

    ~Optional() {
        if (HasData())
            DestroyData();
    }

    bool HasData() const { return m_hasData; }

    operator void *() const { return HasData() ? const_cast<T *>(GetPtrData()) : nullptr; }

    DataReturnT GetData() const {
        BNET_ASSERT(192, HasData(), "Optional did not have valid data, check HasData()");
        return GetRefData();
    }

    T &GetData() {
        BNET_ASSERT(202, HasData(), "Optional did not have valid data, check HasData()");
        return GetRefData();
    }

    DataReturnT operator*() const { return GetData(); }
    T &operator*() { return GetData(); }
    const T *operator->() const { return &GetRefData(); }
    T *operator->() { return &GetRefData(); }

private:
    T &GetRefData() {
        BNET_ASSERT(322, HasData(), "Optional did not have valid data, fix the implementation!");
        return const_cast<T &>(static_cast<const Optional *>(this)->GetRefData());
    }

    const T &GetRefData() const {
        BNET_ASSERT(327, HasData(), "Optional did not have valid data, fix the implementation!");
        return *GetPtrData();
    }

    T *GetPtrData() { return reinterpret_cast<T *>(&m_data); }
    const T *GetPtrData() const { return reinterpret_cast<const T *>(&m_data); }

    void DestroyData() {
        BNET_ASSERT(342, HasData(), "Optional did not have valid data, fix the implementation!");
        _impl::Memory::PlacementDelete(&GetRefData());
        m_hasData = false;
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type m_data;
    bool m_hasData;
};

}  // namespace detail

template <class T, int IsCopyable>
class Optional : public detail::Optional<T> {
public:
    typedef detail::Optional<T> Base;

    Optional(NullOptT other = NullOptT()) : Base(other) {}
    Optional(const Optional &other) : Base(other) {}
    Optional(Optional &&other) : Base(std::move(other)) {}

    Optional &operator=(const Optional &other) {
        Base::operator=(other);
        return *this;
    }

    Optional &operator=(Optional &&other) {
        Base::operator=(std::move(other));
        return *this;
    }

    template <class U>
    Optional &operator=(U &&data) {
        Base::operator=(std::forward<U>(data));
        return *this;
    }
};

}  // namespace bnet
