#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/base/types/properties/hkrefcountedproperties.h"

extern hkClass hkRefCountedPropertiesEntryClass;
extern hkClass hkRefCountedPropertiesClass;

const hkClass &hkRefCountedProperties::Entry::staticClass() {
    return hkRefCountedPropertiesEntryClass;
}

const hkClass &hkRefCountedProperties::staticClass() {
    return hkRefCountedPropertiesClass;
}
