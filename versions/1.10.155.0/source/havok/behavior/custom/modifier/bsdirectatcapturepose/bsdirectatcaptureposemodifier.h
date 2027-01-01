#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSDirectAtCapturePoseModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbEvent;
class hkbGeneratorOutput;
class hkbNode;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class BSDirectAtCapturePoseModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSDirectAtCapturePoseModifier(const BSDirectAtCapturePoseModifier &);
public:
    BSDirectAtCapturePoseModifier(hkFinishLoadedObjectFlag);
    BSDirectAtCapturePoseModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void getActiveEvents(hkPointerMap<int, bool, hkContainerHeapAllocator> &) const;
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    static const hkInternalClassMember Members[0];
    int m_capturePoseEventId;  // 0x58
    hkBool m_capturePoseOnActivate;  // 0x5c
protected:
    hkBool m_capturePose;  // 0x5d
};
