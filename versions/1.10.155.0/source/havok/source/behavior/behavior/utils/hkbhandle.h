#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkLocalFrame;
class hkTransformf;
class hkbCharacter;
class hkbGeneratorOutput;
class hkbHandle;
class hkbPhysicsInterface;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T, class U, class V> class hkPointerMap;

class hkbHandle : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbHandle);
    hkbHandle(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_rigidBody(flag) {}
    hkbHandle() {}
    void clear();
    bool isValid() const { return m_rigidBody != 0 || m_character != 0; }
    void getWorldFromHandleTransform(hkbPhysicsInterface *, hkTransformf &, const hkPointerMap<hkbCharacter *, hkbGeneratorOutput *, hkContainerHeapAllocator> *) const;
    void getExtrapolatedWorldFromHandle(hkbPhysicsInterface *, hkTransformf &, float) const;
    void operator=(const hkbHandle &);
    static bool areHandlesSame(const hkbHandle &, const hkbHandle &);
    static const hkInternalClassMember Members[0];
    const hkLocalFrame * m_frame;  // 0x10
    hkRefPtr<hkReferencedObject> m_rigidBody;  // 0x18
    hkbCharacter * m_character;  // 0x20
    short m_animationBoneIndex;  // 0x28
};
