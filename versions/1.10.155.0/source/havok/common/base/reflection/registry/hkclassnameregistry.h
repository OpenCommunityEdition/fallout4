#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkClassNameRegistry : public hkReferencedObject {
public:
    virtual const char *getName() const = 0;
    virtual const hkClass *getClassByName(const char *) const = 0;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkClassNameRegistry);
};
