#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorSyncInfo;
class hkbModifierList;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbModifierList : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbModifierList(hkFinishLoadedObjectFlag);
private:
    hkbModifierList(const hkbModifierList &);
public:
    hkbModifierList();
    virtual ~hkbModifierList();
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    void addModifier(hkbModifier *);
    const hkArray<hkbModifier *, hkContainerHeapAllocator> & getModifiers();
    static const hkInternalClassMember Members[0];
    hkArray<hkbModifier *, hkContainerHeapAllocator> m_modifiers;  // 0x58
};
