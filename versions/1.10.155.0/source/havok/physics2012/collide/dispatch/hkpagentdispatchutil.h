#pragma once

class hkpCdBody;
class hkpConstraintOwner;
class hkpContactMgr;
struct hkContainerHeapAllocator;
struct hkpCollisionInput;
template <class T, class U> class hkArray;

template <class T, class U, class V>
class hkpAgentDispatchUtil {
public:
    static void update(hkArray<U, hkContainerHeapAllocator> &, hkArray<T, hkContainerHeapAllocator> &, const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *, hkpConstraintOwner &, V &);
    static void fastUpdate(hkArray<U, hkContainerHeapAllocator> &, hkArray<T, hkContainerHeapAllocator> &, const hkpCdBody &, const hkpCdBody &, const hkpCollisionInput &, hkpContactMgr *, hkpConstraintOwner &, V &);
};
