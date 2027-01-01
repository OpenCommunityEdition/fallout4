#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkClassNameRegistry : public hkReferencedObject {
public:
    virtual const char * getName() const = 0;
    virtual const hkClass * getClassByName(const char *) const = 0;
    virtual void getClasses(hkArray<const hkClass *, hkContainerHeapAllocator> &) const = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
