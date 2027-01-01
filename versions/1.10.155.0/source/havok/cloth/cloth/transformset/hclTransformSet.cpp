#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/transformset/hcltransformset.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"

hkResult hclTransformSet::notifyBeginAccess(const hclTransformSetUsage &arHclTransformSetUsage) {
    return hkResult(HK_SUCCESS);
}
