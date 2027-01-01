#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

class BSOffsetAnimationGenerator;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkStringPtr;
class hkaAnimation;
class hkaAnimationBinding;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class BSOffsetAnimationGenerator : public hkbGenerator {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
private:
    BSOffsetAnimationGenerator(const BSOffsetAnimationGenerator &);
public:
    BSOffsetAnimationGenerator(hkFinishLoadedObjectFlag);
    BSOffsetAnimationGenerator();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void update(const hkbContext &, float);
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
    const hkArray<hkQsTransformf, hkContainerHeapAllocator> & getBoneOffsetArray() const;
    const hkArray<short, hkContainerHeapAllocator> & getBoneIndexArray() const;
    float getCurrentPercentage() const;
    unsigned int getCurrentFrame() const;
    hkBool isZeroOffset() const;
    hkBool isOffsetValid() const;
private:
    void SetupOffset(const hkbContext &);
    hkBool SampleOffsetData(const hkaAnimationBinding &, const hkaAnimation &, float);
public:
    static const hkInternalClassMember Members[0];
    hkbGenerator * m_pDefaultGenerator;  // 0x90
    hkbGenerator * m_pOffsetClipGenerator;  // 0xa0
    float m_fOffsetVariable;  // 0xa8
    float m_fOffsetRangeStart;  // 0xac
    float m_fOffsetRangeEnd;  // 0xb0
private:
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_BoneOffsetA;  // 0xb8
    hkArray<short, hkContainerHeapAllocator> m_BoneIndexA;  // 0xc8
    float m_fCurrentPercentage;  // 0xd8
    unsigned int m_iCurrentFrame;  // 0xdc
    hkBool m_bZeroOffset;  // 0xe0
    hkBool m_bOffsetValid;  // 0xe1
};
