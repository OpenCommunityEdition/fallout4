#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class DynamicAnimationTaggingGenerator;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class DynamicAnimationTaggingGenerator : public hkbGenerator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(DynamicAnimationTaggingGenerator);
    static const hkClass & staticClass();
private:
    DynamicAnimationTaggingGenerator(const DynamicAnimationTaggingGenerator &);
public:
    DynamicAnimationTaggingGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag) {}
    DynamicAnimationTaggingGenerator();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pDefaultGenerator;  // 0x90
};
