#include "havok/cloth/cloth/operator/convert/hcloutputconvertoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclOutputConvertOperatorClass;
extern const hkClass hclRuntimeConversionInfoClass;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclOutputConvertOperatorTypeInfo;

static const hkInternalClassMember hclOutputConvertOperatorClass_Members[] = {
    {"userBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclOutputConvertOperator, m_userBufferIndex), 0},
    {"shadowBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclOutputConvertOperator, m_shadowBufferIndex), 0},
    {"conversionInfo", &hclRuntimeConversionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclOutputConvertOperator, m_conversionInfo), 0},
};

const hkClass hclOutputConvertOperatorClass(
    "hclOutputConvertOperator",
    &hclOperatorClass,
    sizeof(hclOutputConvertOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclOutputConvertOperatorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclOutputConvertOperator::staticClass() {
    return hclOutputConvertOperatorClass;
}

static void cleanupLoadedObjecthclOutputConvertOperator(void *p) {
    static_cast<hclOutputConvertOperator *>(p)->~hclOutputConvertOperator();
}


