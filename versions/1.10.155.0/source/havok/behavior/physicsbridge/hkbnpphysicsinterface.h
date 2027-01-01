#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

template <class T>
struct hkbnpRefCountedId : public hkReferencedObject {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbnpRefCountedId(T);
    virtual ~hkbnpRefCountedId();
    T m_id;
};
