#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/cloth/operator/convert/hclruntimeconversioninfo.h"

extern hkClass hclRuntimeConversionInfoClass;
extern hkClass hclRuntimeConversionInfoSlotConversionClass;
extern hkClass hclRuntimeConversionInfoElementConversionClass;

const hkClass &hclRuntimeConversionInfo::SlotConversion::staticClass() {
    return hclRuntimeConversionInfoSlotConversionClass;
}

const hkClass &hclRuntimeConversionInfo::ElementConversion::staticClass() {
    return hclRuntimeConversionInfoElementConversionClass;
}

const hkClass &hclRuntimeConversionInfo::staticClass() {
    return hclRuntimeConversionInfoClass;
}
