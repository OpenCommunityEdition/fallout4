#pragma once

class hkFinishLoadedObjectFlag;
template <class T, int U, class V> struct hkHandle;
namespace hkTrait { template <int T> struct TraitBool; }

template <class T, int U, class V>
struct hkHandle {
    typedef T Type;
    bool operator==(hkHandle<T, U, V> other) const;
    char operator==(const hkTrait::TraitBool<1> & other) const;
    hkHandle();
    hkHandle(int v);
    hkHandle(hkFinishLoadedObjectFlag v);
    hkHandle<T, U, V> & operator=(hkHandle<T, U, V> other);
    bool operator!=(hkHandle<T, U, V> other) const;
    bool operator<(hkHandle<T, U, V>) const;
    bool operator<=(hkHandle<T, U, V> other) const;
    bool operator>(hkHandle<T, U, V>) const;
    bool operator>=(hkHandle<T, U, V>) const;
    T value() const;
    T valueUnchecked() const;
    bool isValid() const;
    static hkHandle<T, U, V> invalid();
protected:
    T m_value;
};
