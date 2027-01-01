#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/reflection/hkclass.h"
#include "havok/common/base/types/hkrefvariant.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/scenedata/attributes/hkxattribute.h"

hkxAttribute::hkxAttribute() {}

void hkxAttribute::setValue(hkReferencedObject *apReferencedObject, const hkClass *apClass) {
    m_value.set(apReferencedObject, apClass);
}
