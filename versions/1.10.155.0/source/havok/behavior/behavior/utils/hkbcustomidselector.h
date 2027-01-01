#pragma once
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class hkbCustomIdSelector : public hkReferencedObject {
public:
    virtual bool canSelect(hkbNodeType) = 0;
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkbCustomIdSelector);
    static const hkClass & staticClass();
    hkbCustomIdSelector(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbCustomIdSelector();
    static const hkInternalClassMember Members[0];
};
