#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"

// An index with a type of its own. DISCRIMINANT only tells the handles of different things apart.
template <class TYPE, TYPE INVALID_VALUE, class DISCRIMINANT>
struct hkHandle {
    typedef TYPE Type;
    bool operator==(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value == other.m_value; }
    HK_DECLARE_POD_TYPE();
    hkHandle() {}
    explicit hkHandle(int v) : m_value(static_cast<TYPE>(v)) {}
    hkHandle(hkFinishLoadedObjectFlag) {}
    hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> &operator=(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) {
        m_value = other.m_value;
        return *this;
    }

    bool operator!=(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value != other.m_value; }
    bool operator<(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value < other.m_value; }
    bool operator<=(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value <= other.m_value; }
    bool operator>(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value > other.m_value; }
    bool operator>=(hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> other) const { return m_value >= other.m_value; }
    TYPE value() const { return m_value; }
    TYPE valueUnchecked() const { return m_value; }
    bool isValid() const { return m_value != static_cast<TYPE>(INVALID_VALUE); }
    static hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> invalid() { return hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT>(INVALID_VALUE); }
protected:
    TYPE m_value;
};
