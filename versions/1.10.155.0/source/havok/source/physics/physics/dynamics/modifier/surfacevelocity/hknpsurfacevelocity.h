#pragma once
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    virtual ~hknpSurfaceVelocity();
protected:
    hknpSurfaceVelocity(hkFinishLoadedObjectFlag);
    hknpSurfaceVelocity();
public:
    static const hkInternalClassMember Members[0];
};
