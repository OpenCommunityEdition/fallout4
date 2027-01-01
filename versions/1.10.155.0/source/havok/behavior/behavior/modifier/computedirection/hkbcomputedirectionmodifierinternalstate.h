#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbComputeDirectionModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbComputeDirectionModifierInternalState(hkFinishLoadedObjectFlag);
    hkbComputeDirectionModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkVector4f m_pointOut;  // 0x10
    float m_groundAngleOut;  // 0x20
    float m_upAngleOut;  // 0x24
    hkBool m_computedOutput;  // 0x28
};
