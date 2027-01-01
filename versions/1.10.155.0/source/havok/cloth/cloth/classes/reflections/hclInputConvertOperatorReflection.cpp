#include "havok/cloth/cloth/operator/convert/hclinputconvertoperator.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/reflection/hkclassmember.h"
#include "havok/common/base/reflection/hkinternalclassmember.h"
#include "havok/common/base/reflection/hktypeinfo.h"

extern const hkClass hclInputConvertOperatorClass;
extern const hkClass hclRuntimeConversionInfoClass;
extern const hkClass hclOperatorClass;

extern const hkTypeInfo hclInputConvertOperatorTypeInfo;

static const hkInternalClassMember hclInputConvertOperatorClass_Members[] = {
    {"userBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclInputConvertOperator, m_userBufferIndex), 0},
    {"shadowBufferIndex", 0, 0, hkClassMember::TYPE_UINT32, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclInputConvertOperator, m_shadowBufferIndex), 0},
    {"conversionInfo", &hclRuntimeConversionInfoClass, 0, hkClassMember::TYPE_STRUCT, hkClassMember::TYPE_VOID, 0, 0, HK_OFFSET_OF(hclInputConvertOperator, m_conversionInfo), 0},
};

const hkClass hclInputConvertOperatorClass(
    "hclInputConvertOperator",
    &hclOperatorClass,
    sizeof(hclInputConvertOperator),
    0,
    0,
    0,
    0,
    reinterpret_cast<const hkClassMember *>(hclInputConvertOperatorClass_Members),
    3,
    0,
    0,
    0,
    0);

const hkClass &hclInputConvertOperator::staticClass() {
    return hclInputConvertOperatorClass;
}

static void cleanupLoadedObjecthclInputConvertOperator(void *p) {
    static_cast<hclInputConvertOperator *>(p)->~hclInputConvertOperator();
}


