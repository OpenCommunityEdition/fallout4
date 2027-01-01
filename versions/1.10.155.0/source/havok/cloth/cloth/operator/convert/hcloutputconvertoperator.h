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

class hclOutputConvertOperator : public hclOperator {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hclOutputConvertOperator);
    static const hkClass & staticClass();
    hclOutputConvertOperator(hkFinishLoadedObjectFlag flag) : hclOperator(flag) {}
    hclOutputConvertOperator() : hclOperator(HCL_OPERATOR_CONVERT_OUTPUT), m_userBufferIndex(0), m_shadowBufferIndex(0) {}
    virtual ~hclOutputConvertOperator();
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
