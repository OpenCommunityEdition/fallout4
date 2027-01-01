#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext;
class hkbEvent;
class hkbMoveBoneAttachmentModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbMoveBoneAttachmentModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbMoveBoneAttachmentModifier);
    static const hkClass & staticClass();
    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);
    hkbMoveBoneAttachmentModifier(const hkbMoveBoneAttachmentModifier &);
    hkbMoveBoneAttachmentModifier();
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void handleEvent(const hkbContext &, const hkbEvent);
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    static const hkInternalClassMember Members[0];
    int m_activateEventId;  // 0x58
    hkStringPtr m_attachment;  // 0x60
    hkStringPtr m_localFrame;  // 0x68
};
