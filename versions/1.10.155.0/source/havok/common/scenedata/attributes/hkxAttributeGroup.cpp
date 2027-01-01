#include "havok/common/base/reflection/hkclass.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedfloat.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedmatrix.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedquaternion.h"
#include "havok/source/common/scenedata/attributes/hkxanimatedvector.h"
#include "havok/source/common/scenedata/attributes/hkxattributegroup.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedbool.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedenum.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedint.h"
#include "havok/source/common/scenedata/attributes/hkxsparselyanimatedstring.h"

extern hkClass hkxSparselyAnimatedBoolClass;
extern hkClass hkxSparselyAnimatedIntClass;
extern hkClass hkxSparselyAnimatedEnumClass;
extern hkClass hkxSparselyAnimatedStringClass;
extern hkClass hkxAnimatedFloatClass;
extern hkClass hkxAnimatedVectorClass;
extern hkClass hkxAnimatedQuaternionClass;
extern hkClass hkxAnimatedMatrixClass;

hkxSparselyAnimatedBool *hkxAttributeGroup::findBoolAttributeByName(const char *apString) const {
    return static_cast<hkxSparselyAnimatedBool *>(findAttributeObjectByName(apString, &hkxSparselyAnimatedBoolClass));
}

hkxSparselyAnimatedInt *hkxAttributeGroup::findIntAttributeByName(const char *apString) const {
    return static_cast<hkxSparselyAnimatedInt *>(findAttributeObjectByName(apString, &hkxSparselyAnimatedIntClass));
}

hkxSparselyAnimatedEnum *hkxAttributeGroup::findEnumAttributeByName(const char *apString) const {
    return static_cast<hkxSparselyAnimatedEnum *>(findAttributeObjectByName(apString, &hkxSparselyAnimatedEnumClass));
}

hkxSparselyAnimatedString *hkxAttributeGroup::findStringAttributeByName(const char *apString) const {
    return static_cast<hkxSparselyAnimatedString *>(findAttributeObjectByName(apString, &hkxSparselyAnimatedStringClass));
}

hkxAnimatedFloat *hkxAttributeGroup::findFloatAttributeByName(const char *apString) const {
    return static_cast<hkxAnimatedFloat *>(findAttributeObjectByName(apString, &hkxAnimatedFloatClass));
}

hkxAnimatedVector *hkxAttributeGroup::findVectorAttributeByName(const char *apString) const {
    return static_cast<hkxAnimatedVector *>(findAttributeObjectByName(apString, &hkxAnimatedVectorClass));
}

hkxAnimatedQuaternion *hkxAttributeGroup::findQuaternionAttributeByName(const char *apString) const {
    return static_cast<hkxAnimatedQuaternion *>(findAttributeObjectByName(apString, &hkxAnimatedQuaternionClass));
}

hkxAnimatedMatrix *hkxAttributeGroup::findMatrixAttributeByName(const char *apString) const {
    return static_cast<hkxAnimatedMatrix *>(findAttributeObjectByName(apString, &hkxAnimatedMatrixClass));
}
