#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
struct hkInternalClassMember;

class hknpSurfaceVelocity : public hkReferencedObject {
public:
    enum Space {
        USE_LOCAL_SPACE,
        USE_WORLD_SPACE,
    };
    virtual void calcSurfaceVelocity(const hkVector4f &, const hkVector4f &, const hkTransformf &, hkVector4f *, hkVector4f *) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hknpSurfaceVelocity);
    static const hkClass &staticClass();
    virtual ~hknpSurfaceVelocity() {}
protected:
    hknpSurfaceVelocity(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hknpSurfaceVelocity();
public:
    static const hkInternalClassMember Members[];
};
