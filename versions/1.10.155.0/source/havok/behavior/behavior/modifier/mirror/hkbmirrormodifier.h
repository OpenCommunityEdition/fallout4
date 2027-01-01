#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbBehaviorGraph;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbMirrorModifier;
class hkbNode;
struct hkInternalClassMember;

class hkbMirrorModifier : public hkbModifier {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbMirrorModifier);
    static const hkClass & staticClass();
    hkbMirrorModifier(hkFinishLoadedObjectFlag flag) : hkbModifier(flag) {}
protected:
    hkbMirrorModifier(const hkbMirrorModifier &);
public:
    hkbMirrorModifier() : hkbModifier(HKB_NODE_TYPE_MIRROR_MODIFIER), m_isAdditive(false) {}
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual void modifyPartitionInfo(const hkbContext &, hkbGeneratorPartitionInfo &);
    static const hkInternalClassMember Members[0];
    hkBool m_isAdditive;  // 0x58
};
