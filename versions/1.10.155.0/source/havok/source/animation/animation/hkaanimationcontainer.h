#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/hkaanimation.h"
#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/animation/animation/deform/skinning/hkameshbinding.h"
#include "havok/source/animation/animation/rig/hkaboneattachment.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/common/base/container/array/hkarray.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkaAnimation;
class hkaAnimationBinding;
class hkaAnimationContainer;
class hkaBoneAttachment;
class hkaMeshBinding;
class hkaSkeleton;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
template <class T> class hkRefPtr;

class hkaAnimationContainer : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkaAnimationContainer);
    static const hkClass & staticClass();

    hkaAnimationContainer(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_skeletons(flag), m_animations(flag), m_bindings(flag), m_attachments(flag), m_skins(flag) {}

    hkaAnimationContainer(const hkaAnimationContainer &);
    hkaAnimationContainer();
    hkaAnimationContainer & operator=(const hkaAnimationContainer &);
    hkaSkeleton * findSkeletonByName(const char *) const;
    hkaBoneAttachment * findBoneAttachmentByName(const char *) const;
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<hkaSkeleton>, hkContainerHeapAllocator> m_skeletons;  // 0x10
    hkArray<hkRefPtr<hkaAnimation>, hkContainerHeapAllocator> m_animations;  // 0x20
    hkArray<hkRefPtr<hkaAnimationBinding>, hkContainerHeapAllocator> m_bindings;  // 0x30
    hkArray<hkRefPtr<hkaBoneAttachment>, hkContainerHeapAllocator> m_attachments;  // 0x40
    hkArray<hkRefPtr<hkaMeshBinding>, hkContainerHeapAllocator> m_skins;  // 0x50
};
