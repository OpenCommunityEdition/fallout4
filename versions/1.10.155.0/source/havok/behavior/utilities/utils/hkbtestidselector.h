#pragma once
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbNode;
struct hkInternalClassMember;

class hkbTestIdSelector : public hkbCustomIdSelector {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbTestIdSelector);
    static const hkClass & staticClass();
    hkbTestIdSelector(hkFinishLoadedObjectFlag flag) : hkbCustomIdSelector(flag), m_string(flag) {}
    hkbTestIdSelector();
    virtual bool canSelect(hkbNodeType aeHkbNodeType) {
        return aeHkbNodeType == HKB_NODE_TYPE_STATE_MACHINE || (aeHkbNodeType >= HKB_NODE_TYPE_FIRST_TRANSITION_EFFECT &&
            aeHkbNodeType <= static_cast<hkbNodeType>(63));
    }
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int) { return 0; }
    static const hkInternalClassMember Members[0];
    int m_int;  // 0x10
    float m_real;  // 0x14
    hkStringPtr m_string;  // 0x18
};
