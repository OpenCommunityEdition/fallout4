#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/dispatch/broadphase/hkpnullbroadphaselistener.h"

class hkpBroadPhaseHandlePair;
class hkpBroadPhaseListener;
class hkpCollidableCollidableFilter;
class hkpTypedBroadPhaseHandlePair;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpTypedBroadPhaseDispatcher {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpTypedBroadPhaseDispatcher);
    hkpTypedBroadPhaseDispatcher();
    ~hkpTypedBroadPhaseDispatcher();
    static void removeDuplicates(hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &, hkArray<hkpBroadPhaseHandlePair, hkContainerHeapAllocator> &);
    void addPairs(hkpTypedBroadPhaseHandlePair *, int, const hkpCollidableCollidableFilter *) const;
    void removePairs(hkpTypedBroadPhaseHandlePair *, int) const;
    hkpBroadPhaseListener *getBroadPhaseListener(int, int);
    void setBroadPhaseListener(hkpBroadPhaseListener *, int, int);
    hkpBroadPhaseListener *getNullBroadPhaseListener();
protected:
    hkpBroadPhaseListener *m_broadPhaseListeners[8][8];
    hkpNullBroadPhaseListener m_nullBroadPhaseListener;
};
