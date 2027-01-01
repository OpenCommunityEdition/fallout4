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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbCustomIdSelector(hkFinishLoadedObjectFlag);
    hkbCustomIdSelector();
    static const hkInternalClassMember Members[0];
};
