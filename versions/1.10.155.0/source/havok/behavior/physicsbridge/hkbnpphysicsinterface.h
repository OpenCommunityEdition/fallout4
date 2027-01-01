#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

template <class T>
struct hkbnpRefCountedId : public hkReferencedObject {
    HK_DECLARE_CLASS_ALLOCATOR(hkbnpRefCountedId);
    hkbnpRefCountedId(T);
    virtual ~hkbnpRefCountedId();
    T m_id;
};
