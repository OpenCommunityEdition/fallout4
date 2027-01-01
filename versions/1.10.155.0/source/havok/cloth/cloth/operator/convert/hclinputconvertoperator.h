#pragma once
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"
#include "havok/source/cloth/cloth/operator/hcloperator.h"

class hclBuffer;
class hclBufferUsageTracker;
class hclClothInstance;
class hclTransformSetUsageTracker;
class hkBool;
class hkClass;
class hkFinishLoadedObjectFlag;
struct hkInternalClassMember;

class hclInputConvertOperator : public hclOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclInputConvertOperator);
    static const hkClass & staticClass();
    hclInputConvertOperator(hkFinishLoadedObjectFlag flag) : hclOperator(flag) {}
    hclInputConvertOperator() : hclOperator(HCL_OPERATOR_CONVERT_INPUT), m_userBufferIndex(0), m_shadowBufferIndex(0) {}
    virtual ~hclInputConvertOperator();
    virtual unsigned int spuElfsSupported() const;
    virtual hkBool spuSupported(const hclClothInstance *) const;
    virtual void getBufferUsage(hclBufferUsageTracker &) const;
    virtual void getTransformSetUsage(hclTransformSetUsageTracker &) const;
    void executeCpu(const hclBuffer &, const hclBuffer &) const;
    static const hkInternalClassMember Members[0];
    unsigned int m_userBufferIndex;  // 0x20
    unsigned int m_shadowBufferIndex;  // 0x24
    hclRuntimeConversionInfo m_conversionInfo;  // 0x28
};
