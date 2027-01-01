#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/serialize/data/hkdataobjectimpl.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.h"
#include "havok/common/serialize/data/native/hkdataobjectnative.local.h"

hkDataClassNative::hkDataClassNative(const hkClass *apClass, hkDataWorldNative *apDataWorldNative) {
    m_memSizeAndExternalCount = 0xFFFF0000;
    m_count = 0;
    m_class = apClass;
    m_world = apDataWorldNative;
}
