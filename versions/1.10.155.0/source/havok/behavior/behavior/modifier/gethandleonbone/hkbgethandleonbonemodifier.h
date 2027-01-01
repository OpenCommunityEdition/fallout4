#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbGetHandleOnBoneModifier(hkFinishLoadedObjectFlag);
protected:
    hkbGetHandleOnBoneModifier(const hkbGetHandleOnBoneModifier &);
public:
    hkbGetHandleOnBoneModifier();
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
