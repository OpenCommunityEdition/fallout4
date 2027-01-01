#pragma once
#include "havok/common/base/container/string/hkstringptr.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/cloth/cloth/operator/hcloperatortype.h"
#include "havok/source/common/base/types/hkbasetypes.h"

class hclBufferUsageTracker;
class hclClothInstance;
class hclOperatorExecutionData;
class hclTransformSetUsageTracker;
class hclWorld;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclOperator : public hkReferencedObject {
public:
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual unsigned int spuElfsSupported() const;
    virtual void notifyPreExecution(const hclOperatorExecutionData &) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const = 0;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const = 0;
    virtual unsigned int _getStepTempMemorySize(const hclWorld *, const hclClothInstance *) const;
    virtual unsigned int _prepareStepTempMemory(const hclWorld *, const hclClothInstance *, void *) const;
    virtual unsigned int _getOperatorTempMemorySize(const hclClothInstance *) const;
    virtual unsigned int _prepareOperatorTempMemory(const hclClothInstance *, void *) const;
    HK_DECLARE_CLASS_ALLOCATOR(hclOperator);
    static const hkClass & staticClass();
    hclOperator(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag), m_name(flag) {}
    hclOperator(hclOperatorType type) : m_type(type) {}
    virtual ~hclOperator() {}
    hclOperatorType getType() const { return m_type; }
    static const hkInternalClassMember Members[0];
    hkStringPtr m_name;  // 0x10
    hkEnum<hclOperatorType, unsigned int> m_type;  // 0x18
};
