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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hkbModifierWrapper(hkFinishLoadedObjectFlag);
protected:
    hkbModifierWrapper(const hkbModifierWrapper &);
    hkbModifierWrapper(hkbNodeType);
public:
    virtual ~hkbModifierWrapper();
    virtual bool isValid(const hkbCharacter *, hkStringPtr &) const;
    virtual hkbNode * cloneNode(hkbBehaviorGraph &) const;
    void setModifier(hkbModifier *);
    static const hkInternalClassMember Members[0];
    hkRefPtr<hkbModifier> m_modifier;  // 0x58
};
