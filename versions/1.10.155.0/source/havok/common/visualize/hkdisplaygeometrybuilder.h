#pragma once
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkDisplayGeometry;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkDisplayGeometryBuilder : public hkReferencedObject {
public:
    virtual void buildDisplayGeometries(const hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &) = 0;
    virtual hkBool buildPartialDisplayGeometries(const hkReferencedObject *, int &, hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &);
    virtual hkReferencedObject * getInitialContinueData(const hkReferencedObject *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
