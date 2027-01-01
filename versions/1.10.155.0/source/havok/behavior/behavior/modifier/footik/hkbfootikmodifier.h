#pragma once
#include "havok/behavior/behavior/modifier/footik/hkbfootikgains.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkaFootPlacementIkSolver;
class hkaPose;
class hkaSkeleton;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbFootIkModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbFootIkModifier : public hkbModifier {
public:
    struct Leg {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Leg(hkFinishLoadedObjectFlag);
        Leg();
        static const hkInternalClassMember Members[0];
        hkQsTransformf m_originalAnkleTransformMS;  // 0x0
        hkVector4f m_kneeAxisLS;  // 0x30
        hkVector4f m_footEndLS;  // 0x40
        hkbEventProperty m_ungroundedEvent;  // 0x50
        float m_footPlantedAnkleHeightMS;  // 0x60
        float m_footRaisedAnkleHeightMS;  // 0x64
        float m_maxAnkleHeightMS;  // 0x68
        float m_minAnkleHeightMS;  // 0x6c
        float m_maxKneeAngleDegrees;  // 0x70
        float m_minKneeAngleDegrees;  // 0x74
        float m_verticalError;  // 0x78
        short m_hipIndex;  // 0x7c
        short m_kneeIndex;  // 0x7e
        short m_ankleIndex;  // 0x80
        hkBool m_hitSomething;  // 0x82
        hkBool m_isPlantedMS;  // 0x83
        hkBool m_isOriginalAnkleTransformMSSet;  // 0x84
    };
    enum AlignMode {
        ALIGN_MODE_FORWARD_RIGHT,
        ALIGN_MODE_FORWARD,
    };
    struct InternalLegData {
        static const hkClass & staticClass();
        InternalLegData();
    protected:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
    public:
        static const hkInternalClassMember Members[0];
        hkVector4f m_groundPosition;  // 0x0
        hkaFootPlacementIkSolver * m_footIkSolver;  // 0x10
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbFootIkModifier(hkFinishLoadedObjectFlag);
protected:
    hkbFootIkModifier(const hkbFootIkModifier &);
public:
    hkbFootIkModifier();
    virtual ~hkbFootIkModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
private:
    void setup(const hkbContext &, const hkaSkeleton &);
    void adjustHipOrientation(const hkbContext &, hkbGeneratorOutput &, hkaPose &, const hkVector4f &, float);
    void alignWorldFromModelUpWithGroundNormal(const hkbContext &, const hkVector4f &, hkbGeneratorOutput &, float);
    void computeGroundNormal(const hkbContext &, const hkQsTransformf &, const hkVector4f &, hkVector4f &);
    bool computePlaneNormal(const hkVector4f * const, const int, const hkVector4f &, hkVector4f &);
    bool computePlaneForward(const hkVector4f * const, const int, const hkVector4f &, const hkVector4f &, hkVector4f &);
public:
    static const hkInternalClassMember Members[0];
    hkbFootIkGains m_gains;  // 0x58
    hkArray<hkbFootIkModifier::Leg, hkContainerHeapAllocator> m_legs;  // 0x88
    float m_raycastDistanceUp;  // 0x98
    float m_raycastDistanceDown;  // 0x9c
    float m_originalGroundHeightMS;  // 0xa0
    float m_errorOut;  // 0xa4
    float m_verticalOffset;  // 0xa8
    unsigned int m_collisionFilterInfo;  // 0xac
    float m_forwardAlignFraction;  // 0xb0
    float m_sidewaysAlignFraction;  // 0xb4
    float m_sidewaysSampleWidth;  // 0xb8
    hkBool m_useTrackData;  // 0xbc
    hkBool m_lockFeetWhenPlanted;  // 0xbd
    hkBool m_useCharacterUpVector;  // 0xbe
    hkBool m_keepSourceFootEndAboveGround;  // 0xbf
    hkEnum<hkbFootIkModifier::AlignMode, signed char> m_alignMode;  // 0xc0
private:
    hkArray<hkbFootIkModifier::InternalLegData, hkContainerHeapAllocator> m_internalLegData;  // 0xc8
    float m_prevIsFootIkEnabled;  // 0xd8
    hkBool m_isSetUp;  // 0xdc
    hkBool m_isGroundPositionValid;  // 0xdd
};
