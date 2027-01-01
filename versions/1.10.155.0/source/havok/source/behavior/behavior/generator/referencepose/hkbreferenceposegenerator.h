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
    hkbReferencePoseGenerator(hkFinishLoadedObjectFlag flag);
    hkbReferencePoseGenerator(const hkbReferencePoseGenerator &);
    hkbReferencePoseGenerator(const hkaSkeleton *skeleton);
    hkbReferencePoseGenerator();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    static const hkInternalClassMember Members[0];
private:
    const hkaSkeleton * m_skeleton;  // 0x88
};
