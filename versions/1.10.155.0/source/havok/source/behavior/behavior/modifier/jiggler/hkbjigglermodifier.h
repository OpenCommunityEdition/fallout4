#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkQsTransformf;
class hkQuaternionf;
class hkReferencedObject;
class hkStringPtr;
class hkVector4f;
class hkaPose;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbJigglerGroup;
class hkbJigglerModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbJigglerModifier : public hkbModifier {
public:
    enum JiggleCoordinates {
        JIGGLE_IN_WORLD_COORDINATES,
        JIGGLE_IN_MODEL_COORDINATES,
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbJigglerModifier(hkFinishLoadedObjectFlag);
protected:
    hkbJigglerModifier(const hkbJigglerModifier &);
public:
    hkbJigglerModifier();
    virtual ~hkbJigglerModifier();
    virtual void collectBindables(hkbBindableCollector &);
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    void addJigglerGroup(hkbJigglerGroup *);
    virtual hkReferencedObject * createInternalState();
    virtual void getInternalState(hkReferencedObject &) const;
    virtual void setInternalState(const hkReferencedObject &);
private:
    void initialize(const hkaPose &, const hkbGeneratorOutput &);
    void jiggleBone(const hkVector4f &, const hkbJigglerGroup &, hkVector4f &, hkVector4f &);
    void preserveBoneLength(const float, const hkVector4f &, const hkbJigglerGroup &, hkVector4f &);
    void computeJiggleBoneTransform(const hkQsTransformf &, const hkbJigglerGroup &, const hkQuaternionf &, const hkQsTransformf *, const hkQsTransformf *, hkQsTransformf &);
    void computeJiggleBoneTransformIgnoreSiblings(const hkQsTransformf &, const hkbJigglerGroup &, const hkQuaternionf &, const bool, hkQsTransformf &, bool &);
    void computeJiggleBoneOrientation(const hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &, const hkQsTransformf &, hkQuaternionf &);
    void computeRotation(const hkVector4f &, const hkVector4f &, const hkVector4f &, hkQuaternionf &);
    void rotateModelFromBone(const hkQuaternionf &, const hkQsTransformf &, hkQsTransformf &);
public:
    static const hkInternalClassMember Members[0];
    hkArray<hkbJigglerGroup *, hkContainerHeapAllocator> m_jigglerGroups;  // 0x58
    hkEnum<hkbJigglerModifier::JiggleCoordinates, signed char> m_jiggleCoordinates;  // 0x68
protected:
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;  // 0x70
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;  // 0x80
    float m_timeStep;  // 0x90
public:
    hkBool m_initNextModify;  // 0x94
};
