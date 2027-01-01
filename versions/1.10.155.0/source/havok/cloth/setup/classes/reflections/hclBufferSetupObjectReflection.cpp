#include "havok/cloth/setup/buffer/hclbuffersetupobject.h"
#include "havok/common/base/reflection/hkclass.h"

extern const hkClass hclBufferSetupObjectClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hclBufferSetupObjectClass(
    "hclBufferSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclBufferSetupObject),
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

const hkClass &hclBufferSetupObject::staticClass() {
    return hclBufferSetupObjectClass;
}
