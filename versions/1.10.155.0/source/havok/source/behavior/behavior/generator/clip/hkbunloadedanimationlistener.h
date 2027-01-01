#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkaAnimation;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class hkbUnloadedAnimationListener : public hkReferencedObject {
public:
    virtual hkbAnimationBindingWithTriggers * getAnimationBinding(const hkbContext *, const hkbClipGenerator *);
    HK_DECLARE_CLASS_ALLOCATOR(hkbUnloadedAnimationListener);
    hkbUnloadedAnimationListener();
    hkRefPtr<hkaAnimation> m_animation;  // 0x10
};
