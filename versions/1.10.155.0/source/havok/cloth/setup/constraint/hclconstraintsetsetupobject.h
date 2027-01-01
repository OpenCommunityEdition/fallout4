#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

class hclClothSetupExecution;
class hclConstraintSet;
class hclSimClothData;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclConstraintSetSetupObject : public hkReferencedObject {
public:
    virtual const char *getName() const = 0;
    virtual hclConstraintSetType getConstraintSetType() const = 0;
    virtual hkResult _createConstraintSets(hclSimClothData *, hclClothSetupExecution &, hkArray<hclConstraintSet *, hkContainerHeapAllocator> &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hclConstraintSetSetupObject);
    static const hkClass &staticClass();
    hclConstraintSetSetupObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclConstraintSetSetupObject() {}
    static const hkInternalClassMember Members[];
};
