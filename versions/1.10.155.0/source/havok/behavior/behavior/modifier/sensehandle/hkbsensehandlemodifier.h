#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkReferencedObject;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbClosestLocalFrameCollector;
class hkbContext;
class hkbGeneratorOutput;
class hkbNode;
class hkbPhysicsInterface;
class hkbSenseHandleModifier;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbSenseHandleModifier : public hkbModifier {
public:
    enum SensingMode {
        SENSE_IN_NEARBY_RIGID_BODIES,
        SENSE_IN_RIGID_BODIES_OUTSIDE_THIS_CHARACTER,
        SENSE_IN_OTHER_CHARACTER_RIGID_BODIES,
        SENSE_IN_THIS_CHARACTER_RIGID_BODIES,
        SENSE_IN_GIVEN_CHARACTER_RIGID_BODIES,
        SENSE_IN_GIVEN_RIGID_BODY,
        SENSE_IN_OTHER_CHARACTER_SKELETON,
        SENSE_IN_THIS_CHARACTER_SKELETON,
        SENSE_IN_GIVEN_CHARACTER_SKELETON,
        SENSE_IN_GIVEN_LOCAL_FRAME_GROUP,
    };
    struct Range {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Range(hkFinishLoadedObjectFlag);
        Range();
        static const hkInternalClassMember Members[0];
        hkbEventProperty m_event;  // 0x0
        float m_minDistance;  // 0x10
        float m_maxDistance;  // 0x14
        hkBool m_ignoreHandle;  // 0x18
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbSenseHandleModifier(hkFinishLoadedObjectFlag);
protected:
    hkbSenseHandleModifier(const hkbSenseHandleModifier &);
public:
    hkbSenseHandleModifier();
    virtual ~hkbSenseHandleModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
private:
    void computeSensorPosWS(const hkbContext &, hkbGeneratorOutput &, hkVector4f &);
    void computeMinAndMaxDistance(float &, float &) const;
    void senseInRigidBodies(const hkVector4f &, float, float, const hkbContext &);
    void senseInSkeletons(const hkVector4f &, float, float, const hkbContext &);
    void senseInGroup(const hkVector4f &, float, float, const hkbContext &);
    void senseInRigidBody(hkbPhysicsInterface *, const hkVector4f &, float, hkReferencedObject *, hkbClosestLocalFrameCollector &);
    void senseInSkeleton(const hkVector4f &, float, hkbCharacter &, hkbClosestLocalFrameCollector &);
    void setOutputProperties();
public:
    static const hkInternalClassMember Members[0];
private:
    hkbHandle m_handle;  // 0x58
public:
    hkVector4f m_sensorLocalOffset;  // 0x90
    hkArray<hkbSenseHandleModifier::Range, hkContainerHeapAllocator> m_ranges;  // 0xa0
    hkRefPtr<hkbHandle> m_handleOut;  // 0xb0
    hkRefPtr<hkbHandle> m_handleIn;  // 0xb8
    hkStringPtr m_localFrameName;  // 0xc0
    hkStringPtr m_sensorLocalFrameName;  // 0xc8
    float m_minDistance;  // 0xd0
    float m_maxDistance;  // 0xd4
    float m_distanceOut;  // 0xd8
    unsigned int m_collisionFilterInfo;  // 0xdc
    short m_sensorRagdollBoneIndex;  // 0xe0
    short m_sensorAnimationBoneIndex;  // 0xe2
    hkEnum<hkbSenseHandleModifier::SensingMode, signed char> m_sensingMode;  // 0xe4
    hkBool m_extrapolateSensorPosition;  // 0xe5
    hkBool m_keepFirstSensedHandle;  // 0xe6
    hkBool m_foundHandleOut;  // 0xe7
private:
    float m_timeSinceLastModify;  // 0xe8
    int m_rangeIndexForEventToSendNextUpdate;  // 0xec
};
