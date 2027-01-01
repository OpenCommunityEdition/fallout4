#pragma once

namespace bnet { struct NullOptT; template <class T, int U> class Optional; }
namespace bnet { namespace detail { template <class T> class Optional; }}

namespace bnet {

struct NullOptT {
    NullOptT();
};

namespace detail {

template <class T>
class Optional {
public:
    typedef T DataT;
    // TODO typedef DEPENDENT DataReturnT
    // TODO typedef DEPENDENT DataMoveT
    // TODO typedef DEPENDENT DataArgumentT
    typedef T & DataRefT;
    Optional(bnet::detail::Optional<T> && other);
    Optional(const bnet::detail::Optional<T> & other);
    Optional(bnet::NullOptT other);
    bnet::detail::Optional<T> & operator=(bnet::detail::Optional<T> &&);
    bnet::detail::Optional<T> & operator=(const bnet::detail::Optional<T> &);
    bnet::detail::Optional<T> & operator=(bnet::NullOptT);
    ~Optional();
    bool HasData() const;
    operator void *() const;
    T & GetData();
    // TODO GetData: DEPENDENT GetData()
    T & operator*();
    // TODO operator*: DEPENDENT operator*()
    const T * operator->() const;
    T * operator->();
private:
    const T & GetRefData() const;
    T & GetRefData();
    const T * GetPtrData() const;
    T * GetPtrData();
    void DestroyData();
    // TODO m_data: its type differs between instantiations, such as ?
    bool m_hasData;
};

}  // namespace detail

template <class T, int U>
class Optional : public bnet::detail::Optional<T> {
public:
    typedef bnet::detail::Optional<T> Base;
    Optional(bnet::Optional<T, 1> && other);
    Optional(const bnet::Optional<T, 1> & other);
    Optional(bnet::NullOptT other);
    bnet::Optional<T, 1> & operator=(bnet::Optional<T, 1> &&);
    bnet::Optional<T, 1> & operator=(const bnet::Optional<T, 1> &);
};

}  // namespace bnet
