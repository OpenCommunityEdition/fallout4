#pragma once
#include "havok/common/base/math/qtransform/hkqtransformf.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
class hkVector4f;
struct hkInternalClassMember;
struct hkQTransform;

struct hkQTransform : public hkQTransformf {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkQTransform);
    static const hkClass &staticClass();
    hkQTransform(hkFinishLoadedObjectFlag aFinishLoadedObjectFlag) {}
    hkQTransform(const hkQTransformf &);
    hkQTransform(const hkQuaternionf &, const hkVector4f &);
    hkQTransform() {}
    static const hkQTransform &getIdentity();
    static const hkInternalClassMember Members[];
};
