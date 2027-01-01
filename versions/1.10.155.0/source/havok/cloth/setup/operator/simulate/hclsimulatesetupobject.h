#pragma once
#include "havok/cloth/setup/operator/hcloperatorsetupobject.h"
#include "havok/cloth/setup/simcloth/hclsimclothsetupobject.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintsettype.h"

class hclClothSetupExecution;
class hclConstraintSetSetupObject;
class hclOperator;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hkResult;

class hclSimulateSetupObject : public hclOperatorSetupObject {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclSimulateSetupObject);
    static const hkClass &staticClass();
    hclSimulateSetupObject(hkFinishLoadedObjectFlag flag) :
        hclOperatorSetupObject(flag),
        m_name(flag),
        m_simClothSetupObject(flag),
        m_constraintSetExecutionOrder(flag) {
    }
    hclSimulateSetupObject(const hclSimClothSetupObject *);
    virtual ~hclSimulateSetupObject();
    void setConstraintSetSolveOrder(const hkArray<const hclConstraintSetSetupObject *, hkContainerHeapAllocator> &, unsigned int);
    virtual const hkClass *getClassType() const;
    virtual const char *getName() const;
    virtual hkResult _createOperators(hclClothSetupExecution &, hkArray<hclOperator *, hkContainerHeapAllocator> &) const;
    void useSmartExecutionOrder(int);
    static void getSmartExecutionOrder(int, const hkArray<hclConstraintSetType, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static void getSimpleExecutionOrder(int, const hkArray<hclConstraintSetType, hkContainerHeapAllocator> &, hkArray<int, hkContainerHeapAllocator> &);
    static const hkInternalClassMember Members[];
    hkStringPtr m_name;
    hkRefPtr<const hclSimClothSetupObject> m_simClothSetupObject;
    unsigned int m_numberOfSubsteps;
    unsigned int m_numberOfSolveIterations;
    hkBool m_adaptConstraintStiffness;
protected:
    hkBool m_explicitConstraintOrder;
    hkArray<const hclConstraintSetSetupObject *, hkContainerHeapAllocator> m_constraintSetExecutionOrder;
};
