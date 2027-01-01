#pragma once
#include "havok/animation/animation/playback/hkaanimatedskeleton.h"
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
    HK_DECLARE_CLASS_ALLOCATOR(hkbAnimatedSkeletonGenerator);
    static const hkClass & staticClass();
    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag), m_animatedSkeleton(flag) {}
protected:
    hkbAnimatedSkeletonGenerator(const hkbAnimatedSkeletonGenerator &);
public:
    hkbAnimatedSkeletonGenerator() : hkbGenerator(HKB_NODE_TYPE_OTHER_GENERATOR) {}
    virtual void update(const hkbContext &, float);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    void setAnimatedSkeleton(hkaAnimatedSkeleton *);
    static const hkInternalClassMember Members[0];
private:
    hkRefPtr<hkaAnimatedSkeleton> m_animatedSkeleton;  // 0x88
};
