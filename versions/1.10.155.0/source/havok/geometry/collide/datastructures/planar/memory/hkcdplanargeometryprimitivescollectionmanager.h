#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/thread/criticalsection/hkcriticalsection.h"

struct hkContainerHeapAllocator;
template <class T> class hkRefPtr;

namespace hkcdPlanarGeometryPrimitives {

template <class COLLECTION>
class CollectionManager : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(CollectionManager);
    CollectionManager();
    void getUnusedCollection(hkRefPtr<COLLECTION> &);
    void expandCollectionPoolBy(int, unsigned int);
    void setMaxSize(int);
    int m_maxSize;
    int m_lastReturnedCollectionId;
    hkArray<hkRefPtr<COLLECTION>, hkContainerHeapAllocator> m_collectionsArray;
    hkCriticalSection m_criticalSection;
};

}  // namespace hkcdPlanarGeometryPrimitives
