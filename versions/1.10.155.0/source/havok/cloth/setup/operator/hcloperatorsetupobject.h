#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclClothSetupExecution;
class hclOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;
template <class T, class U> class hkArray;

class hclOperatorSetupObject : public hkReferencedObject {
public:
    virtual const char *getName() const = 0;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const = 0;
    HK_DECLARE_CLASS_ALLOCATOR(hclOperatorSetupObject);
    static const hkClass &staticClass();
    virtual const hkClass *getClassType() const;
    hclOperatorSetupObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    hclOperatorSetupObject();
    static const hkInternalClassMember Members[];
};
