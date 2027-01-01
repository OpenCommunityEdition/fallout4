#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbGenerator * m_generator;  // 0x0
        float m_angle;  // 0x8
        float m_radialSpeed;  // 0xc
    };
    class GeneratorPair {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        static const hkInternalClassMember Members[0];
        hkbRadialSelectorGenerator::GeneratorInfo m_generators[2];  // 0x0
        float m_minAngle;  // 0x20
        float m_maxAngle;  // 0x24
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbRadialSelectorGenerator(hkFinishLoadedObjectFlag);
protected:
    hkbRadialSelectorGenerator(const hkbRadialSelectorGenerator &);
public:
    hkbRadialSelectorGenerator();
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
