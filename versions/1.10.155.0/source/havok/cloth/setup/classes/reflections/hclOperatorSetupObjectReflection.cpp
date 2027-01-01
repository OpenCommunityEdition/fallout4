#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/cloth/setup/operator/hcloperatorsetupobject.h"

extern const hkClass hclOperatorSetupObjectClass;
extern const hkClass hkReferencedObjectClass;

const hkClass hclOperatorSetupObjectClass(
    "hclOperatorSetupObject",
    &hkReferencedObjectClass,
    sizeof(hclOperatorSetupObject),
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

const hkClass &hclOperatorSetupObject::staticClass() {
    return hclOperatorSetupObjectClass;
}
