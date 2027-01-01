#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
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
        int m_eventId;  // 0x4
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkbAnimationBindingWithTriggers();
    hkRefPtr<hkaAnimationBinding> m_binding;  // 0x10
    hkArray<hkbAnimationBindingWithTriggers::Trigger, hkContainerHeapAllocator> m_triggers;  // 0x18
    hkDebugOnlyMember<hkStringPtr> m_name;  // 0x28
};

class hkbAnimationBindingSet : public hkReferencedObject {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    virtual ~hkbAnimationBindingSet();
    void clear();
    hkArray<hkbAnimationBindingWithTriggers *, hkContainerHeapAllocator> m_bindings;  // 0x10
    hkArray<hkRefPtr<hkbAssetBundle>, hkContainerHeapAllocator> m_assetBundles;  // 0x20
};
