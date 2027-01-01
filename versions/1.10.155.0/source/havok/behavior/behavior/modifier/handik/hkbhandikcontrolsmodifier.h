#pragma once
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
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        static const hkClass & staticClass();
        Hand(hkFinishLoadedObjectFlag);
        Hand();
        static const hkInternalClassMember Members[0];
        hkbHandIkControlData m_controlData;  // 0x0
        int m_handIndex;  // 0x60
        hkBool m_enable;  // 0x64
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbHandIkControlsModifier(hkFinishLoadedObjectFlag);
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
