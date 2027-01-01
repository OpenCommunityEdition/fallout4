#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class BSModifyOnceModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
struct hkInternalClassMember;

class BSModifyOnceModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSModifyOnceModifier);
    static const hkClass & staticClass();
protected:
    BSModifyOnceModifier(const BSModifyOnceModifier &, hkbBehaviorGraph &);
public:
    BSModifyOnceModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
    BSModifyOnceModifier();
    virtual ~BSModifyOnceModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual void precompute(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    static const hkInternalClassMember Members[0];
    hkbModifier * m_pOnActivateModifier;  // 0x60
    hkbModifier * m_pOnDeactivateModifier;  // 0x70
};
