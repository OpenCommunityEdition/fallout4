#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSGetTimeStepModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSGetTimeStepModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSGetTimeStepModifier);
    static const hkClass & staticClass();
protected:
    BSGetTimeStepModifier(const BSGetTimeStepModifier &);
public:
    BSGetTimeStepModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    BSGetTimeStepModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    float m_timeStep;  // 0x58
};
