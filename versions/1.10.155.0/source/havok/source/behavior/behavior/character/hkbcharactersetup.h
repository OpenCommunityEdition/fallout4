#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/animation/animation/animation/mirrored/hkamirroredskeleton.h"
#include "havok/source/animation/animation/mapper/hkaskeletonmapper.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/character/hkbcharacterdata.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkCriticalSection;
class hkFinishLoadedObjectFlag;
class hkaMirroredSkeleton;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbCharacterData;
class hkbSymbolIdMap;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hkbCharacterSetup : public hkReferencedObject {
public:
    static const hkClass & staticClass();
    HK_DECLARE_CLASS_ALLOCATOR(hkbCharacterSetup);

    hkbCharacterSetup(hkFinishLoadedObjectFlag flag)
        : hkReferencedObject(flag), m_retargetingSkeletonMappers(flag), m_animationSkeleton(flag),
          m_ragdollToAnimationSkeletonMapper(flag), m_animationToRagdollSkeletonMapper(flag), m_animationBindingSet(flag), m_data(flag),
          m_unscaledAnimationSkeleton(flag), m_mirroredSkeleton(flag), m_characterPropertyIdMap(flag) {}

    hkbCharacterSetup();
    virtual ~hkbCharacterSetup();
    const hkbCharacterData * getData() const;
    hkbCharacterData * accessData();
    void setData(hkbCharacterData *);
    const hkaSkeleton * getUnscaledSkeleton() const;
    void setUnscaledSkeleton(const hkaSkeleton *);
    const hkaMirroredSkeleton * getMirroredSkeleton() const;
    void setMirroredSkeleton(hkaMirroredSkeleton *);
    const hkaSkeletonMapper * getRetargetingSkeletonMapper(const char *) const;
    const hkbSymbolIdMap * getCharacterPropertyIdMap() const;
    void setCharacterPropertyIdMap(hkbSymbolIdMap *);
    static const hkInternalClassMember Members[0];
    hkArray<hkRefPtr<const hkaSkeletonMapper>, hkContainerHeapAllocator> m_retargetingSkeletonMappers;  // 0x10
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;  // 0x20
    hkRefPtr<const hkaSkeletonMapper> m_ragdollToAnimationSkeletonMapper;  // 0x28
    hkRefPtr<const hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;  // 0x30
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;  // 0x38
private:
    hkRefPtr<hkbCharacterData> m_data;  // 0x40
    hkRefPtr<const hkaSkeleton> m_unscaledAnimationSkeleton;  // 0x48
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;  // 0x50
    hkRefPtr<hkbSymbolIdMap> m_characterPropertyIdMap;  // 0x58
    hkCriticalSection * m_criticalSection;  // 0x60
};
