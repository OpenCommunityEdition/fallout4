#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbDampingModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbDampingModifierInternalState(hkFinishLoadedObjectFlag);
    hkbDampingModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkVector4f m_dampedVector;  // 0x10
    hkVector4f m_vecErrorSum;  // 0x20
    hkVector4f m_vecPreviousError;  // 0x30
    float m_dampedValue;  // 0x40
    float m_errorSum;  // 0x44
    float m_previousError;  // 0x48
};
