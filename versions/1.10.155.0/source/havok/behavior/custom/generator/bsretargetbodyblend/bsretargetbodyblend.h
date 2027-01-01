#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class BSRetargetBodyBlend;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class BSRetargetBodyBlend : public hkbGenerator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSRetargetBodyBlend);
    static const hkClass & staticClass();
private:
    BSRetargetBodyBlend(const BSRetargetBodyBlend &);
public:
    BSRetargetBodyBlend(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag) {}
    BSRetargetBodyBlend();
    virtual ~BSRetargetBodyBlend();
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pDefaultGenerator;  // 0x90
    hkbGenerator * m_pTargetGenerator;  // 0xa0
};
