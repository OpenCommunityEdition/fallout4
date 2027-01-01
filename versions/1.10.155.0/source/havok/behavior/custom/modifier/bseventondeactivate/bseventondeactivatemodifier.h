#pragma once
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSEventOnDeactivateModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSEventOnDeactivateModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSEventOnDeactivateModifier(const BSEventOnDeactivateModifier &);
public:
    BSEventOnDeactivateModifier(hkFinishLoadedObjectFlag);
    BSEventOnDeactivateModifier();
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_event;  // 0x58
};
