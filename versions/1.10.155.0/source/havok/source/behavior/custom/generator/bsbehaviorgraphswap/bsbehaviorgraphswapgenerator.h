#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class BSBehaviorGraphSwapGenerator;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
struct hkInternalClassMember;

class BSBehaviorGraphSwapGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSBehaviorGraphSwapGenerator(const BSBehaviorGraphSwapGenerator &);
public:
    BSBehaviorGraphSwapGenerator(hkFinishLoadedObjectFlag);
    BSBehaviorGraphSwapGenerator();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pDefaultGenerator;  // 0x90
};
