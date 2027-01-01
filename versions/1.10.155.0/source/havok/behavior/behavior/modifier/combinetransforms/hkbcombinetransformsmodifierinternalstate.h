#pragma once
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hkbCombineTransformsModifierInternalState : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkbCombineTransformsModifierInternalState(hkFinishLoadedObjectFlag);
    hkbCombineTransformsModifierInternalState();
    static const hkInternalClassMember Members[0];
    hkVector4f m_translationOut;  // 0x10
    hkQuaternionf m_rotationOut;  // 0x20
};
