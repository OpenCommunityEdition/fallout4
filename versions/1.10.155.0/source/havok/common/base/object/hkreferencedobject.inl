#pragma once
#include "havok/common/base/thread/atomic/hkatomicprimitives_win32.inl"

inline hkReferencedObject::hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

inline hkReferencedObject::hkReferencedObject(const hkReferencedObject &) : hkBaseObject(), m_memSizeAndRefCount(0xffff0001) {}

inline void hkReferencedObject::operator=(const hkReferencedObject &) {}

inline int hkReferencedObject::getReferenceCount() const {
    return reinterpret_cast<const unsigned short *>(&m_memSizeAndRefCount)[0];
}

inline int hkReferencedObject::getMemorySizeAndFlags() const {
    return reinterpret_cast<const unsigned short *>(&m_memSizeAndRefCount)[1];
}

inline int hkReferencedObject::getAllocatedSize() const {
    return getMemorySizeAndFlags() & 0x7fff;
}

inline void hkReferencedObject::setMemorySizeAndFlags(int newMemSizeAndFlags) {
    unsigned int oldValue;
    unsigned int newValue;
    do {
        oldValue = m_memSizeAndRefCount;
        newValue = (newMemSizeAndFlags << 16) | (oldValue & 0xffff);
    } while (!hkAtomic::compareAndSwap(&m_memSizeAndRefCount, oldValue, newValue));
}

inline void hkReferencedObject::setReferenceCount(int newRefCount) {
    unsigned int oldValue;
    unsigned int newValue;
    do {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xffff0000) | (newRefCount & 0xffff);
    } while (!hkAtomic::compareAndSwap(&m_memSizeAndRefCount, oldValue, newValue));
}

inline void hkReferencedObject::setMemorySizeFlagsAndReferenceCount(int newMemSizeAndFlags, int newRefCount) {
    unsigned int newValue = (newMemSizeAndFlags << 16) | (newRefCount & 0xffff);
    unsigned int oldValue;
    do {
        oldValue = m_memSizeAndRefCount;
    } while (!hkAtomic::compareAndSwap(&m_memSizeAndRefCount, oldValue, newValue));
}

inline void hkReferencedObject::addReference() const {
    if (getMemorySizeAndFlags() != 0) {
            unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
        } while (!hkAtomic::compareAndSwap(&m_memSizeAndRefCount, oldValue, newValue));
    }
}

inline void hkReferencedObject::removeReference() const {
    if (getMemorySizeAndFlags() != 0) {
            unsigned int oldValue;
        unsigned int newValue;
        do {
            oldValue = m_memSizeAndRefCount;
            newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
        } while (!hkAtomic::compareAndSwap(&m_memSizeAndRefCount, oldValue, newValue));
        if ((newValue & 0xffff) == 0) {
            deleteThisReferencedObject();
        }
    }
}
