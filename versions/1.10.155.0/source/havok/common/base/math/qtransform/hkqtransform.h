#pragma once
#include "havok/common/base/math/qtransform/hkqtransformf.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
class hkVector4f;
struct hkInternalClassMember;
struct hkQTransform;

struct hkQTransform : public hkQTransformf {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkQTransform(hkFinishLoadedObjectFlag);
    hkQTransform(const hkQTransformf &);
    hkQTransform(const hkQuaternionf &, const hkVector4f &);
    hkQTransform();
    static const hkQTransform & getIdentity();
    static const hkInternalClassMember Members[0];
};
