#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class BSIsActiveModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSIsActiveModifier : public hkbModifier {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
protected:
    BSIsActiveModifier(const BSIsActiveModifier &);
public:
    BSIsActiveModifier(hkFinishLoadedObjectFlag);
    BSIsActiveModifier();
    virtual void activate(const hkbContext &);
    virtual void update(const hkbContext &, float);
    virtual void deactivate(const hkbContext &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    hkBool m_bIsActive0;  // 0x58
    hkBool m_bInvertActive0;  // 0x59
    hkBool m_bIsActive1;  // 0x5a
    hkBool m_bInvertActive1;  // 0x5b
    hkBool m_bIsActive2;  // 0x5c
    hkBool m_bInvertActive2;  // 0x5d
    hkBool m_bIsActive3;  // 0x5e
    hkBool m_bInvertActive3;  // 0x5f
    hkBool m_bIsActive4;  // 0x60
    hkBool m_bInvertActive4;  // 0x61
};
