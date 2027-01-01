#pragma once
#include "havok/behavior/behavior/modifier/footik/hkbfootikcontroldata.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbFootIkControlsModifier;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbFootIkControlsModifier : public hkbModifier {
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
        hkVector4f m_groundPosition;  // 0x0
        hkbEventProperty m_ungroundedEvent;  // 0x10
        float m_verticalError;  // 0x20
        hkBool m_hitSomething;  // 0x24
        hkBool m_isPlantedMS;  // 0x25
        hkBool m_enabled;  // 0x26
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbFootIkControlsModifier(hkFinishLoadedObjectFlag);
protected:
    hkbFootIkControlsModifier(const hkbFootIkControlsModifier &);
public:
    hkbFootIkControlsModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkbFootIkControlData m_controlData;  // 0x60
    hkArray<hkbFootIkControlsModifier::Leg, hkContainerHeapAllocator> m_legs;  // 0xb0
    hkVector4f m_errorOutTranslation;  // 0xc0
    hkQuaternionf m_alignWithGroundRotation;  // 0xd0
};
