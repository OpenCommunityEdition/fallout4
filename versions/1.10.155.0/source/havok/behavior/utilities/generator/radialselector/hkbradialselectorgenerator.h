#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/generator/hkbgenerator.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbRadialSelectorGenerator;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbRadialSelectorGenerator : public hkbGenerator {
public:
    class GeneratorInfo {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GeneratorInfo);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbGenerator * m_generator;  // 0x0
        float m_angle;  // 0x8
        float m_radialSpeed;  // 0xc
    };
    class GeneratorPair {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GeneratorPair);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbRadialSelectorGenerator::GeneratorInfo m_generators[2];  // 0x0
        float m_minAngle;  // 0x20
        float m_maxAngle;  // 0x24
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbRadialSelectorGenerator);
    static const hkClass & staticClass();
    hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag flag) : hkbGenerator(flag), m_generatorPairs(flag) {}
protected:
    hkbRadialSelectorGenerator(const hkbRadialSelectorGenerator &);
public:

    hkbRadialSelectorGenerator()
        : hkbGenerator(HKB_NODE_TYPE_OTHER_GENERATOR), m_angle(0.0f), m_radius(0.0f), m_currentGeneratorPairIndex(-1),
          m_currentEndpointIndex(-1), m_currentFraction(0.0f), m_hasSetLocalTime(false) {}

    virtual ~hkbRadialSelectorGenerator();
    virtual void activate(const hkbContext &);
    virtual int getMaxNumChildren(int);
    virtual void getChildren(int, hkbNode::ChildrenInfo &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void generate(const hkbContext &, const hkbGeneratorOutput **, hkbGeneratorOutput &, float) const;
    virtual bool canRecycleOutput() const;
    virtual void updateSync(const hkbContext &);
private:
    void chooseBestPair();
    static float computeFractionOfInterval(float, float, float);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbRadialSelectorGenerator::GeneratorPair, hkContainerHeapAllocator> m_generatorPairs;  // 0x88
    float m_angle;  // 0x98
    float m_radius;  // 0x9c
private:
    int m_currentGeneratorPairIndex;  // 0xa0
    int m_currentEndpointIndex;  // 0xa4
    float m_currentFraction;  // 0xa8
    hkBool m_hasSetLocalTime;  // 0xac
    signed char m_pad[4];  // 0xad
};
