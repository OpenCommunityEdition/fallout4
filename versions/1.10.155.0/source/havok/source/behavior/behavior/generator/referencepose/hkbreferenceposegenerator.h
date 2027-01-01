#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaSkeleton;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbReferencePoseGenerator;
struct hkInternalClassMember;

class hkbReferencePoseGenerator : public hkbGenerator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbReferencePoseGenerator);
    static const hkClass & staticClass();
    hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag) {}
    hkbReferencePoseGenerator(const hkbReferencePoseGenerator &);
    hkbReferencePoseGenerator(const hkaSkeleton *skeleton) : hkbGenerator(HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR), m_skeleton(skeleton) {}
    hkbReferencePoseGenerator() : hkbGenerator(HKB_NODE_TYPE_REFERENCE_POSE_GENERATOR), m_skeleton(0) {}
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    static const hkInternalClassMember Members[0];
private:
    const hkaSkeleton * m_skeleton;  // 0x88
};
