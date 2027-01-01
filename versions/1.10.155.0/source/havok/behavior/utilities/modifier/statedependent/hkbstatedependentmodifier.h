#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbStateDependentModifier;
class hkbStateMachine;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbStateDependentModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStateDependentModifier(hkFinishLoadedObjectFlag);
protected:
    hkbStateDependentModifier(const hkbStateDependentModifier &);
public:
    hkbStateDependentModifier();
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    void setModifier(hkbModifier *);
    void setStateMachine(hkbStateMachine *);
    void addStateId(int);
    static const hkInternalClassMember Members[0];
    hkBool m_applyModifierDuringTransition;  // 0x58
private:
    hkArray<int, hkContainerHeapAllocator> m_stateIds;  // 0x60
    hkRefPtr<hkbModifier> m_modifier;  // 0x70
    hkBool m_isActive;  // 0x78
    hkbStateMachine * m_stateMachine;  // 0x80
};
