#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/character/hkbboneindexarray.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/types/hkrefptr.h"

class BSRagdollContactListenerModifier;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbBindableCollector;
class hkbBoneIndexArray;
class hkbCharacter;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class BSRagdollContactListenerModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(BSRagdollContactListenerModifier);
    static const hkClass & staticClass();
protected:
    BSRagdollContactListenerModifier(const BSRagdollContactListenerModifier &);
public:
    BSRagdollContactListenerModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_contactEvent(flag), m_bones(flag) {}
    BSRagdollContactListenerModifier();
    virtual ~BSRagdollContactListenerModifier();
    virtual void collectBindables(hkbBindableCollector &);
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void activate(const hkbContext &);
    virtual void deactivate(const hkbContext &);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual void update(const hkbContext &, float);
    static const hkInternalClassMember Members[0];
    hkbEventProperty m_contactEvent;  // 0x58
    hkRefPtr<hkbBoneIndexArray> m_bones;  // 0x68
    hkBool m_throwEvent;  // 0x70
};
