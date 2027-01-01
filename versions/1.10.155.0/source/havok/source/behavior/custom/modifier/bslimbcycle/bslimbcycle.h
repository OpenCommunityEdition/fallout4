#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSLimbCycleModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBoneIndexArray;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class BSLimbCycleModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    BSLimbCycleModifier(const BSLimbCycleModifier &);
    BSLimbCycleModifier(hkFinishLoadedObjectFlag);
    BSLimbCycleModifier();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbBoneIndexArray> m_limbBoneIndexA;  // 0x58
    hkbEventProperty m_EventCycleLeft;  // 0x60
    hkbEventProperty m_EventCycleRight;  // 0x70
    hkbEventProperty m_EventCycleReset;  // 0x80
    hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator> m_boneChainIndexA;  // 0x90
    short m_iFrontIndex;  // 0xa0
};
