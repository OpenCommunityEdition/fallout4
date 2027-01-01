#include "havok/cloth/setup/transformset/hcltransformsetsetupobject.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hclTransformSetSetupObjectClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hclTransformSetSetupObjectClass(
    "hclTransformSetSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclTransformSetSetupObject),
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0);

const hkClass &hclTransformSetSetupObject::staticClass() {
    return hclTransformSetSetupObjectClass;
}
