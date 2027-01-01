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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbReferencePoseGenerator(hkFinishLoadedObjectFlag);
    hkbReferencePoseGenerator(const hkbReferencePoseGenerator &);
    hkbReferencePoseGenerator(const hkaSkeleton *);
    hkbReferencePoseGenerator();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    static const hkInternalClassMember Members[0];
private:
    const hkaSkeleton * m_skeleton;  // 0x88
};
