#pragma once
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/common/base/types/hkrefptr.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkStringPtr;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbModifierWrapper;
class hkbNode;
struct hkInternalClassMember;

class hkbModifierWrapper : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbModifierWrapper);
    static const hkClass & staticClass();
    hkbModifierWrapper(hkFinishLoadedObjectFlag flag) : hkbModifier(flag), m_modifier(flag) {}
protected:
    hkbModifierWrapper(const hkbModifierWrapper &);
    hkbModifierWrapper(hkbNodeType type) : hkbModifier(type) {}
public:
    virtual ~hkbModifierWrapper();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    void setModifier(hkbModifier *);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbModifier> m_modifier;  // 0x58
};
