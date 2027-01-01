#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/object/hksingleton.h"
#include "havok/source/common/base/reflection/registry/hkvtableclassregistry.h"
#include "havok/source/common/base/types/hkrefptr.h"

const hkClass *hkRefVariant::getClass() const {
    if (val())
        return hkSingleton<hkVtableClassRegistry>::s_instance->getClassFromVirtualInstance(val());
    return 0;
}
