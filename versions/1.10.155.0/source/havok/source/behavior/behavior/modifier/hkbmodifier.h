#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkbContext;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbModifier;
struct hkInternalClassMember;

class hkbModifier : public hkbNode {
public:
    virtual void modify(const hkbContext &, hkbGeneratorOutput &);
    virtual void predictiveModify(const hkbContext &, hkbGeneratorOutput &, float);
    virtual void modifySyncInfo(const hkbContext &, hkbGeneratorSyncInfo &);
    virtual void modifyPartitionInfo(const hkbContext &, hkbGeneratorPartitionInfo &);
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbModifier(hkFinishLoadedObjectFlag);
protected:
    hkbModifier(const hkbModifier &);
public:
    hkbModifier(hkbNodeType);
    static const hkInternalClassMember Members[0];
    hkBool m_enable;  // 0x50
private:
    hkBool m_padModifier[3];  // 0x51
};
