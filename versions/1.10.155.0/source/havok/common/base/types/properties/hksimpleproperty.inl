#pragma once

inline void hkSimplePropertyValue::setReal(const float r) {
    union {
        float r;
        unsigned int u;
    } u;
    u.r = r;
    m_data = u.u;
}

inline void hkSimplePropertyValue::setInt(const int i) {
    m_data = i;
}

inline void hkSimplePropertyValue::setPtr(void *p) {
    m_data = reinterpret_cast<unsigned __int64>(p);
}

inline void hkSimplePropertyValue::setUint64(unsigned __int64 i) {
    m_data = i;
}

inline hkSimplePropertyValue::hkSimplePropertyValue(const int p) {
    setInt(p);
}

inline hkSimplePropertyValue::hkSimplePropertyValue(const unsigned int p) {
    setInt(p);
}

inline hkSimplePropertyValue::hkSimplePropertyValue(const float p) {
    setReal(p);
}

inline hkSimplePropertyValue::hkSimplePropertyValue(void *p) {
    setPtr(p);
}

inline hkSimplePropertyValue::hkSimplePropertyValue(unsigned __int64 p) {
    setUint64(p);
}

inline float hkSimplePropertyValue::getReal() const {
    union {
        float r;
        unsigned int u;
    } u;
    u.u = static_cast<unsigned int>(m_data);
    return u.r;
}

inline int hkSimplePropertyValue::getInt() const {
    return static_cast<int>(m_data);
}

inline void *hkSimplePropertyValue::getPtr() const {
    return reinterpret_cast<void *>(m_data);
}

inline unsigned __int64 hkSimplePropertyValue::getUint64() const {
    return m_data;
}
