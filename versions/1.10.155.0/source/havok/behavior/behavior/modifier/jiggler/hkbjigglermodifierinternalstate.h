#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkVector4f;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbJigglerModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbJigglerModifierInternalState(hkFinishLoadedObjectFlag);
    hkbJigglerModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentVelocitiesWS;  // 0x10
    hkArray<hkVector4f, hkContainerHeapAllocator> m_currentPositions;  // 0x20
    float m_timeStep;  // 0x30
    hkBool m_initNextModify;  // 0x34
};
