#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class hkStepInfo;
class hkpEntity;
class hkpPhantom;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;

class hkpNullAction : public hkpAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpNullAction);
    hkpNullAction();
    virtual void applyAction(const hkStepInfo &);
    virtual void getEntities(hkArray<hkpEntity *, hkContainerHeapAllocator> &);
    virtual void entityRemovedCallback(hkpEntity *);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    static hkpNullAction *getNullAction() { return 0; }
};
