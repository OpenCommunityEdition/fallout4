#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkBool;
class hkDisplayGeometry;
struct hkContainerHeapAllocator;
template <class T, class Allocator> class hkArray;

class hkDisplayGeometryBuilder : public hkReferencedObject {
public:
    virtual void buildDisplayGeometries(const hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &) = 0;
    virtual hkBool buildPartialDisplayGeometries(const hkReferencedObject *, int &, hkReferencedObject *, hkArray<hkDisplayGeometry *, hkContainerHeapAllocator> &);
    virtual hkReferencedObject *getInitialContinueData(const hkReferencedObject *) { return 0; }
    HK_DECLARE_CLASS_ALLOCATOR(hkDisplayGeometryBuilder);
};
