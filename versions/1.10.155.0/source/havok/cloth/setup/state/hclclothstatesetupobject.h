#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"

class hclClothSetupExecution;
class hclClothState;
class hclOperatorSetupObject;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;

class hclClothStateSetupObject : public hkReferencedObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclClothStateSetupObject);
    static const hkClass &staticClass();
    hclClothStateSetupObject(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag), m_operatorSetupObjects(flag) {}
    hclClothStateSetupObject();
    hclClothStateSetupObject(const char *);
    virtual ~hclClothStateSetupObject();
    const char *getName() const;
    void addOperatorSetupObject(const hclOperatorSetupObject *);
    int getNumOperatorSetupObjects();
    hclClothState *_createClothState(hclClothSetupExecution &) const;
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
protected:
    hkArray<const hclOperatorSetupObject *, hkContainerHeapAllocator> m_operatorSetupObjects;
};
