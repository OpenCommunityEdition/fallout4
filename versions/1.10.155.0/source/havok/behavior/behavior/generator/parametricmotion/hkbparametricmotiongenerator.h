#pragma once
#include "havok/behavior/behavior/generator/parametricmotion/hkbproceduralblendergenerator.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkStringPtr;
class hkVector4f;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGenerator;
class hkbNode;
class hkbParametricMotionGenerator;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
template <class T> class hkLocalArray;
template <class T> class hkRefPtr;

class hkbParametricMotionGenerator : public hkbProceduralBlenderGenerator {
public:
    enum MotionSpaceType {
        MST_UNKNOWN,
        MST_ANGULAR,
        MST_DIRECTIONAL,
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbParametricMotionGenerator);
    static const hkClass & staticClass();
protected:
    hkbParametricMotionGenerator(const hkbParametricMotionGenerator &);
public:

    hkbParametricMotionGenerator(hkFinishLoadedObjectFlag flag)
        : hkbProceduralBlenderGenerator(flag), m_generators(flag), m_clipDurations(flag) {}

    hkbParametricMotionGenerator()
        : hkbProceduralBlenderGenerator(HKB_NODE_TYPE_PARAMETRIC_MOTION_GENERATOR), m_motionSpace(MST_UNKNOWN),
          m_xAxisParameterValue(0.0f), m_yAxisParameterValue(0.0f), m_animationSpace(0) {}

    virtual ~hkbParametricMotionGenerator();
protected:
    bool isValid(int) const;
public:
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void precompute(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    void copyNode(const hkbParametricMotionGenerator &, bool);
private:
    virtual int getNumGenerators() const;
    virtual hkbGenerator * getGenerator(int) const;
    virtual void computeBlendWeights(float *) const;
    virtual void cleanup();
protected:
    void paramToAnimationSpace(const hkVector4f &, hkVector4f &) const;
    void clampAnimationSpaceParam(const hkVector4f &, hkVector4f &) const;
    void sampleWeights(const hkVector4f &, hkLocalArray<int> &, hkVector4f &) const;
public:
    static const hkInternalClassMember Members[0];
    hkEnum<hkbParametricMotionGenerator::MotionSpaceType, signed char> m_motionSpace;  // 0x90
    hkArray<hkRefPtr<hkbGenerator>, hkContainerHeapAllocator> m_generators;  // 0x98
    float m_xAxisParameterValue;  // 0xa8
    float m_yAxisParameterValue;  // 0xac
protected:
    hkAabb m_paramsDomain;  // 0xb0
    hkGeometry * m_animationSpace;  // 0xd0
    hkArray<hkSimdFloat32, hkContainerHeapAllocator> m_clipDurations;  // 0xd8
};
