#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/utils/hkbhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbGetHandleOnBoneModifier;
class hkbHandle;
class hkbNode;
struct hkInternalClassMember;

class hkbGetHandleOnBoneModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbGetHandleOnBoneModifier);
    static const hkClass & staticClass();
    hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_handleOut(flag), m_localFrameName(flag) {}
protected:
    hkbGetHandleOnBoneModifier(const hkbGetHandleOnBoneModifier &);
public:

    hkbGetHandleOnBoneModifier()
        : hkbModifier(HKB_NODE_TYPE_GET_HANDLE_ON_BONE_MODIFIER), m_ragdollBoneIndex(-1), m_animationBoneIndex(-1) {}

    virtual ~hkbGetHandleOnBoneModifier();
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbHandle> m_handleOut;  // 0x58
    hkStringPtr m_localFrameName;  // 0x60
    short m_ragdollBoneIndex;  // 0x68
    short m_animationBoneIndex;  // 0x6a
};
