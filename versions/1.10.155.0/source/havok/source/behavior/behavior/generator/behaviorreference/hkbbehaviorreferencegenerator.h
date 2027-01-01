#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbBehaviorReferenceGenerator;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class hkbBehaviorReferenceGenerator : public hkbGenerator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbBehaviorReferenceGenerator);
    static const hkClass & staticClass();
    hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag);
    hkbBehaviorReferenceGenerator(const hkbBehaviorReferenceGenerator &);
    hkbBehaviorReferenceGenerator();
    virtual ~hkbBehaviorReferenceGenerator();
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    hkbBehaviorGraph * getBehavior() const { return m_behavior; }
    void setBehavior(hkbBehaviorGraph *);
    static const hkInternalClassMember Members[0];
    hkStringPtr m_behaviorName;  // 0x88
private:
    hkbBehaviorGraph * m_behavior;  // 0x90
};
