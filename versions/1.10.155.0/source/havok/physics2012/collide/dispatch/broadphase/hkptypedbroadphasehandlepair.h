#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/broadphase/hkpbroadphasehandlepair.h"

class hkpTypedBroadPhaseHandle;

class hkpTypedBroadPhaseHandlePair : public hkpBroadPhaseHandlePair {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpTypedBroadPhaseHandlePair);
    hkpTypedBroadPhaseHandle *getElementA() const;
    hkpTypedBroadPhaseHandle *getElementB() const;
    hkpTypedBroadPhaseHandle *getOther(hkpTypedBroadPhaseHandle *) const;
};
