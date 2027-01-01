#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkaAnimation;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class hkbUnloadedAnimationListener : public hkReferencedObject {
public:
    virtual hkbAnimationBindingWithTriggers * getAnimationBinding(const hkbContext *, const hkbClipGenerator *);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbUnloadedAnimationListener();
    hkRefPtr<hkaAnimation> m_animation;  // 0x10
};
