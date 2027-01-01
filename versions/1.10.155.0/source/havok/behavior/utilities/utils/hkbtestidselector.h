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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbTestIdSelector(hkFinishLoadedObjectFlag);
    hkbTestIdSelector();
    virtual bool canSelect(hkbNodeType);
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int);
    static const hkInternalClassMember Members[0];
    int m_int;  // 0x10
    float m_real;  // 0x14
    hkStringPtr m_string;  // 0x18
};
