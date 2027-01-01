#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkxAnimatedFloat : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkxAnimatedFloat(hkFinishLoadedObjectFlag);
    hkxAnimatedFloat();
    virtual const hkClass * getClassType() const;
    static const hkInternalClassMember Members[0];
    hkArray<float, hkContainerHeapAllocator> m_floats;  // 0x10
    hkEnum<hkxAttribute::Hint, unsigned char> m_hint;  // 0x20
};
