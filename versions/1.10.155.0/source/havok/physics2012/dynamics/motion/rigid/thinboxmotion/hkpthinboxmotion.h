#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/motion/rigid/hkpboxmotion.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQuaternionf;
class hkVector4f;
struct hkInternalClassMember;

class hkpThinBoxMotion : public hkpBoxMotion {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkpThinBoxMotion);
    static const hkClass &staticClass();
    hkpThinBoxMotion(hkFinishLoadedObjectFlag flag) : hkpBoxMotion(flag) {}
    hkpThinBoxMotion(const hkVector4f &, const hkQuaternionf &);
    static const hkInternalClassMember Members[];
};
