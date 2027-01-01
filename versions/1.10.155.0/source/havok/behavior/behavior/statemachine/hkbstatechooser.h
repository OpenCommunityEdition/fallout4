#pragma once
#include "havok/behavior/behavior/utils/hkbcustomidselector.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbNode;
class hkbStateChooser;
class hkbStateMachine;
struct hkInternalClassMember;

class hkbStateChooser : public hkReferencedObject {
public:
    virtual int chooseStateId(const hkbContext &, const hkbStateMachine &) = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hkbStateChooser);
    static const hkClass & staticClass();
    hkbStateChooser(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hkbStateChooser();
    static const hkInternalClassMember Members[0];
};

class hkbStateChooserWrapper : public hkbCustomIdSelector {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbStateChooserWrapper);
    static const hkClass & staticClass();
    hkbStateChooserWrapper(hkFinishLoadedObjectFlag flag) : hkbCustomIdSelector(flag) {}
    hkbStateChooserWrapper(hkbStateChooser &);
    virtual ~hkbStateChooserWrapper() { m_wrappedChooser->removeReference(); }
    virtual bool canSelect(hkbNodeType aeHkbNodeType) { return aeHkbNodeType == HKB_NODE_TYPE_STATE_MACHINE; }
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int);
    static const hkInternalClassMember Members[0];
protected:
    hkbStateChooser * m_wrappedChooser;  // 0x10
};
