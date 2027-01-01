#pragma once
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaAnimatedSkeleton;
class hkbAnimatedSkeletonGenerator;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
struct hkInternalClassMember;

class hkbAnimatedSkeletonGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator &);
public:
    hkbAnimatedSkeletonGenerator();
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    void setAnimatedSkeleton(hkaAnimatedSkeleton *);
    static const hkInternalClassMember Members[0];
private:
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;  // 0x88
};
