#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/utilities/utils/hkbassetloader.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasedefs.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkStringPtr;
class hkaAnimationBinding;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
struct hkContainerHeapAllocator;
template <class T> class hkRefPtr;

class hkbAnimationBindingWithTriggers : public hkReferencedObject {
public:
    struct Trigger {
        float m_time;  // 0x0
#if HK_SOURCE_STATE != 1  // not in the older sources
        hkbEventProperty m_eventId;  // 0x8
#else
        int m_eventId;  // 0x4
#endif
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbAnimationBindingWithTriggers);
    virtual ~hkbAnimationBindingWithTriggers();
    hkRefPtr<hkaAnimationBinding> m_binding;  // 0x10
    hkArray<hkbAnimationBindingWithTriggers::Trigger, hkContainerHeapAllocator> m_triggers;  // 0x18
    hkDebugOnlyMember<hkStringPtr> m_name;  // 0x28
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbAnimationBindingSet);
    virtual ~hkbAnimationBindingSet();
    void clear();
    hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator> m_bindings;  // 0x10
    hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator> m_assetBundles;  // 0x20
};
