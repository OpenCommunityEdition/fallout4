#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"

extern hkClass hkReferencedObjectClass;

const hkClass &hkReferencedObject::staticClass() {
    return hkReferencedObjectClass;
}
