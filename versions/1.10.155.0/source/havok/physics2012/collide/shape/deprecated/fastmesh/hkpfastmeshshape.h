#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/shape/deprecated/mesh/hkpmeshshape.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkpShape;
struct hkInternalClassMember;
struct hkpShapeBufferStorage;

class hkpFastMeshShape : public hkpMeshShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpFastMeshShape);
    static const hkClass &staticClass();
    hkpFastMeshShape(hkFinishLoadedObjectFlag);
    hkpFastMeshShape(float, int);
    virtual const hkpShape *getChildShape(unsigned int, hkpShapeBufferStorage &) const;
    static const hkInternalClassMember Members[];
};
