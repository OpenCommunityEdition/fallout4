#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbModifier;
class hkbModifierGenerator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkbNodeChildInfo;
template <class T, class U> class hkArray;

class hkbModifierGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbModifierGenerator(hkFinishLoadedObjectFlag);
private:
    hkbModifierGenerator(const hkbModifierGenerator &);
public:
    hkbModifierGenerator(hkbModifier *, hkbGenerator *);
    hkbModifierGenerator();
    virtual ~hkbModifierGenerator();
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual void updateSync(const hkbContext &);
    virtual void computePartitionInfo(const hkArray<hkbNodeChildInfo, hkContainerHeapAllocator> &, const hkbContext &);
    virtual bool canRecycleOutput() const;
    hkbModifier * getModifier();
    void setModifier(hkbModifier *);
    hkbGenerator * getGenerator();
    void setGenerator(hkbGenerator *);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbModifier> m_modifier;  // 0x88
    hkRefPtr<hkbGenerator> m_generator;  // 0x90
};
