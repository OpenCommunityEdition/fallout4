#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbGetWorldFromModelModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbGetWorldFromModelModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbGetWorldFromModelModifier);
    static const hkClass & staticClass();
    hkbGetWorldFromModelModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    hkbGetWorldFromModelModifier(const hkbGetWorldFromModelModifier &);
    hkbGetWorldFromModelModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
    static const hkInternalClassMember Members[0];
    hkVector4f m_translationOut;  // 0x60
    hkQuaternionf m_rotationOut;  // 0x70
};
