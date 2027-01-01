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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStateChooser(hkFinishLoadedObjectFlag);
    hkbStateChooser();
    static const hkInternalClassMember Members[0];
};

class hkbStateChooserWrapper : public hkbCustomIdSelector {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbStateChooserWrapper(hkFinishLoadedObjectFlag);
    hkbStateChooserWrapper(hkbStateChooser &);
    virtual ~hkbStateChooserWrapper();
    virtual bool canSelect(hkbNodeType);
    virtual int selectCustomId(const hkbContext &, const hkbNode &, int);
    static const hkInternalClassMember Members[0];
protected:
    hkbStateChooser * m_wrappedChooser;  // 0x10
};
