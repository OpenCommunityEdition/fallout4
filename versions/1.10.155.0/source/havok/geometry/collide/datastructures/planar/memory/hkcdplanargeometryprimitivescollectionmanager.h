#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"

struct hkContainerHeapAllocator;
template <class T> class hkRefPtr;

namespace hkcdPlanarGeometryPrimitives {

template <class T>
class CollectionManager : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    CollectionManager();
    void getUnusedCollection(hkRefPtr<T> &);
    void expandCollectionPoolBy(int, unsigned int);
    void setMaxSize(int);
    int m_maxSize;
    int m_lastReturnedCollectionId;
    hkArray<hkRefPtr<T>, hkContainerHeapAllocator> m_collectionsArray;
    hkCriticalSection m_criticalSection;
};

}  // namespace hkcdPlanarGeometryPrimitives
