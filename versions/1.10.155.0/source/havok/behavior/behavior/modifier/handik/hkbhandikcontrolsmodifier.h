#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/behavior/behavior/modifier/handik/hkbhandikcontroldata.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbHandIkControlsModifier;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbHandIkControlsModifier : public hkbModifier {
public:
    struct Hand {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Hand);
        static const hkClass & staticClass();
        Hand(hkFinishLoadedObjectFlag flag) : m_controlData(flag) {}
        Hand();
        static const hkInternalClassMember Members[0];
        hkbHandIkControlData m_controlData;  // 0x0
        int m_handIndex;  // 0x60
        hkBool m_enable;  // 0x64
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandIkControlsModifier);
    static const hkClass & staticClass();
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_hands(flag) {}
protected:
    hkbHandIkControlsModifier(const hkbHandIkControlsModifier &);
public:
    hkbHandIkControlsModifier();
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    hkArray<hkbHandIkControlsModifier::Hand, hkContainerHeapAllocator> m_hands;  // 0x58
};
